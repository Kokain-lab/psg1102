using System;
using System.IO;
using System.Linq;
using System.Text.Json;
using static psg1102r1;

var cases = JsonDocument.Parse(File.ReadAllText(args[0])).RootElement;
int bad = 0;
foreach (var c in cases.GetProperty("lines").EnumerateArray())
{
    var got = psg1102r1_B_b__Setting_of_the_Line(c.GetProperty("text").GetString()!);
    var want = c.GetProperty("lines").EnumerateArray()
        .Select(l => new psg1102r1_B_b__Line(l.GetProperty("text").GetString()!, l.GetProperty("tabs").GetInt32(), l.GetProperty("justify").GetBoolean()))
        .ToList();
    if (!got.SequenceEqual(want))
    {
        bad++;
        Console.WriteLine($"lines {c.GetProperty("text").GetRawText()}");
    }
}
foreach (var c in cases.GetProperty("width").EnumerateArray())
{
    double got = psg1102r1_B_b__Width(c.GetProperty("available").GetDouble(), c.GetProperty("tabs").GetInt32(), c.GetProperty("tabWidth").GetDouble());
    if (Math.Abs(got - c.GetProperty("out").GetDouble()) > 1e-9)
    {
        bad++;
        Console.WriteLine($"width {c.GetRawText()}");
    }
}
foreach (var c in cases.GetProperty("spacing").EnumerateArray())
{
    double got = psg1102r1_B_b__Spacing(c.GetProperty("width").GetDouble(), c.GetProperty("natural").GetDouble(), c.GetProperty("gaps").GetInt32());
    if (Math.Abs(got - c.GetProperty("out").GetDouble()) > 1e-9)
    {
        bad++;
        Console.WriteLine($"spacing {c.GetRawText()}");
    }
}
foreach (var c in cases.GetProperty("sinister").EnumerateArray())
{
    var (x, y) = psg1102r1_B_b__Sinister_End(c.GetProperty("x0").GetDouble(), c.GetProperty("y0").GetDouble(), c.GetProperty("width").GetDouble(), c.GetProperty("mode").GetString()!, c.GetProperty("line").GetInt32());
    if (Math.Abs(x - c.GetProperty("x").GetDouble()) > 1e-9 || Math.Abs(y - c.GetProperty("y").GetDouble()) > 1e-9)
    {
        bad++;
        Console.WriteLine($"sinister {c.GetRawText()}");
    }
}
foreach (var c in cases.GetProperty("scaling").EnumerateArray())
{
    var (k, s) = psg1102r1_B_b__Proportional_Scaling(c.GetProperty("width").GetDouble(), c.GetProperty("letters").GetDouble(), c.GetProperty("spaces").GetDouble(), c.GetProperty("gaps").GetInt32());
    if (Math.Abs(k - c.GetProperty("k").GetDouble()) > 1e-9 || Math.Abs(s - c.GetProperty("s").GetDouble()) > 1e-9)
    {
        bad++;
        Console.WriteLine($"scaling {c.GetRawText()}");
    }
}
foreach (var c in cases.GetProperty("cursive").EnumerateArray())
{
    var (per, rem, spacing) = psg1102r1_B_b__Cursive_Justification(c.GetProperty("width").GetDouble(), c.GetProperty("natural").GetDouble(), c.GetProperty("joins").GetInt32(), c.GetProperty("gaps").GetInt32(), c.GetProperty("spaces").GetInt32(), c.GetProperty("unit").GetDouble());
    if (per != c.GetProperty("per").GetInt32() || rem != c.GetProperty("rem").GetInt32() || Math.Abs(spacing - c.GetProperty("spacing").GetDouble()) > 1e-9)
    {
        bad++;
        Console.WriteLine($"cursive {c.GetRawText()}");
    }
}
foreach (var p in cases.GetProperty("properties").EnumerateObject())
{
    bool ok = p.Name == "count"
        ? psg1102r1_Table_B_3__Properties.Count == p.Value.GetInt32()
        : psg1102r1_Table_B_3__Properties.TryGetValue(p.Name, out var v) && v == p.Value.GetString();
    if (!ok)
    {
        bad++;
        Console.WriteLine($"property {p.Name}");
    }
}
Console.WriteLine(bad > 0 ? $"csharp: {bad} failed" : "csharp: ok");
return bad > 0 ? 1 : 0;
