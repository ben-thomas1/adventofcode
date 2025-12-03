/// Convert string of digits to vector of digits
fn str_to_vec(s: &str) -> Vec<u8> {
    if s.is_empty() {
        return Vec::new();
    }
    s.chars()
     .filter_map(|c| c.to_digit(10))
     .map(|d| d as u8)
     .collect()
}

fn max_joltage(bank: Vec<u8>) -> u8 {
    if bank.is_empty() {
        return 0;
    }
    let mut max = 0;
    let mut second = 0;
    for i in 0..bank.len() - 1 {
        if bank[i] > max {
            max = bank[i];
            second = 0;
        } else if bank[i] > second {
            second = bank[i];
        }
    }
    if bank[bank.len() - 1] > second {
        second = bank[bank.len() - 1];
    }
    max * 10 + second
}

pub fn joltage_from_bank(s: &str) -> u8 {
    let bank = str_to_vec(s);
    max_joltage(bank)
}

pub fn max_joltage_v2(bank: Vec<u8>, n_batteries: usize) -> u64 {
    if bank.len() <= n_batteries {
        return vec_to_int(bank);
    }
    let mut rtn = Vec::new();
    let mut last_idx = 0;
    let mut curr_max = 0;
    for rem in (1..n_batteries+1).rev() {
        for i in last_idx..bank.len() - rem + 1 {
            if bank[i] > curr_max {
                curr_max = bank[i];
                last_idx = i + 1;
                // if bank[i] == 9 {
                //     break;
                // }
            }
        }
        rtn.push(curr_max);
        curr_max = 0;
    }
    vec_to_int(rtn)
}

pub fn joltage_from_bank_v2(s: &str, n_batteries: usize) -> u64 {
    let bank = str_to_vec(s);
    max_joltage_v2(bank, n_batteries)
}

fn vec_to_int(v: Vec<u8>) -> u64 {
    let mut out = 0;
    for (i, val) in v.into_iter().rev().enumerate() {
        out += 10u64.pow(i as u32) * val as u64;
    }
    out
}


#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn test_str_to_vec() {
        assert_eq!(str_to_vec("123"), Vec::from([1, 2, 3]));
        assert_eq!(str_to_vec(""), Vec::new());
        assert_eq!(str_to_vec("1"), Vec::from([1u8]));
        assert_eq!(str_to_vec("059"), Vec::from([0, 5, 9]));
        assert_eq!(str_to_vec("abc"), Vec::new(), "Should ignore non-digit characters");
        assert_eq!(str_to_vec("1a2b3"), Vec::from([1, 2, 3]), "Should filter out non-digit characters");
    }

    #[test]
    fn test_max_joltage() {
        assert_eq!(max_joltage(Vec::from([1,2,3])), 23);
        assert_eq!(max_joltage(Vec::from([9,8,7])), 98);
        assert_eq!(max_joltage(Vec::from([1,2,7,5,3,4,7])), 77);
        assert_eq!(max_joltage(Vec::from([5])), 5);
        assert_eq!(max_joltage(Vec::new()), 0);
    }

    #[test]
    fn test_max_joltage_v2() {
        assert_eq!(max_joltage_v2(Vec::from([1,2,3]), 2), 23);
        assert_eq!(max_joltage_v2(Vec::from([9,8,7]), 2), 98);
        assert_eq!(max_joltage_v2(Vec::from([1,2,7,5,3,4,7]), 2), 77);
        assert_eq!(max_joltage_v2(Vec::from([5]), 2), 5);
        assert_eq!(max_joltage_v2(Vec::new(), 2), 0);
    }

    #[test]
    fn test_vec_to_int() {
        assert_eq!(vec_to_int(Vec::from([1,2,3])), 123);
        assert_eq!(vec_to_int(Vec::from([9,8,7])), 987);
        assert_eq!(vec_to_int(Vec::from([1,2,7,5,3,4,7])), 1275347);
        assert_eq!(vec_to_int(Vec::from([5])), 5);
        assert_eq!(vec_to_int(Vec::new()), 0);
    }
}

