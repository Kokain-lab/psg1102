import Foundation

let data = try! Data(contentsOf: URL(fileURLWithPath: CommandLine.arguments[1]))
let cases = try! JSONSerialization.jsonObject(with: data) as! [String: Any]

func num(_ o: Any?) -> NSNumber {
    return o as! NSNumber
}

var bad = 0
for c in cases["lines"] as! [[String: Any]] {
    let got = psg1102r1_B_b__Setting_of_the_Line(c["text"] as! String)
    let want = (c["lines"] as! [[String: Any]]).map {
        psg1102r1_B_b__Line(text: $0["text"] as! String, tabs: num($0["tabs"]).intValue, justify: num($0["justify"]).boolValue)
    }
    if got != want {
        bad += 1
        print("lines", (c["text"] as! String).debugDescription)
    }
}
for c in cases["width"] as! [[String: Any]] {
    let got = psg1102r1_B_b__Width(num(c["available"]).doubleValue, num(c["tabs"]).intValue, num(c["tabWidth"]).doubleValue)
    if abs(got - num(c["out"]).doubleValue) > 1e-9 {
        bad += 1
        print("width", c)
    }
}
for c in cases["spacing"] as! [[String: Any]] {
    let got = psg1102r1_B_b__Spacing(num(c["width"]).doubleValue, num(c["natural"]).doubleValue, num(c["gaps"]).intValue)
    if abs(got - num(c["out"]).doubleValue) > 1e-9 {
        bad += 1
        print("spacing", c)
    }
}
for c in cases["sinister"] as! [[String: Any]] {
    let got = psg1102r1_B_b__Sinister_End(num(c["x0"]).doubleValue, num(c["y0"]).doubleValue, num(c["width"]).doubleValue, c["mode"] as! String, num(c["line"]).intValue)
    if got == nil || abs(got!.0 - num(c["x"]).doubleValue) > 1e-9 || abs(got!.1 - num(c["y"]).doubleValue) > 1e-9 {
        bad += 1
        print("sinister", c)
    }
}
for c in cases["scaling"] as! [[String: Any]] {
    let (k, s) = psg1102r1_B_b__Proportional_Scaling(num(c["width"]).doubleValue, num(c["letters"]).doubleValue, num(c["spaces"]).doubleValue, num(c["gaps"]).intValue)
    if abs(k - num(c["k"]).doubleValue) > 1e-9 || abs(s - num(c["s"]).doubleValue) > 1e-9 {
        bad += 1
        print("scaling", c)
    }
}
for c in cases["cursive"] as! [[String: Any]] {
    let (per, rem, spacing) = psg1102r1_B_b__Cursive_Justification(num(c["width"]).doubleValue, num(c["natural"]).doubleValue, num(c["joins"]).intValue, num(c["gaps"]).intValue, num(c["spaces"]).intValue, num(c["unit"]).doubleValue)
    if per != num(c["per"]).intValue || rem != num(c["rem"]).intValue || abs(spacing - num(c["spacing"]).doubleValue) > 1e-9 {
        bad += 1
        print("cursive", c)
    }
}
for (k, v) in cases["properties"] as! [String: Any] {
    let ok: Bool
    if k == "count" {
        ok = psg1102r1_Table_B_3__Properties.count == num(v).intValue
    } else {
        ok = psg1102r1_Table_B_3__Properties.first { $0.key == k }?.value == (v as! String)
    }
    if !ok {
        bad += 1
        print("property", k)
    }
}
print(bad > 0 ? "swift: \(bad) failed" : "swift: ok")
exit(bad > 0 ? 1 : 0)
