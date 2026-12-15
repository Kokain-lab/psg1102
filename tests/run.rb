require "json"
require_relative "../psg1102r1"

cases = JSON.parse(File.read(File.join(__dir__, "psg1102r1-cases.json"), encoding: "UTF-8"))
bad = 0
cases["lines"].each do |c|
  want = c["lines"].map { |l| { text: l["text"], tabs: l["tabs"], justify: l["justify"] } }
  got = psg1102r1_B_b__Setting_of_the_Line(c["text"])
  next if got == want
  bad += 1
  puts "lines #{c["text"].inspect} #{got.inspect}"
end
cases["width"].each do |c|
  next if (psg1102r1_B_b__Width(c["available"], c["tabs"], c["tabWidth"]) - c["out"]).abs <= 1e-9
  bad += 1
  puts "width #{c}"
end
cases["spacing"].each do |c|
  next if (psg1102r1_B_b__Spacing(c["width"], c["natural"], c["gaps"]) - c["out"]).abs <= 1e-9
  bad += 1
  puts "spacing #{c}"
end
cases["sinister"].each do |c|
  x, y = psg1102r1_B_b__Sinister_End(c["x0"], c["y0"], c["width"], c["mode"], c["line"])
  next if (x - c["x"]).abs <= 1e-9 && (y - c["y"]).abs <= 1e-9
  bad += 1
  puts "sinister #{c}"
end
cases["scaling"].each do |c|
  k, s = psg1102r1_B_b__Proportional_Scaling(c["width"], c["letters"], c["spaces"], c["gaps"])
  next if (k - c["k"]).abs <= 1e-9 && (s - c["s"]).abs <= 1e-9
  bad += 1
  puts "scaling #{c}"
end
cases["cursive"].each do |c|
  per, rem, spacing = psg1102r1_B_b__Cursive_Justification(c["width"], c["natural"], c["joins"], c["gaps"], c["spaces"], c["unit"])
  next if per == c["per"] && rem == c["rem"] && (spacing - c["spacing"]).abs <= 1e-9
  bad += 1
  puts "cursive #{c}"
end
p = psg1102r1_Table_B_3__Properties
cases["properties"].each do |k, v|
  got = k == "count" ? p.size : p[k]
  next if got == v
  bad += 1
  puts "property #{k}"
end
puts bad > 0 ? "ruby: #{bad} failed" : "ruby: ok"
exit(bad > 0 ? 1 : 0)
