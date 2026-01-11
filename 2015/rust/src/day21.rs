use std::cmp::max;
use std::io::Read;
use std::str::FromStr;

use anyhow::{Error, Ok, Result};
use itertools::Itertools;
use tracing::{info, instrument, trace};

#[derive(Debug)]
struct Entity {
    hp: i32,
    damage: i32,
    armour: i32,
    cost: i32,
}

impl FromStr for Entity {
    type Err = Error;
    fn from_str(s: &str) -> Result<Self> {
        let mut parts = s.split_ascii_whitespace();
        let hp = parts.next().unwrap().parse()?;
        let damage = parts.next().unwrap().parse()?;
        let armour = parts.next().unwrap().parse()?;
        Ok(Self {
            hp,
            damage,
            armour,
            cost: 0,
        })
    }
}

impl Entity {
    fn init_player() -> Self {
        Self {
            hp: 100,
            damage: 0,
            armour: 0,
            cost: 0,
        }
    }

    fn unequip_all(&mut self) {
        self.damage = 0;
        self.armour = 0;
        self.cost = 0;
    }

    fn equip(&mut self, item: &Item) {
        self.damage += item.damage;
        self.armour += item.armour;
        self.cost += item.cost;
    }
}

#[derive(Debug)]
struct Item {
    name: String,
    cost: i32,
    damage: i32,
    armour: i32,
}

impl Item {
    fn new(name: String, cost: i32, damage: i32, armour: i32) -> Self {
        Self {
            name,
            cost,
            damage,
            armour,
        }
    }
}

struct Shop {
    weapons: Vec<Item>,
    armour: Vec<Item>,
    rings: Vec<Item>,
}

impl Shop {
    fn init() -> Self {
        let weapons = vec![
            Item::new("Dagger".to_string(), 8, 4, 0),
            Item::new("Shortsword".to_string(), 10, 5, 0),
            Item::new("Warhammer".to_string(), 25, 6, 0),
            Item::new("Longsword".to_string(), 40, 7, 0),
            Item::new("Greataxe".to_string(), 74, 8, 0),
        ];
        let armour = vec![
            Item::new("Empty".to_string(), 0, 0, 0),
            Item::new("Leather".to_string(), 13, 0, 1),
            Item::new("Chainmail".to_string(), 31, 0, 2),
            Item::new("Splintmail".to_string(), 53, 0, 3),
            Item::new("Bandedmail".to_string(), 75, 0, 4),
            Item::new("Platemail".to_string(), 102, 0, 5),
        ];
        let rings = vec![
            Item::new("Empty".to_string(), 0, 0, 0),
            Item::new("Damage +1".to_string(), 25, 1, 0),
            Item::new("Damage +2".to_string(), 50, 2, 0),
            Item::new("Damage +3".to_string(), 100, 3, 0),
            Item::new("Defense +1".to_string(), 20, 0, 1),
            Item::new("Defense +2".to_string(), 40, 0, 2),
            Item::new("Defense +3".to_string(), 80, 0, 3),
        ];
        Self {
            weapons,
            armour,
            rings,
        }
    }
}

fn parse_enemy(mut input: impl Read) -> Entity {
    let mut s = String::new();
    input.read_to_string(&mut s).unwrap();
    Entity::from_str(&s).unwrap()
}

#[instrument(skip(boss))]
fn simulate(player: &mut Entity, boss: &mut Entity) -> bool {
    let player_dmg = max(1, player.damage - boss.armour);
    let boss_dmg = max(1, boss.damage - player.armour);

    let player_turns = if boss.hp % player_dmg == 0 {
        boss.hp / player_dmg
    } else {
        boss.hp / player_dmg + 1
    };
    let boss_turns = if player.hp % boss_dmg == 0 {
        player.hp / boss_dmg
    } else {
        player.hp / boss_dmg + 1
    };
    trace!(player_turns, boss_turns);
    player_turns <= boss_turns
}

pub fn part1(input: impl Read) -> i64 {
    let shop = Shop::init();
    let mut boss = parse_enemy(input);
    let mut player = Entity::init_player();
    let mut min_cost = i64::MAX;
    for weapon in shop.weapons.iter() {
        for armour in shop.armour.iter() {
            for ring in shop.rings.iter() {
                player.equip(weapon);
                player.equip(armour);
                player.equip(ring);
                if simulate(&mut player, &mut boss) && min_cost > player.cost.into() {
                    info!(
                        "New best: {} + {} + {}: {:?}",
                        weapon.name, armour.name, ring.name, player
                    );
                    min_cost = player.cost.into();
                }
                player.unequip_all();
            }
            for rings in shop.rings.iter().combinations(2) {
                player.equip(weapon);
                player.equip(armour);
                player.equip(rings[0]);
                player.equip(rings[1]);
                if simulate(&mut player, &mut boss) && min_cost > player.cost.into() {
                    info!(
                        "New best: {} + {} + {} + {}: {:?}",
                        weapon.name, armour.name, rings[0].name, rings[1].name, player
                    );
                    min_cost = player.cost.into();
                }
                player.unequip_all();
            }
        }
    }
    min_cost
}

pub fn part2(input: impl Read) -> i64 {
    let shop = Shop::init();
    let mut boss = parse_enemy(input);
    let mut player = Entity::init_player();
    let mut max_cost = 0;
    for weapon in shop.weapons.iter() {
        for armour in shop.armour.iter() {
            for ring in shop.rings.iter() {
                player.equip(weapon);
                player.equip(armour);
                player.equip(ring);
                if !simulate(&mut player, &mut boss) && max_cost < player.cost.into() {
                    info!(
                        "New best: {} + {} + {}: {:?}",
                        weapon.name, armour.name, ring.name, player
                    );
                    max_cost = player.cost.into();
                }
                player.unequip_all();
            }
            for rings in shop.rings.iter().combinations(2) {
                player.equip(weapon);
                player.equip(armour);
                player.equip(rings[0]);
                player.equip(rings[1]);
                if !simulate(&mut player, &mut boss) && max_cost < player.cost.into() {
                    info!(
                        "New best: {} + {} + {} + {}: {:?}",
                        weapon.name, armour.name, rings[0].name, rings[1].name, player
                    );
                    max_cost = player.cost.into();
                }
                player.unequip_all();
            }
        }
    }
    max_cost
}


#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn test_entity_take_damage() {
        let mut entity = Entity::new(10, 5, 3);
        entity.take_damage(7);
        assert_eq!(entity.hp, 6); // 10 - (7 - 3) = 6

        entity.take_damage(10);
        assert_eq!(entity.hp, -1); // 6 - (10 - 3) = -1
    }

    #[test]
    fn test_entity_minimum_damage() {
        let mut entity = Entity::new(10, 5, 10);
        entity.take_damage(5);
        assert_eq!(entity.hp, 9); // 10 - max(1, 5-10) = 9
    }
}
