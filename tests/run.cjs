const path = require("path");
const lib = require(path.join(__dirname, "..", "psg1102r1.js"));
const cases = require(path.join(__dirname, "psg1102r1-cases.json"));

let bad = 0;
const near = (a, b) => Math.abs(a - b) < 1e-9;
for (const c of cases.lines) {
  const got = JSON.stringify(lib.psg1102r1_B_b__Setting_of_the_Line(c.text));
  if (got !== JSON.stringify(c.lines)) {
    bad++;
    console.log("lines", JSON.stringify(c.text), got);
  }
}
for (const c of cases.width) {
  if (!near(lib.psg1102r1_B_b__Width(c.available, c.tabs, c.tabWidth), c.out)) bad++, console.log("width", c);
}
for (const c of cases.spacing) {
  if (!near(lib.psg1102r1_B_b__Spacing(c.width, c.natural, c.gaps), c.out)) bad++, console.log("spacing", c);
}
for (const c of cases.sinister) {
  const [x, y] = lib.psg1102r1_B_b__Sinister_End(c.x0, c.y0, c.width, c.mode, c.line);
  if (!near(x, c.x) || !near(y, c.y)) bad++, console.log("sinister", c);
}
for (const c of cases.scaling) {
  const [k, s] = lib.psg1102r1_B_b__Proportional_Scaling(c.width, c.letters, c.spaces, c.gaps);
  if (!near(k, c.k) || !near(s, c.s)) bad++, console.log("scaling", c);
}
for (const c of cases.cursive) {
  const [per, rem, spacing] = lib.psg1102r1_B_b__Cursive_Justification(c.width, c.natural, c.joins, c.gaps, c.spaces, c.unit);
  if (per !== c.per || rem !== c.rem || !near(spacing, c.spacing)) bad++, console.log("cursive", c);
}
const p = lib.psg1102r1_Table_B_3__Properties;
for (const [k, v] of Object.entries(cases.properties)) {
  const got = k === "count" ? Object.keys(p).length : p[k];
  if (got !== v) bad++, console.log("property", k, got);
}
console.log(bad ? `js: ${bad} failed` : "js: ok");
process.exit(bad ? 1 : 0);
