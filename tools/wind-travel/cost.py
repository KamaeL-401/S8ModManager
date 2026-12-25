"""Reference settlement for a paid road leg. Distances use integer arc-length units."""
from dataclasses import dataclass, replace


@dataclass(frozen=True)
class Leg:
    token: int
    unit: int
    length: int
    carry: int
    cursor: int = 0

    @classmethod
    def start(cls, token, unit, length, carry, ap):
        if unit <= 0 or length <= 0 or not 0 <= carry < unit:
            raise ValueError('Invalid road leg')
        if ap <= 0 or (carry + length) // unit > ap:
            raise ValueError('Cannot reach the next safe point')
        return cls(token, unit, length, carry)

    def advance(self, token, distance, ap):
        # Caller commits the returned pair together. Replanning starts a new
        # token with the last carry. Native free returns bypass this function.
        if token != self.token or distance <= self.cursor:
            return self, ap
        if distance > self.length:
            raise ValueError('Past the next safe point')
        if (self.carry + self.length - self.cursor) // self.unit > ap:
            raise ValueError('Budget changed during travel')
        cost, rest = divmod(self.carry + distance - self.cursor, self.unit)

        return replace(self, carry=rest, cursor=distance), ap - cost


if __name__ == '__main__':
    for rest in range(100):
        leg = Leg.start(1, 100, 160, rest, 4)
        expected = leg.advance(1, 160, 4)
        for cut in range(1, 160):
            midway, ap = leg.advance(1, cut, 4)
            assert midway.advance(1, cut, ap) == (midway, ap)
            assert midway.advance(1, 160, ap) == expected
            resumed = Leg.start(2, 100, 160-cut, midway.carry, ap)
            assert resumed.advance(1, 160, ap) == (resumed, ap)
            finished, left = resumed.advance(2, 160-cut, ap)
            assert (finished.carry, left) == (expected[0].carry, expected[1])

    for budget in (0, 1):
        try:
            Leg.start(1, 100, 160, 70, budget)
        except ValueError:
            continue

        raise AssertionError('Overdraw accepted')

    print('Passed 15900 split/replan cases and insufficient budget checks')
