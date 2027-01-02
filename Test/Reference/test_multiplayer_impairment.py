"""Check the programmed impairments and fail closed on mismatched receiver state."""

import socket
import struct
import unittest
from unittest.mock import Mock, patch

import check_multiplayer_impairment as audit


class ImpairmentTests(unittest.TestCase):
    def test_schedule(self):
        events = audit.schedule()
        ticks = [tick for _, tick in events]
        missing = set(range(1, 3602)) - set(ticks)
        self.assertEqual(len(events), 3373)
        self.assertEqual(events[-1], (60.0, 3601))
        self.assertEqual(sorted(events), events)
        self.assertEqual(len(events) - len(set(ticks)), 144)
        self.assertEqual(sum(a > b for a, b in zip(ticks, ticks[1:])), 40)
        self.assertEqual(len(missing), 372)
        self.assertEqual(sum(tick % 30 == 1 for tick in missing), 12)
        for start in range(15, 3601, 30):
            self.assertTrue({start, start + 1, start + 2} <= missing)

    def test_reordered_and_replayed_updates(self):
        sock = Mock()
        responses = [(1, 1, 1), (3, 1, 0), (2, 2, 1), (2, 2, 0), (31, 31, 1), (1, 31, 0)]
        sock.recv.side_effect = [struct.pack("<QQB", *reply) for reply in responses]
        events = [(0, tick) for tick, _, _ in responses]
        with patch("builtins.print"):
            self.assertEqual(audit.exercise(sock, events), (3, 3, 1, 31))
        self.assertEqual(sock.send.call_count, len(events))

    def test_feedback_schedule(self):
        class Peer:
            def __init__(self):
                self.tick = 0
                self.attempts = []

            def send(self, packet):
                _, base, tick = struct.unpack_from("<3Q", packet)
                accepted = tick > self.tick and base in (0, self.tick)
                if accepted:
                    self.tick = tick
                self.attempts.append(tick)
                self.reply = struct.pack("<QQB", tick, self.tick, accepted)

            def recv(self, size):
                return self.reply[:size]

        peer = Peer()
        with patch.object(audit.time, "sleep"), patch("builtins.print"):
            result = audit.exercise(peer, audit.schedule(), feedback=True)
        self.assertEqual(result, (1261, 2328, 108, 3601))
        self.assertEqual(len(peer.attempts), 3589)
        self.assertEqual(peer.attempts[:6], [1, 1, 1, 2, 3, 3])
        self.assertEqual(peer.attempts.count(3601), 1)

    def test_feedback_retry(self):
        sock = Mock()
        sock.recv.side_effect = [struct.pack("<QQB", 3, 3, flag) for flag in (1, 0)]
        with patch.object(audit.time, "monotonic", side_effect=[1.0, 1.01]), \
                patch.object(audit.time, "sleep") as sleep:
            self.assertEqual(audit.exchange(sock, 3, 3, True, True), 1)
        self.assertAlmostEqual(sleep.call_args.args[0], 0.030)
        self.assertEqual(sock.send.call_count, 2)
        self.assertEqual(sock.send.call_args_list[0], sock.send.call_args_list[1])

    def test_feedback_incorrect_retry(self):
        accepted = struct.pack("<QQB", 1, 1, 1)
        for bad in (accepted, struct.pack("<QQB", 1, 0, 0), b"", socket.timeout()):
            sock = Mock()
            sock.recv.side_effect = [accepted, bad]
            error = TimeoutError if isinstance(bad, socket.timeout) else ValueError
            with self.subTest(bad=bad), patch.object(audit.time, "sleep"), self.assertRaises(error):
                audit.exchange(sock, 1, 1, True, True)

    def test_feedback_invalid_first_reply(self):
        sock = Mock()
        sock.recv.return_value = struct.pack("<QQB", 1, 1, 0)
        with self.assertRaises(ValueError):
            audit.exchange(sock, 1, 1, True, True)
        self.assertEqual(sock.send.call_count, 1)

    def test_outage_schedule(self):
        events = audit.outage_schedule()
        self.assertEqual(len(events), 2527)
        self.assertEqual(events, sorted(events))
        self.assertEqual(events[-1], (60.0, 3601))
        ticks = [tick for _, tick in events]
        self.assertEqual(len(set(ticks)), len(ticks))
        for start, duration in ((16, 1), (616, 5), (1816, 12)):
            index = ticks.index(start - 1)
            resume = start + duration * 60
            self.assertEqual(ticks[index + 1], resume)
            self.assertAlmostEqual(events[index + 1][0] - events[index][0], duration + 1 / 60)
            self.assertEqual(ticks[index + 1:index + 17], list(range(resume, resume + 16)))
            self.assertEqual(ticks[index + 17:index + 19], [start + 15, start + 16])

    def test_pipeline_duplicate_ticks(self):
        sock = Mock()
        events = [(0, tick) for tick in (1, 1, 3, 3, 31, 1)]
        # The same tick can have different retained states, and two replies
        # can be identical. Deliver them in reverse order.
        replies = [(1, 31, 0), (31, 31, 1), (3, 1, 0), (3, 1, 0), (1, 1, 0), (1, 1, 1)]
        sock.recv.side_effect = [struct.pack("<QQB", *reply) for reply in replies]
        with patch.object(audit.select, "select", return_value=([sock], [], [])), patch("builtins.print"):
            self.assertEqual(audit.exercise_pipelined(sock, events), (2, 4, 1, 31))
        self.assertEqual([call[0] for call in sock.method_calls], ["send"] * 6 + ["recv"] * 6)

    def test_pipeline_duplicate_cannot_replace_acceptance(self):
        sock = Mock()
        sock.recv.return_value = struct.pack("<QQB", 1, 1, 0)
        with patch.object(audit.select, "select", return_value=([sock], [], [])), self.assertRaises(ValueError):
            audit.exercise_pipelined(sock, [(0, 1), (0, 1)])
        self.assertEqual(sock.recv.call_count, 2)

    def test_pipeline_missing_first_reply_keeps_original_deadline(self):
        sock = Mock()
        sock.recv.return_value = struct.pack("<QQB", 1, 1, 0)
        events = [(0, 1), (0.003, 1)]
        with patch.object(audit.time, "monotonic", side_effect=[0, 0, 0, .003, .003, .004, .005, 5]), \
                patch.object(audit.select, "select", return_value=([sock], [], [])) as wait, \
                self.assertRaisesRegex(TimeoutError, "packet 1"):
            audit.exercise_pipelined(sock, events)
        wait.assert_called_once_with([sock], [], [], 4.996)
        self.assertEqual(sock.recv.call_count, 1)

    def test_pipeline_final_reply_deadline(self):
        sock = Mock()
        sock.recv.return_value = struct.pack("<QQB", 1, 1, 1)
        for arrival in (4.999, 5, 5.001):
            with self.subTest(arrival=arrival), \
                    patch.object(audit.time, "monotonic", side_effect=[0, 0, 0, 0, arrival, arrival]), \
                    patch.object(audit.select, "select", return_value=([sock], [], [])), \
                    patch("builtins.print"):
                if arrival < 5:
                    self.assertEqual(audit.exercise_pipelined(sock, [(0, 1)]), (1, 0, 0, 1))
                else:
                    with self.assertRaisesRegex(TimeoutError, "packet 1"):
                        audit.exercise_pipelined(sock, [(0, 1)])

    def test_pipeline_later_reply_cannot_extend_oldest_deadline(self):
        sock = Mock()
        sock.recv.return_value = struct.pack("<QQB", 2, 2, 1)
        with patch.object(audit.time, "monotonic", side_effect=[0, 0, 0, 1, 1, 1, 5]), \
                patch.object(audit.select, "select", return_value=([sock], [], [])), \
                self.assertRaisesRegex(TimeoutError, "packet 1"):
            audit.exercise_pipelined(sock, [(0, 1), (1, 2)])

    def test_outage_delayed_replies(self):
        sock = Mock()
        events = [(0, 1), (0, 76), (0, 91), (0, 31), (0, 32), (0, 92)]
        replies = [(92, 92, 1), (31, 91, 0), (91, 91, 1),
                   (32, 91, 0), (76, 1, 0), (1, 1, 1)]
        sock.recv.side_effect = [struct.pack("<QQB", *reply) for reply in replies]
        with patch.object(audit, "outage_schedule", return_value=events), \
                patch.object(audit.select, "select", return_value=([sock], [], [])), \
                patch("builtins.print"):
            self.assertEqual(audit.exercise_outages(sock), (3, 3, 1, 92))
        self.assertEqual(sock.send.call_count, len(events))
        self.assertEqual([call[0] for call in sock.method_calls[:6]], ["send"] * 6)

    def test_outage_invalid_reply(self):
        sock = Mock()
        for reply in (b"", bytes(18), struct.pack("<QQB", 2, 1, 1), struct.pack("<QQB", 1, 0, 0)):
            sock.recv.return_value = reply
            with self.subTest(reply=reply), patch.object(audit, "outage_schedule", return_value=[(0, 1)]), \
                    patch.object(audit.select, "select", return_value=([sock], [], [])), \
                    self.assertRaises(ValueError):
                audit.exercise_outages(sock)

    def test_outage_timeout_before_next_send(self):
        sock = Mock()
        with patch.object(audit, "outage_schedule", return_value=[(0, 1), (12, 721)]), \
                patch.object(audit.time, "monotonic", side_effect=[0, 0, 0, 0, 5]), \
                patch.object(audit.select, "select", return_value=([], [], [])) as wait, \
                self.assertRaisesRegex(TimeoutError, "packet 1"):
            audit.exercise_outages(sock)
        wait.assert_called_once_with([sock], [], [], 5)
        self.assertEqual(sock.send.call_count, 1)

    def test_bad_reply(self):
        for reply in (b"", bytes(18), struct.pack("<QQB", 2, 1, 1),
                      struct.pack("<QQB", 1, 2, 1), struct.pack("<QQB", 1, 1, 0)):
            sock = Mock()
            sock.recv.return_value = reply
            with self.subTest(reply=reply), self.assertRaises(ValueError):
                audit.exercise(sock, [(0, 1)])

    def test_missing_reply(self):
        sock = Mock()
        sock.recv.side_effect = socket.timeout()
        with self.assertRaisesRegex(TimeoutError, "packet 1"):
            audit.exercise(sock, [(0, 1)])


if __name__ == "__main__":
    unittest.main()
