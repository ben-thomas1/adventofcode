use std::{io::{BufRead, BufReader, Read}, str::FromStr};

use anyhow::{Error};
use tracing::{debug, instrument, trace};

#[derive(Debug)]
enum Register {
    A, B,
}

impl FromStr for Register {
    type Err = Error;
    fn from_str(s: &str) -> Result<Self, Self::Err> {
        let reg = match s {
            "a" => Register::A,
            "b" => Register::B,
            _ => unreachable!("Only 'a' and 'b' registers supported."),
        };
        Ok(reg)
    }
}

#[derive(Debug)]
struct Registers {
    a: u32, b: u32,
}

impl Default for Registers {
    fn default() -> Self {
        Self { a: 0, b: 0 }
    }
}

#[derive(Debug)]
enum Instruction {
    Hlf(Register),
    Tpl(Register),
    Inc(Register),
    Jmp(i32),
    Jie(Register, i32),
    Jio(Register, i32), // Jump if ONE
}

impl FromStr for Instruction {
    type Err = Error;
    #[instrument]
    fn from_str(s: &str) -> Result<Self, Self::Err> {
        let mut parts = s.split_ascii_whitespace();
        let inst_str = parts.next().unwrap();
        let a1 = parts.next().unwrap();
        let inst = match inst_str {
            "hlf" => { Instruction::Hlf(Register::from_str(a1).unwrap()) },
            "tpl" => { Instruction::Tpl(Register::from_str(a1).unwrap()) },
            "inc" => { Instruction::Inc(Register::from_str(a1).unwrap()) },
            "jmp" => { Instruction::Jmp(a1.parse().unwrap()) },
            "jie" => {
                let offset = parts.next().unwrap();
                let a1 = a1.trim_end_matches(',');
                Instruction::Jie(Register::from_str(a1).unwrap(), offset.parse().unwrap())
            },
            "jio" => {
                let offset = parts.next().unwrap();
                let a1 = a1.trim_end_matches(',');
                Instruction::Jio(Register::from_str(a1).unwrap(), offset.parse().unwrap())
            },
            _ => unreachable!("Unrecognised instruction: {}", inst_str),
        };
        trace!("{:?}", inst);
        Ok(inst)
    }
}

#[derive(Debug, Default)]
struct Program {
    instructions: Vec<Instruction>,
}

impl Program {
    fn load(input: impl Read) -> Self {
        let mut prog = Vec::new();
        let reader = BufReader::new(input);
        for line in reader.lines().flatten() {
            prog.push(Instruction::from_str(&line).unwrap());
        }
        Self { instructions: prog }
    }

    fn get(&self, pc: usize) -> &Instruction {
        &self.instructions[pc]
    }
}

#[derive(Debug, Default)]
struct Computer {
    reg: Registers,
    pc: usize,
}

impl Computer {
    fn add_offset_to_pc(&mut self, offset: i32) -> bool {
        if offset < 0 {
            if -offset as usize > self.pc {
                return false;
            }
            self.pc -= (-offset) as usize;
        } else {
            self.pc += offset as usize;
        }
        true
    }

    fn run(&mut self, prog: &Program) {
        while self.pc < prog.instructions.len() && self.step(prog.get(self.pc)) {
            continue;
        }
    }

    #[instrument(skip(self))]
    fn step(&mut self, inst: &Instruction) -> bool {
        let cont = match inst {
            Instruction::Hlf(reg) => {
                match reg {
                    Register::A => self.reg.a /= 2,
                    Register::B => self.reg.b /= 2,
                };
                self.pc += 1;
                true
            },
            Instruction::Tpl(reg) => {
                match reg {
                    Register::A => self.reg.a *= 3,
                    Register::B => self.reg.b *= 3,
                };
                self.pc += 1;
                true
            },
            Instruction::Inc(reg) => {
                match reg {
                    Register::A => self.reg.a += 1,
                    Register::B => self.reg.b += 1,
                };
                self.pc += 1;
                true
            },
            Instruction::Jmp(offset) => {
                self.add_offset_to_pc(*offset)
            },
            Instruction::Jie(reg, offset) => {
                let should_jump = match reg {
                    Register::A => self.reg.a % 2 == 0,
                    Register::B => self.reg.b % 2 == 0,
                };
                if should_jump {
                    self.add_offset_to_pc(*offset)
                } else {
                    self.pc += 1;
                    true
                }
            },
            Instruction::Jio(reg, offset) => {
                let should_jump = match reg {
                    Register::A => self.reg.a == 1,
                    Register::B => self.reg.b == 1,
                };
                if should_jump {
                    self.add_offset_to_pc(*offset)
                } else {
                    self.pc += 1;
                    true
                }
            },
        };
        trace!("{:?}", self);
        cont
    }
}

pub fn part1(input: impl Read) -> i64 {
    let mut comp = Computer::default();
    debug!("Computer: {:?}", comp);
    let prog = Program::load(input);
    debug!("Program: {:?}", prog);
    comp.run(&prog);
    debug!("Computer: {:?}", comp);
    comp.reg.b.into()
}

pub fn part2(input: impl Read) -> i64 {
    let mut comp = Computer::default();
    comp.reg.a = 1;
    debug!("Computer: {:?}", comp);
    let prog = Program::load(input);
    debug!("Program: {:?}", prog);
    comp.run(&prog);
    debug!("Computer: {:?}", comp);
    comp.reg.b.into()
}


#[cfg(test)]
mod tests {
    use super::*;
    use std::io::Cursor;

    #[test]
    fn test_register_parse() {
        assert!(matches!("a".parse::<Register>().unwrap(), Register::A));
        assert!(matches!("b".parse::<Register>().unwrap(), Register::B));
    }

    #[test]
    fn test_instruction_parse() {
        let inst = Instruction::from_str("inc a").unwrap();
        assert!(matches!(inst, Instruction::Inc(Register::A)));

        let inst = Instruction::from_str("jmp +2").unwrap();
        assert!(matches!(inst, Instruction::Jmp(2)));

        let inst = Instruction::from_str("jie a, +4").unwrap();
        assert!(matches!(inst, Instruction::Jie(Register::A, 4)));
    }

}
