use std::{collections::HashSet, fmt::Error, io::{BufReader, BufRead, Read}, str::FromStr};

use tracing::{debug, instrument, trace};


enum MatchType {
    Equal,
    Greater,
    Lesser,
}

#[derive(Debug, PartialEq, Eq, Hash)]
struct Aunt {
    id: u32,
    children: Option<u32>,
    cats: Option<u32>,
    samoyeds: Option<u32>,
    pomeranians: Option<u32>,
    akitas: Option<u32>,
    vizslas: Option<u32>,
    goldfish: Option<u32>,
    trees: Option<u32>,
    cars: Option<u32>,
    perfumes: Option<u32>,

}

impl Aunt {
    fn target() -> Self {
        Aunt {
            id: 0,
            children: Some(3), cats: Some(7),
            samoyeds: Some(2), pomeranians: Some(3), akitas: Some(0), vizslas: Some(0),
            goldfish: Some(5), trees: Some(3), cars: Some(2), perfumes: Some(1),
        }
    }

    fn maybe_eq<T: PartialEq>(a: Option<T>, b: Option<T>) -> bool {
        match (a, b) {
            (Some(x), Some(y)) => x == y,
            _ => true,
        }
    }

    fn is_maybe_match(&self, other: &Aunt) -> bool {
        Aunt::maybe_eq(self.children, other.children)
            && Aunt::maybe_eq(self.cats, other.cats)
            && Aunt::maybe_eq(self.samoyeds, other.samoyeds)
            && Aunt::maybe_eq(self.pomeranians, other.pomeranians)
            && Aunt::maybe_eq(self.akitas, other.akitas)
            && Aunt::maybe_eq(self.vizslas, other.vizslas)
            && Aunt::maybe_eq(self.goldfish, other.goldfish)
            && Aunt::maybe_eq(self.trees, other.trees)
            && Aunt::maybe_eq(self.cars, other.cars)
            && Aunt::maybe_eq(self.perfumes, other.perfumes)
    }

    fn maybe_eq_pt2<T: PartialEq + PartialOrd>(a: Option<T>, b: Option<T>, mtype: MatchType) -> bool {
        match (a, b, mtype) {
            (Some(x), Some(y), MatchType::Equal) => x == y,
            (Some(x), Some(y), MatchType::Greater) => x < y,
            (Some(x), Some(y), MatchType::Lesser) => x > y,
            _ => true,
        }
    }

    fn is_maybe_match_pt_2(&self, other: &Aunt) -> bool {
        Aunt::maybe_eq_pt2(self.children,    other.children,    MatchType::Equal) &&
        Aunt::maybe_eq_pt2(self.cats,        other.cats,        MatchType::Greater) &&
        Aunt::maybe_eq_pt2(self.samoyeds,    other.samoyeds,    MatchType::Equal) &&
        Aunt::maybe_eq_pt2(self.pomeranians, other.pomeranians, MatchType::Lesser) &&
        Aunt::maybe_eq_pt2(self.akitas,      other.akitas,      MatchType::Equal) &&
        Aunt::maybe_eq_pt2(self.vizslas,     other.vizslas,     MatchType::Equal) &&
        Aunt::maybe_eq_pt2(self.goldfish,    other.goldfish,    MatchType::Lesser) &&
        Aunt::maybe_eq_pt2(self.trees,       other.trees,       MatchType::Greater) &&
        Aunt::maybe_eq_pt2(self.cars,        other.cars,        MatchType::Equal) &&
        Aunt::maybe_eq_pt2(self.perfumes,    other.perfumes,    MatchType::Equal)
    }
}

impl Default for Aunt {
    fn default() -> Self {
        Aunt {
            id: 0,
            children: None, cats: None,
            samoyeds: None, pomeranians: None, akitas: None, vizslas: None,
            goldfish: None, trees: None, cars: None, perfumes: None
        }
    }
}

impl FromStr for Aunt {
    type Err = Error;
    #[instrument]
    fn from_str(s: &str) -> Result<Self, Self::Err> {
        let mut words = s.split_ascii_whitespace();
        words.next().unwrap();
        let id = words.next().unwrap().trim_end_matches(':').parse().unwrap();
        trace!(id);
        let mut aunt = Aunt::default();
        aunt.id = id;
        while let Some(item) = words.next() {
            let item = item.trim_end_matches(':');
            let num = words.next().unwrap().trim_end_matches(',').parse().unwrap();
            trace!(item, num);
            match item {
                "children" => aunt.children = Some(num),
                "cats" => aunt.cats = Some(num),
                "samoyeds" => aunt.samoyeds = Some(num),
                "pomeranians" => aunt.pomeranians = Some(num),
                "akitas" => aunt.akitas = Some(num),
                "vizslas" => aunt.vizslas = Some(num),
                "goldfish" => aunt.goldfish = Some(num),
                "trees" => aunt.trees = Some(num),
                "cars" => aunt.cars = Some(num),
                "perfumes" => aunt.perfumes = Some(num),
                _ => unreachable!(),
            }
        };
        Ok(aunt)
    }
}


pub fn part1(input: impl Read) -> i64 {
    let mut aunts = HashSet::new();
    let reader = BufReader::new(input);
    for line in reader.lines().flatten() {
        trace!(line);
        let aunt = Aunt::from_str(&line).unwrap();
        trace!("{:?}", aunt);
        aunts.insert(aunt);
    }
    let target = Aunt::target();
    debug!("Target: {:?}", target);
    debug!("Aunts len: {}", aunts.len());
    aunts.retain(|x| target.is_maybe_match(x));
    debug!("Aunts len: {}", aunts.len());
    for aunt in aunts.iter() {
        trace!("{:?}", aunt);
    }
    assert!(aunts.len() == 1);
    aunts.iter().next().unwrap().id.into()
}

pub fn part2(input: impl Read) -> i64 {
    let mut aunts = HashSet::new();
    let reader = BufReader::new(input);
    for line in reader.lines().flatten() {
        trace!(line);
        let aunt = Aunt::from_str(&line).unwrap();
        trace!("{:?}", aunt);
        aunts.insert(aunt);
    }
    let target = Aunt::target();
    debug!("Target: {:?}", target);
    debug!("Aunts len: {}", aunts.len());
    aunts.retain(|x| target.is_maybe_match_pt_2(x));
    debug!("Aunts len: {}", aunts.len());
    for aunt in aunts.iter() {
        trace!("{:?}", aunt);
    }
    assert!(aunts.len() == 1);
    aunts.iter().next().unwrap().id.into()
}


#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn test_maybe_eq() {
        assert!(Aunt::maybe_eq(Some(3), Some(3)));
        assert!(!Aunt::maybe_eq(Some(3), Some(4)));
        assert!(Aunt::maybe_eq(Some(3), None));
        assert!(Aunt::maybe_eq(None, Some(3)));
        assert!(Aunt::maybe_eq::<i32>(None, None));
    }

    #[test]
    fn test_target() {
        let target = Aunt::target();
        assert_eq!(target.children, Some(3));
        assert_eq!(target.cats, Some(7));
        assert_eq!(target.goldfish, Some(5));
    }
}
