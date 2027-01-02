"""Exercise the installed search command against the checkout manifests."""

from collections import Counter
import json
import re
from pathlib import Path
import subprocess
import sys
import unittest


ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))
from tools.module_families import FEATURES


def query(*args, expected=0):
    result = subprocess.run([sys.executable, "-B", "tools/build_signature_catalog.py", *args],
                            cwd=ROOT, capture_output=True, text=True)
    if result.returncode != expected:
        raise AssertionError(result.stderr)
    return result.stdout


class EngineCatalog(unittest.TestCase):
    def test_design_map_has_implementations(self):
        design = (ROOT / "Docs/code_first_game_engine_architecture.md").read_text(encoding="utf-8")
        section = design.split("## 3. Target module map", 1)[1].split("### Responsibilities", 1)[0]
        rows = section.split("| --- | --- | --- |", 1)[1].strip().splitlines()
        self.assertTrue(rows)
        for row in rows:
            _, parent, names, _, _ = (cell.strip() for cell in row.split("|"))
            for name in names.split(", "):
                feature = parent + "/" + name
                with self.subTest(feature=feature):
                    self.assertIn(feature, FEATURES)
                    self.assertTrue(FEATURES[feature]["TESTS"])
                    sources = FEATURES[feature]["SOURCES"].split()
                    self.assertTrue(sources)
                    for source in sources:
                        self.assertTrue((ROOT / "Modules" / feature / source).is_file(), source)

    def test_feature_index(self):
        query("--check-engine")
        entries = json.loads(query("--engine", "--json"))
        self.assertEqual(sorted(FEATURES), [item["name"] for item in entries])
        shared = "Modules/Voxel/Generation/api.hpp"
        declarations = re.findall(r"\b(voxel_\w+)\s*\([^;{}]*?\)\s*noexcept;", (ROOT / shared).read_text(encoding="utf-8"))
        exports = [(entry["name"], m["name"]) for entry in entries for m in entry["methods"] if m["header"] == shared]
        self.assertEqual(Counter(declarations), Counter(symbol for _, symbol in exports))
        self.assertIn(("Voxel/Storage", "voxel_generation_config_serialize"), exports)
        self.assertIn(("Voxel/Chunk", "voxel_get_biome"), exports)
        self.assertIn(("Voxel/Generation", "voxel_generate_chunk"), exports)
        self.assertIn(("Voxel/Block", "voxel_register_block"), exports)
        keys = Counter((item["name"], m["owner"], m["name"]) for item in entries for m in item["methods"])
        self.assertEqual(keys["Game/Session", "ft_game_hook_metadata", "initialize"], 2)
        self.assertEqual(keys["Game/Session", None, "ft_game_hook_make_character_item_adapter"], 1)
        self.assertEqual(keys["Game/Event", "game_event_compare_ptr", "operator()"], 1)
        self.assertEqual(keys["CardGame/Turn", "card_game_snapshot", "~card_game_snapshot"], 1)
        self.assertEqual(keys["Voxel/Block", "voxel_runtime_block", "voxel_runtime_block"], 1)
        for item in entries:
            name = item["name"]
            self.assertTrue(item["methods"], name)
            for header in FEATURES[name].get("KIT_HEADERS", "").split():
                self.assertIn(header, item["headers"])
            for method in item["methods"]:
                self.assertNotIn("{", method["signature"].replace("{}", ""))
                self.assertNotIn("_test_", method["name"])
                if method["name"] == "require_active":
                    self.assertTrue(method["signature"].startswith("template <typename Owner> static void"))
            self.assertEqual(item["dependencies"], FEATURES[name].get("DEPENDS", "").split())
            self.assertEqual(item["prefixes"], FEATURES[name]["TESTS"].split(","))
            self.assertEqual(item["test_target"], "test-" + name.replace("/", "-"))
            self.assertEqual(item["contract"], (ROOT / item["guide"]).read_text(encoding="utf-8").strip())
            for header in item["headers"]:
                self.assertTrue((ROOT / header).is_file())
                self.assertNotIn("_internal", header)

    def test_search(self):
        entries = json.loads(query("--engine", "ENTITY_REGISTRY.hpp", "--json"))
        self.assertEqual(["Engine/Entity"], [item["name"] for item in entries])
        self.assertIn("make test-Engine-Entity", query("--engine", "engine/entity"))
        self.assertEqual([], json.loads(query("--engine", "Unknown/Feature", "--json", expected=1)))

    def test_reviewed_methods(self):
        item, = json.loads(query("--engine", "actor_relocate", "--json"))
        self.assertEqual(item["name"], "Engine/EntityStreaming")
        methods = {method["name"]: method for method in item["methods"]}
        self.assertEqual(set(methods), {"actor_find", "actor_index", "actor_relocate", "actor_sync"})
        self.assertIn("actor_relocate(ft_actor_set &set", methods["actor_relocate"]["signature"])
        self.assertIn("FT_ERR_NOT_FOUND", query("--engine", "actor_find"))
        target, = json.loads(query("--engine", "render_target_resolve", "--json"))
        targets = {method["name"]: method["signature"] for method in target["methods"]}
        self.assertIn("matrix = {}) noexcept;", targets["render_target_resolve"])
        self.assertIn("render_target_validate_matrix", targets)
        save, = json.loads(query("--engine", "serialize_inventory", "--json"))
        signatures = [method["signature"] for method in save["methods"]]
        self.assertIn("json_group *serialize_inventory(const game_inventory &inventory);", signatures)
        self.assertEqual(2, sum(" deserialize_equipment(" in signature for signature in signatures))
        expiration = {method["name"]: method for feature in json.loads(query("--engine", "resolve_expired", "--json"))
                      for method in feature["methods"] if method["name"] in ("resolve_expired", "resolve_expired_choices")}
        ledger = expiration["resolve_expired"]
        engine = expiration["resolve_expired_choices"]
        self.assertIn("resolved_count = ft_nullptr", ledger["signature"])
        self.assertIn("optional", ledger["contract"])
        self.assertNotIn("= ft_nullptr", engine["signature"])
        self.assertIn("FT_ERR_INVALID_ARGUMENT", engine["contract"])
        examples = set()
        for item in json.loads(query("--engine", "--json")):
            for method in item["methods"]:
                self.assertIn(method["header"], item["headers"])
                self.assertTrue(method["usage"] and method["contract"] and method["examples"])
                examples.update(method["examples"])
        for path in sorted(examples):
            self.assertTrue((ROOT / path).is_file(), path)

    def test_public_class_methods(self):
        item, = json.loads(query("--engine", "ft_audio_device::initialize", "--json"))
        matches = [method for method in item["methods"]
                   if method["owner"] == "ft_audio_device" and method["name"] == "initialize"]
        self.assertEqual(len(matches), 2)
        self.assertIn("ft_sound_device &backend", matches[1]["signature"])
        self.assertFalse(any(method["owner"] == "ft_audio_device" and method["name"] == "open"
                             for method in item["methods"]))

    def test_device_backend(self):
        item, = json.loads(query("--engine", "ft_sound_device::open", "--json"))
        self.assertEqual(item["name"], "Audio/Device")
        methods = [m for m in item["methods"] if m["owner"] == "ft_sound_device"]
        self.assertEqual(3, sum(m["name"] == "initialize" for m in methods))
        self.assertEqual(["virtual int32_t open(const ft_sound_spec *spec) = 0;"],
                         [m["signature"] for m in methods if m["name"] == "open"])
        self.assertFalse(any(m["name"] == "require_active" for m in methods))
        factory, = json.loads(query("--engine", "ft_create_sound_device", "--json"))
        self.assertEqual(["ft_sound_device *ft_create_sound_device(void);"],
                         [m["signature"] for m in factory["methods"] if m["owner"] is None])

    def test_game_class_methods(self):
        quest, = json.loads(query("--engine", "game_quest::get_reward_items", "--json"))
        rewards = [method["signature"] for method in quest["methods"] if method["name"] == "get_reward_items"]
        self.assertEqual(len(rewards), 2)
        self.assertIn("const ft_vector<ft_sharedptr<game_item> > &get_reward_items() const noexcept;", rewards)
        self.assertFalse(any("internal" in method["name"] for method in quest["methods"]))
        effects, = json.loads(query("--engine", "game_buff::get_duration", "--json"))
        owners = {method["owner"] for method in effects["methods"] if method["name"] == "get_duration"}
        self.assertEqual({"game_buff", "game_debuff"}, owners)
        summary = query("--engine", "game_buff::get_duration")
        self.assertIn("buff.hpp game_buff", summary)
        self.assertEqual(1, summary.count("get_duration() const noexcept;"))
        self.assertNotIn("set_duration(", summary)
        self.assertNotIn("game_debuff", summary)
        card, = json.loads(query("--engine", "card_game_random_next", "--json"))
        symbols = {(method["owner"], method["name"]): method["signature"] for method in card["methods"]}
        self.assertEqual(symbols[None, "card_game_random_next"],
                         "static inline uint64_t card_game_random_next(uint64_t *state) noexcept;")
        self.assertIn(("card_game_collection_engine", "open_product"), symbols)
        self.assertNotIn(("card_game_collection_engine", "find_product"), symbols)
        behavior, = json.loads(query("--engine", "game_behavior_node::tick", "--json"))
        methods = {(m["owner"], m["name"]): m["signature"] for m in behavior["methods"]}
        self.assertTrue(methods["game_behavior_node", "tick"].endswith("noexcept = 0;"))
        self.assertIn("ft_function<int32_t(game_behavior_context &)> &get_callback()",
                      methods["game_behavior_tree_action", "get_callback"])
        inventory, = json.loads(query("--engine", "game_inventory::get_snapshot", "--json"))
        public = [m["name"] for m in inventory["methods"] if m["owner"] == "game_inventory"]
        self.assertEqual(public.count("get_snapshot"), 2)
        self.assertEqual(public.count("transfer_to"), 3)
        self.assertNotIn("get_items", public)
        terrain, = json.loads(query("--engine", "game_voxel_chunk::get_generation_metadata", "--json"))
        terrain_methods = {(m["owner"], m["name"]): m["signature"] for m in terrain["methods"]}
        self.assertTrue(terrain_methods["game_voxel_chunk", "get_generation_metadata"].endswith(" const noexcept;"))
        self.assertTrue(terrain_methods["game_world_delta_channel", "collect_live_clients"].endswith(" const noexcept;"))
        self.assertIn("ft_audio_device", query("--engine", "ft_audio_device::submit_pcm"))

    def test_reference(self):
        entry, = json.loads(query("--engine", "Multiplayer/Session", "--json"))
        self.assertEqual("Test/Reference/test_multiplayer_session.cpp", entry["reference"])


if __name__ == "__main__":
    unittest.main()
