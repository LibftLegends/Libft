"""Print deterministic Simulation inputs and exact results for the C++ checker."""

from random import Random

SECOND = 10**9
MAXIMUM = 2**64 - 1


def generate():
    random = Random(1701)
    rates = [1, 2, 3, 7, 24, 30, 59, 60, 90, 120, 144, 240, 1000, 65535, SECOND - 1, SECOND]
    rates.extend(random.randint(1, SECOND) for _ in range(100))
    for rate in rates:
        # Unbounded integers keep the entire elapsed numerator, even near UINT64_MAX.
        total = ticks = 0
        for index in range(500):
            elapsed = random.choice([0, 1, SECOND // rate, SECOND // rate + 1,
                                     random.getrandbits(30), random.getrandbits(48)])
            if index >= 490:
                elapsed = random.choice([MAXIMUM, MAXIMUM - 1, random.getrandbits(64)])
            budget = random.randint(0, 8)
            candidate = total + elapsed * rate
            overflow = candidate // SECOND > MAXIMUM
            if not overflow:
                total = candidate
                ticks = min(ticks + budget, total // SECOND)
            whole, fraction = divmod(total, SECOND)
            print(rate if index == 0 else 0, elapsed, budget, ticks,
                  whole - ticks, fraction, int(overflow))


if __name__ == "__main__":
    generate()
