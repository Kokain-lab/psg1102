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
for k, v in cases["properties"].items():
    got = len(psg1102r1_Table_B_3__Properties) if k == "count" else psg1102r1_Table_B_3__Properties.get(k)
    if got != v:
        bad += 1
        print("property", k)
print(f"python: {bad} failed" if bad else "python: ok")
sys.exit(1 if bad else 0)
