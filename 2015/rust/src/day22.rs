use std::io::Read;

/*
Magic Missile costs 53 mana. It instantly does 4 damage.
Drain costs 73 mana. It instantly does 2 damage and heals you for 2 hit points.
Shield costs 113 mana. It starts an effect that lasts for 6 turns. While it is active, your armor is increased by 7.
Poison costs 173 mana. It starts an effect that lasts for 6 turns. At the start of each turn while it is active, it deals the boss 3 damage.
Recharge costs 229 mana. It starts an effect that lasts for 5 turns. At the start of each turn while it is active, it gives you 101 new mana.
*/

pub fn part1(mut _input: impl Read) -> i64 {
    0
}

pub fn part2(mut _input: impl Read) -> i64 {
    0
}


#[cfg(test)]
mod tests {
    use super::*;
    use std::io::Cursor;

    #[test]
    fn test_stub_part1() {
        assert_eq!(part1(Cursor::new(b"")), 0);
    }

    #[test]
    fn test_stub_part2() {
        assert_eq!(part2(Cursor::new(b"")), 0);
    }
}
