import json
import os
import sys

sys.dont_write_bytecode = True
here = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(here))

from psg1102r1 import *

with open(os.path.join(here, "psg1102r1-cases.json"), encoding="utf-8") as f:
    cases = json.load(f)

bad = 0
for c in cases["lines"]:
    got = psg1102r1_B_b__Setting_of_the_Line(c["text"])
    if got != c["lines"]:
        bad += 1
        print("lines", ascii(c["text"]), ascii(got))
for c in cases["width"]:
    if abs(psg1102r1_B_b__Width(c["available"], c["tabs"], c["tabWidth"]) - c["out"]) > 1e-9:
        bad += 1
        print("width", c)
for c in cases["spacing"]:
    if abs(psg1102r1_B_b__Spacing(c["width"], c["natural"], c["gaps"]) - c["out"]) > 1e-9:
        bad += 1
        print("spacing", c)
for c in cases["sinister"]:
    x, y = psg1102r1_B_b__Sinister_End(c["x0"], c["y0"], c["width"], c["mode"], c["line"])
    if abs(x - c["x"]) > 1e-9 or abs(y - c["y"]) > 1e-9:
        bad += 1
        print("sinister", c)
for c in cases["scaling"]:
    k, s = psg1102r1_B_b__Proportional_Scaling(c["width"], c["letters"], c["spaces"], c["gaps"])
    if abs(k - c["k"]) > 1e-9 or abs(s - c["s"]) > 1e-9:
        bad += 1
        print("scaling", c)
for c in cases["cursive"]:
    per, rem, spacing = psg1102r1_B_b__Cursive_Justification(c["width"], c["natural"], c["joins"], c["gaps"], c["spaces"], c["unit"])
    if per != c["per"] or rem != c["rem"] or abs(spacing - c["spacing"]) > 1e-9:
        bad += 1
        print("cursive", c)
for k, v in cases["properties"].items():
    got = len(psg1102r1_Table_B_3__Properties) if k == "count" else psg1102r1_Table_B_3__Properties.get(k)
    if got != v:
        bad += 1
        print("property", k)
print(f"python: {bad} failed" if bad else "python: ok")
sys.exit(1 if bad else 0)
