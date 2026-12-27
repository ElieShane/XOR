use std::io::{self, Write};

fn ask(prompt: &str) -> Option<String> {
    print!("{prompt}");
    io::stdout().flush().ok()?;
    let mut s = String::new();
    if io::stdin().read_line(&mut s).ok()? == 0 {
        return None;
    }
    Some(s.trim().to_string())
}

fn convert(s: &str, to_gray: bool) -> String {
    let mut prev = 0;
    s.bytes()
        .map(|c| {
            let bit = c - b'0';
            let res = prev ^ bit;
            prev = if to_gray { bit } else { res };
            (b'0' + res) as char
        })
        .collect()
}

fn main() {
    loop {
        println!("\n\x1b[96m== XOR TRUTH CONVERTER ==\x1b[0m");
        println!(" 1) Binary -> Gray\n 2) Gray -> Binary\n 3) XOR truth table\n 0) Exit");
        let Some(mode) = ask("\x1b[93mChoose: \x1b[0m") else { break };
        match mode.as_str() {
            "0" => break,
            "3" => println!(" A B | A^B\n 0 0 |  0\n 0 1 |  1\n 1 0 |  1\n 1 1 |  0"),
            "1" | "2" => {
                let Some(s) = ask("Enter bits: ") else { break };
                if s.is_empty() || !s.bytes().all(|c| c == b'0' || c == b'1') {
                    println!("\x1b[91mUse only 0 and 1\x1b[0m");
                    continue;
                }
                println!("\x1b[92mResult ({} bits): {}\x1b[0m", s.len(), convert(&s, mode == "1"));
            }
            _ => println!("\x1b[91mInvalid choice\x1b[0m"),
        }
    }
}
