use std::{fmt::{self, Display, Error, Write}, fs, io::{BufRead, BufReader, Read}, str::FromStr};

use tracing::{debug, instrument, trace, warn};


#[derive(Debug)]
enum Op {
    And,
    Or,
    Not,
    Lshift,
    Rshift,
}

impl FromStr for Op {
    type Err = Error;
    #[instrument]
    fn from_str(s: &str) -> Result<Self, Self::Err> {
        trace!("Parsing '{s}' into Op");
        let out = match s {
            "AND"    => Self::And,
            "OR"     => Self::Or,
            "NOT"    => Self::Not,
            "LSHIFT" => Self::Lshift,
            "RSHIFT" => Self::Rshift,
            _ => return Err(Error),
        };
        trace!("{}", out);
        Ok(out)
    }    
}

impl Display for Op {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        match &self {
            Op::And => writeln!(f, "Op::And"),
            Op::Or => writeln!(f, "Op::Or"),
            Op::Not => writeln!(f, "Op::Not"),
            Op::Lshift => writeln!(f, "Op::Lshift"),
            Op::Rshift => writeln!(f, "Op::Rshift"),
        }
    }
}

#[derive(Debug)]
enum Operand {
    Func(String),
    Lit(i64),
}

impl FromStr for Operand {
    type Err = Error;
    fn from_str(s: &str) -> Result<Self, Self::Err> {
        match s.parse() {
            Ok(val) => Ok(Self::Lit(val)),
            Err(_) => Ok(Self::Func(s.to_string())),
        }
    }
}

impl Display for Operand {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        match &self {
            Operand::Func(fname) => write!(f, "{fname}()"),
            Operand::Lit(int)       => write!(f, "{int}"),
        }
    }
}

#[derive(Debug)]
struct Function {
    name: String,
    op: Option<Op>,
    vals: Vec<Operand>,
}

impl Default for Function {
    fn default() -> Self {
        Function {
            name: String::new(),
            op: None,
            vals: Vec::new(),
        }
    }
}

impl FromStr for Function {
    type Err = Error;
    #[instrument]
    fn from_str(s: &str) -> Result<Self, Self::Err> {
        let mut f = Function::default();
        let mut parts = s.split(" -> ");
        let inputs = parts.next().unwrap();
        for part in inputs.split_whitespace() {
            trace!(part);
            if let Ok(op) = Op::from_str(part) {
                trace!("{}", op);
                f.op = Some(op);
                continue;
            }
            f.vals.push(Operand::from_str(part).unwrap());
        }
        f.name = parts.next().unwrap().to_string();
        Ok(f)
    }
}

impl Display for Function {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        writeln!(f, "#[cached]\nfn {}() -> i64 {{", self.name)?;
        match &self.op {
            None => writeln!(f, "    {}", self.vals[0])?,
            Some(op) => match op {
                Op::And    => writeln!(f, "    {} & {}",  self.vals[0], self.vals[1])?,
                Op::Or     => writeln!(f, "    {} | {}",  self.vals[0], self.vals[1])?,
                Op::Not    => writeln!(f, "    !{}",      self.vals[0])?,
                Op::Lshift => writeln!(f, "    {} << {}", self.vals[0], self.vals[1])?,
                Op::Rshift => writeln!(f, "    {} >> {}", self.vals[0], self.vals[1])?,
            },
        }
        writeln!(f, "}}\n")
    }
}

pub fn part1(input: impl Read) -> i64 {
    let reader = BufReader::new(input);
    let mut out = String::new();
    writeln!(&mut out, "use cached::proc_macro::cached;\n").unwrap();
    for line in reader.lines() {
        let line = line.unwrap();
        debug!(line);
        let func = Function::from_str(&line[..]).unwrap();
        debug!("{:?}", func);
        writeln!(&mut out, "{}", func).unwrap();
    }
    writeln!(out, "fn main() {{ println!(\"{{}}\", a()) }}\n").unwrap();
    fs::write("7sol.rs", out).unwrap();
    warn!("You must compile and run 7sol.rs to get the answer!");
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
    fn test_operand_parse() {
        assert!(matches!("123".parse::<Operand>().unwrap(), Operand::Lit(123)));
        assert!(matches!("x".parse::<Operand>().unwrap(), Operand::Func(_)));
    }

    #[test]
    fn test_op_parse() {
        assert!(matches!("AND".parse::<Op>().unwrap(), Op::And));
        assert!(matches!("OR".parse::<Op>().unwrap(), Op::Or));
        assert!(matches!("NOT".parse::<Op>().unwrap(), Op::Not));
        assert!(matches!("LSHIFT".parse::<Op>().unwrap(), Op::Lshift));
        assert!(matches!("RSHIFT".parse::<Op>().unwrap(), Op::Rshift));
    }

    #[test]
    fn test_function_parse() {
        let func = Function::from_str("123 -> x").unwrap();
        assert_eq!(func.name, "x");
        assert!(func.op.is_none());
        assert_eq!(func.vals.len(), 1);

        let func = Function::from_str("x AND y -> z").unwrap();
        assert_eq!(func.name, "z");
        assert!(matches!(func.op, Some(Op::And)));
        assert_eq!(func.vals.len(), 2);
    }
}
