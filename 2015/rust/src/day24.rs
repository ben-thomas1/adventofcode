// use std::{cmp::min, io::{BufRead, BufReader, Read}, u64};

// use ahash::HashSet;
// use itertools::Itertools;
// use tracing::{trace, info};


// fn parse_input(input: impl Read) -> Vec<u32> {
//     let mut vals = Vec::new();
//     let reader = BufReader::new(input);
//     for line in reader.lines().flatten() {
//         vals.push(line.parse().unwrap());
//     }
//     vals
// }

// fn copy_remove_elements(vals: &Vec<u32>, comb: &Vec<&u32>) -> Vec<u32> {
//     let mut new_vals: HashSet<u32> = vals.iter().copied().collect();
//     for val in comb {
//         new_vals.remove(val);
//     }
//     new_vals.iter().copied().collect()
// }

// fn try_balance_2(vals: Vec<u32>, tgt: u32) -> bool {
//     for i in 1..vals.len() / 2 {
//         for comb in vals.iter().combinations(i) {
//             if comb.iter().copied().sum::<u32>() == tgt {
//                 return true
//             }
//         }
//     }
//     false
// }

// fn quantum_entanglement(vals: Vec<&u32>) -> u64 {
//     let mut qe: u64 = 1;
//     for val in vals {
//         qe *= (*val) as u64;
//     }
//     qe
// }

// pub fn part1(input: impl Read) -> i64 {
//     let vals = parse_input(input);
//     let sm: u32 = vals.iter().sum();
//     debug_assert!(sm % 3 == 0);
//     let target = sm / 3;
//     info!(target);
//     let mut min_qe = u64::MAX;
//     for i in 1..vals.len() / 3 {
//         for comb in vals.iter().combinations(i) {
//             let s = comb.iter().copied().sum::<u32>();
//             if s == target {
//                 let reduced_vals = copy_remove_elements(&vals, &comb);
//                 if try_balance_2(reduced_vals, target) {
//                     info!("Found: {:?}", comb);
//                     min_qe = min(min_qe, quantum_entanglement(comb));
//                 }
//             }
//         }
//         if min_qe != u64::MAX {
//             break;
//         }
//     }
//     min_qe.try_into().unwrap()
// }

// pub fn part2(input: impl Read) -> i64 {
//     let vals = parse_input(input);
//     let sm: u32 = vals.iter().sum();
//     debug_assert!(sm % 3 == 0);
//     let target = sm / 3;
//     info!(target);
//     let mut min_qe = u64::MAX;
//     for i in 1..vals.len() / 3 {
//         for comb in vals.iter().combinations(i) {
//             let s = comb.iter().copied().sum::<u32>();
//             if s == target {
//                 let reduced_vals = copy_remove_elements(&vals, &comb);
//                 if try_balance_3(reduced_vals, target) {
//                     info!("Found: {:?}", comb);
//                     min_qe = min(min_qe, quantum_entanglement(comb));
//                 }
//             }
//         }
//         if min_qe != u64::MAX {
//             break;
//         }
//     }
//     min_qe.try_into().unwrap()
// }



use std::io::{BufRead, BufReader, Read};
use itertools::Itertools;

/// Parse the input into a vector of package weights.
fn parse_input(input: impl Read) -> Vec<u32> {
    BufReader::new(input)
        .lines()
        .filter_map(Result::ok)
        .filter_map(|line| line.parse().ok())
        .collect()
}

/// Calculate the quantum entanglement (product) of a set of packages.
fn quantum_entanglement(packages: &[&u32]) -> u64 {
    packages.iter().map(|&&weight| weight as u64).product()
}

/// Check if the remaining packages can be split into `num_groups` groups with the target weight.
fn can_partition(packages: &[u32], target: u32, num_groups: usize) -> bool {
    if num_groups == 1 {
        // Base case: if we only need one group, check if the sum equals target
        return packages.iter().sum::<u32>() == target;
    }

    // Try to find at least one valid combination for the first group
    // We only need to check up to half the remaining packages
    let max_size = packages.len() / num_groups;
    
    for size in 1..=max_size {
        for combo in packages.iter().enumerate().combinations(size) {
            let sum: u32 = combo.iter().map(|&(_, &weight)| weight).sum();
            
            if sum == target {
                // Remove the selected packages and recursively check the rest
                let remaining: Vec<u32> = packages
                    .iter()
                    .enumerate()
                    .filter(|(i, _)| !combo.iter().any(|(j, _)| i == j))
                    .map(|(_, &w)| w)
                    .collect();
                
                if can_partition(&remaining, target, num_groups - 1) {
                    return true;
                }
            }
        }
    }
    
    false
}

/// Find the minimum quantum entanglement for the first passenger compartment.
fn find_min_quantum_entanglement(packages: Vec<u32>, num_compartments: usize) -> u64 {
    let total: u32 = packages.iter().sum();
    
    // Ensure packages can be evenly divided
    assert_eq!(total % num_compartments as u32, 0, 
               "Total weight must be divisible by number of compartments");
    
    let target = total / num_compartments as u32;
    
    // Sort packages in descending order for better pruning
    let mut packages = packages;
    packages.sort_by(|a, b| b.cmp(a));
    
    // Try increasingly larger group sizes for the first compartment
    for group_size in 1..packages.len() {
        let mut min_qe = u64::MAX;
        let mut found = false;
        
        for combo in packages.iter().combinations(group_size) {
            let sum: u32 = combo.iter().copied().sum();
            
            if sum == target {
                // Check if the remaining packages can be partitioned
                let remaining: Vec<u32> = packages
                    .iter()
                    .filter(|&pkg| !combo.contains(&pkg))
                    .copied()
                    .collect();
                
                if can_partition(&remaining, target, num_compartments - 1) {
                    let qe = quantum_entanglement(&combo);
                    min_qe = min_qe.min(qe);
                    found = true;
                }
            }
        }
        
        // If we found valid configurations at this size, return the minimum
        if found {
            return min_qe;
        }
    }
    
    panic!("No valid configuration found");
}

pub fn part1(input: impl Read) -> i64 {
    let packages = parse_input(input);
    let qe = find_min_quantum_entanglement(packages, 3);
    qe.try_into().unwrap()
}

pub fn part2(input: impl Read) -> i64 {
    let packages = parse_input(input);
    let qe = find_min_quantum_entanglement(packages, 4);
    qe.try_into().unwrap()
}

#[cfg(test)]
mod tests {
    use super::*;

    const EXAMPLE: &str = "1\n2\n3\n4\n5\n7\n8\n9\n10\n11";

    #[test]
    fn test_part1_example() {
        assert_eq!(part1(EXAMPLE.as_bytes()), 99);
    }

    #[test]
    fn test_part2_example() {
        assert_eq!(part2(EXAMPLE.as_bytes()), 44);
    }

    #[test]
    fn test_quantum_entanglement() {
        let packages = vec![9, 11];
        let refs: Vec<&u32> = packages.iter().collect();
        assert_eq!(quantum_entanglement(&refs), 99);
    }

    #[test]
    fn test_can_partition_simple() {
        let packages = vec![1, 2, 3];
        assert!(can_partition(&packages, 3, 2));
    }
}

