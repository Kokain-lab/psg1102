#[path = "../../../psg1102r1.rs"]
mod psg1102r1;

use psg1102r1::*;
use serde_json::Value;

fn main() {
    let text = std::fs::read_to_string(concat!(env!("CARGO_MANIFEST_DIR"), "/../psg1102r1-cases.json")).unwrap();
    let cases: Value = serde_json::from_str(&text).unwrap();
    let mut bad = 0;
    for c in cases["lines"].as_array().unwrap() {
        let got = psg1102r1_B_b__Setting_of_the_Line(c["text"].as_str().unwrap());
        let want: Vec<psg1102r1_B_b__Line> = c["lines"]
            .as_array()
            .unwrap()
            .iter()
            .map(|l| psg1102r1_B_b__Line {
                text: l["text"].as_str().unwrap().to_string(),
                tabs: l["tabs"].as_u64().unwrap() as usize,
                justify: l["justify"].as_bool().unwrap(),
            })
            .collect();
        if got != want {
            bad += 1;
            println!("lines {:?} {:?}", c["text"], got);
        }
    }
    for c in cases["width"].as_array().unwrap() {
        let got = psg1102r1_B_b__Width(c["available"].as_f64().unwrap(), c["tabs"].as_u64().unwrap() as usize, c["tabWidth"].as_f64().unwrap());
        if (got - c["out"].as_f64().unwrap()).abs() > 1e-9 {
            bad += 1;
            println!("width {c}");
        }
    }
    for c in cases["spacing"].as_array().unwrap() {
        let got = psg1102r1_B_b__Spacing(c["width"].as_f64().unwrap(), c["natural"].as_f64().unwrap(), c["gaps"].as_u64().unwrap() as usize);
        if (got - c["out"].as_f64().unwrap()).abs() > 1e-9 {
            bad += 1;
            println!("spacing {c}");
        }
    }
    for (k, v) in cases["properties"].as_object().unwrap() {
        let ok = if k == "count" {
            psg1102r1_Table_B_3__Properties.len() as u64 == v.as_u64().unwrap()
        } else {
            psg1102r1_Table_B_3__Properties.iter().find(|(p, _)| p == k).map(|(_, x)| *x) == v.as_str()
        };
        if !ok {
            bad += 1;
            println!("property {k}");
        }
    }
    if psg1102r1_B_a__The_Character != '\u{2065}' {
        bad += 1;
    }
    println!("{}", if bad > 0 { format!("rust: {bad} failed") } else { "rust: ok".to_string() });
    std::process::exit(if bad > 0 { 1 } else { 0 });
}
