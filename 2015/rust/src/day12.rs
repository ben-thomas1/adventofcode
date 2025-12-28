use std::io::Read;

use serde_json::Value;
use tracing::trace;

fn dfs(value: &Value, visit: &mut impl FnMut(&Value)) {
    visit(value);

    match value {
        Value::Object(map) => {
            for v in map.values() {
                dfs(v, visit);
            }
        }
        Value::Array(arr) => {
            for v in arr {
                dfs(v, visit);
            }
        }
        _ => {}
    }
}

pub fn part1(mut input: impl Read) -> i64 {
    let mut json = String::new();
    input.read_to_string(&mut json).unwrap();
    let value = serde_json::from_str(&json).unwrap();
    let mut sum = 0;

    dfs(&value, &mut |v| {
        trace!("node: {}", v);
        match v {
            Value::Number(n) => {
                sum += n.as_i64().unwrap();
            },
            _ => {},
        }
    });
    sum
}


fn dfs_sum_null_red(value: &Value) -> i64 {
    match value {
        Value::String(_) => 0,
        Value::Bool(_) => 0,
        Value::Null => 0,
        Value::Number(n) => {
            n.as_i64().unwrap()
        },
        Value::Array(arr) => {
            let mut s = 0;
            for v in arr {
                s += dfs_sum_null_red(v);
            };
            s
        },
        Value::Object(o) => {
            let mut s = 0;
            for v in o.values() {
                if v == "red" {
                    return 0;
                }
                s += dfs_sum_null_red(v);
            }
            s
        },
    }
}

pub fn part2(mut input: impl Read) -> i64 {
    let mut json = String::new();
    input.read_to_string(&mut json).unwrap();
    let value = serde_json::from_str(&json).unwrap();
    dfs_sum_null_red(&value)
}


#[cfg(test)]
mod tests {
    use super::*;
    use std::io::Cursor;

    fn run_part1(input: &str) -> i64 {
        part1(Cursor::new(input.as_bytes()))
    }

    fn run_part2(input: &str) -> i64 {
        part2(Cursor::new(input.as_bytes()))
    }

    #[test]
    fn part1_examples() {
        assert_eq!(run_part1("[1,2,3]"), 6);
        assert_eq!(run_part1(r#"{"a":2,"b":4}"#), 6);
        assert_eq!(run_part1("[[[3]]]"), 3);
        assert_eq!(run_part1(r#"{"a":{"b":4},"c":-1}"#), 3);
        assert_eq!(run_part1(r#"{"a":[-1,1]}"#), 0);
        assert_eq!(run_part1(r#"[-1,{"a":1}]"#), 0);
        assert_eq!(run_part1("[]"), 0);
        assert_eq!(run_part1("{}"), 0);
    }

    #[test]
    fn part2_examples() {
        assert_eq!(run_part2("[1,2,3]"), 6);
        assert_eq!(run_part2(r#"[1,{"c":"red","b":2},3]"#), 4);
        assert_eq!(run_part2(r#"{"d":"red","e":[1,2,3,4],"f":5}"#), 0);
        assert_eq!(run_part2(r#"[1,"red",5]"#), 6);
    }
}
