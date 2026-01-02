use std::{
    cmp::max,
    io::{BufRead, BufReader, Read},
    str::FromStr,
};

use anyhow::Error;
use tracing::info;

#[derive(Debug)]
struct Ingredient {
    _name: String,
    capacity: i32,
    durability: i32,
    flavor: i32,
    texture: i32,
    calories: i32,
}

impl FromStr for Ingredient {
    type Err = Error;

    fn from_str(s: &str) -> Result<Self, Self::Err> {
        let mut parts = s.split_ascii_whitespace();
        
        let name = parts
            .next()
            .ok_or_else(|| Error::msg("Missing name"))?
            .trim_end_matches(':')
            .to_string();
        
        let capacity = parse_next_value(&mut parts)?;
        let durability = parse_next_value(&mut parts)?;
        let flavor = parse_next_value(&mut parts)?;
        let texture = parse_next_value(&mut parts)?;
        
        parts.next(); // Skip "calories" label
        let calories = parts
            .next()
            .ok_or_else(|| Error::msg("Missing calories value"))?
            .parse()?;

        Ok(Self {
            _name: name,
            capacity,
            durability,
            flavor,
            texture,
            calories,
        })
    }
}

fn parse_next_value(parts: &mut std::str::SplitAsciiWhitespace) -> Result<i32, Error> {
    parts.next(); // Skip label
    parts
        .next()
        .ok_or_else(|| Error::msg("Missing value"))?
        .trim_end_matches(',')
        .parse()
        .map_err(|e| Error::msg(format!("Parse error: {}", e)))
}

fn parse_ingredients(input: impl Read) -> Vec<Ingredient> {
    let reader = BufReader::new(input);
    reader
        .lines()
        .flatten()
        .filter_map(|line| Ingredient::from_str(&line).ok())
        .collect()
}

fn calculate_score(ingredients: &[Ingredient], amounts: &[i32]) -> i64 {
    let capacity = max(
        0,
        amounts.iter().zip(ingredients).map(|(amt, ing)| amt * ing.capacity).sum::<i32>(),
    ) as i64;
    
    let durability = max(
        0,
        amounts.iter().zip(ingredients).map(|(amt, ing)| amt * ing.durability).sum::<i32>(),
    ) as i64;
    
    let flavor = max(
        0,
        amounts.iter().zip(ingredients).map(|(amt, ing)| amt * ing.flavor).sum::<i32>(),
    ) as i64;
    
    let texture = max(
        0,
        amounts.iter().zip(ingredients).map(|(amt, ing)| amt * ing.texture).sum::<i32>(),
    ) as i64;

    capacity * durability * flavor * texture
}

fn calculate_calories(ingredients: &[Ingredient], amounts: &[i32]) -> i32 {
    amounts.iter().zip(ingredients).map(|(amt, ing)| amt * ing.calories).sum()
}

pub fn part1(input: impl Read) -> i64 {
    let ingredients = parse_ingredients(input);
    info!("{:?}", ingredients);
    
    let mut max_score = 0;
    
    for a in 0..=100 {
        for b in 0..=100 - a {
            for c in 0..=100 - a - b {
                let d = 100 - a - b - c;
                let score = calculate_score(&ingredients, &[a, b, c, d]);
                max_score = max(max_score, score);
            }
        }
    }
    
    max_score
}

pub fn part2(input: impl Read) -> i64 {
    let ingredients = parse_ingredients(input);
    info!("{:?}", ingredients);

    let mut max_score = 0;

    for a in 0..=100 {
        for b in 0..=100 - a {
            for c in 0..=100 - a - b {
                let d = 100 - a - b - c;
                let amounts = [a, b, c, d];

                if calculate_calories(&ingredients, &amounts) == 500 {
                    let score = calculate_score(&ingredients, &amounts);
                    max_score = max(max_score, score);
                }
            }
        }
    }

    max_score
}


#[cfg(test)]
mod tests {
    use super::*;
    use std::io::Cursor;

    const EXAMPLE: &str = "Butterscotch: capacity -1, durability -2, flavor 6, texture 3, calories 8
Cinnamon: capacity 2, durability 3, flavor -2, texture -1, calories 3
";

    #[test]
    fn test_parse_ingredient() {
        let ing = Ingredient::from_str("Butterscotch: capacity -1, durability -2, flavor 6, texture 3, calories 8").unwrap();
        assert_eq!(ing._name, "Butterscotch");
        assert_eq!(ing.capacity, -1);
        assert_eq!(ing.durability, -2);
        assert_eq!(ing.flavor, 6);
        assert_eq!(ing.texture, 3);
        assert_eq!(ing.calories, 8);
    }

    #[test]
    fn part1_example() {
        let result = part1(Cursor::new(EXAMPLE.as_bytes()));
        assert_eq!(result, 62842880);
    }

    #[test]
    fn part2_example() {
        let result = part2(Cursor::new(EXAMPLE.as_bytes()));
        assert_eq!(result, 57600000);
    }
}
