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
