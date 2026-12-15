import psg1102r1.*
import java.io.File
import kotlin.math.abs
import kotlin.system.exitProcess

class Json(private val s: String) {
    private var i = 0

    fun parse(): Any? {
        ws()
        return when (s[i]) {
            '{' -> obj()
            '[' -> arr()
            '"' -> str()
            't' -> { i += 4; true }
            'f' -> { i += 5; false }
            'n' -> { i += 4; null }
            else -> num()
        }
    }

    private fun ws() {
        while (i < s.length && s[i].isWhitespace()) i++
    }

    private fun obj(): Map<String, Any?> {
        val m = linkedMapOf<String, Any?>()
        i++
        ws()
        if (s[i] == '}') { i++; return m }
        while (true) {
            ws()
            val k = str()
            ws()
            i++
            m[k] = parse()
            ws()
            if (s[i++] == '}') return m
        }
    }

    private fun arr(): List<Any?> {
        val a = mutableListOf<Any?>()
        i++
        ws()
        if (s[i] == ']') { i++; return a }
        while (true) {
            a.add(parse())
            ws()
            if (s[i++] == ']') return a
        }
    }

    private fun str(): String {
        val b = StringBuilder()
        i++
        while (s[i] != '"') {
            if (s[i] == '\\') {
                i++
                when (s[i]) {
                    'n' -> b.append('\n')
                    't' -> b.append('\t')
                    'r' -> b.append('\r')
                    'u' -> { b.append(s.substring(i + 1, i + 5).toInt(16).toChar()); i += 4 }
                    else -> b.append(s[i])
                }
            } else b.append(s[i])
            i++
        }
        i++
        return b.toString()
    }

    private fun num(): Double {
        val start = i
        while (i < s.length && (s[i].isDigit() || s[i] in "+-.eE")) i++
        return s.substring(start, i).toDouble()
    }
}

@Suppress("UNCHECKED_CAST")
fun main(args: Array<String>) {
    val cases = Json(File(args[0]).readText()).parse() as Map<String, Any?>
    var bad = 0
    for (c in cases["lines"] as List<Map<String, Any?>>) {
        val got = psg1102r1_B_b__Setting_of_the_Line(c["text"] as String)
        val want = (c["lines"] as List<Map<String, Any?>>).map {
            psg1102r1_B_b__Line(it["text"] as String, (it["tabs"] as Double).toInt(), it["justify"] as Boolean)
        }
        if (got != want) { bad++; println("lines ${c["text"]}") }
    }
    for (c in cases["width"] as List<Map<String, Any?>>) {
        val got = psg1102r1_B_b__Width(c["available"] as Double, (c["tabs"] as Double).toInt(), c["tabWidth"] as Double)
        if (abs(got - c["out"] as Double) > 1e-9) { bad++; println("width $c") }
    }
    for (c in cases["spacing"] as List<Map<String, Any?>>) {
        val got = psg1102r1_B_b__Spacing(c["width"] as Double, c["natural"] as Double, (c["gaps"] as Double).toInt())
        if (abs(got - c["out"] as Double) > 1e-9) { bad++; println("spacing $c") }
    }
    for (c in cases["sinister"] as List<Map<String, Any?>>) {
        val (x, y) = psg1102r1_B_b__Sinister_End(c["x0"] as Double, c["y0"] as Double, c["width"] as Double, c["mode"] as String, (c["line"] as Double).toInt())
        if (abs(x - c["x"] as Double) > 1e-9 || abs(y - c["y"] as Double) > 1e-9) { bad++; println("sinister $c") }
    }
    for (c in cases["scaling"] as List<Map<String, Any?>>) {
        val (k, s) = psg1102r1_B_b__Proportional_Scaling(c["width"] as Double, c["letters"] as Double, c["spaces"] as Double, (c["gaps"] as Double).toInt())
        if (abs(k - c["k"] as Double) > 1e-9 || abs(s - c["s"] as Double) > 1e-9) { bad++; println("scaling $c") }
    }
    for (c in cases["cursive"] as List<Map<String, Any?>>) {
        val (per, rem, spacing) = psg1102r1_B_b__Cursive_Justification(c["width"] as Double, c["natural"] as Double, (c["joins"] as Double).toInt(), (c["gaps"] as Double).toInt(), (c["spaces"] as Double).toInt(), c["unit"] as Double)
        if (per != (c["per"] as Double).toInt() || rem != (c["rem"] as Double).toInt() || abs(spacing - c["spacing"] as Double) > 1e-9) { bad++; println("cursive $c") }
    }
    for ((k, v) in cases["properties"] as Map<String, Any?>) {
        val ok = if (k == "count") psg1102r1_Table_B_3__Properties.size == (v as Double).toInt() else psg1102r1_Table_B_3__Properties[k] == v
        if (!ok) { bad++; println("property $k") }
    }
    println(if (bad > 0) "kotlin: $bad failed" else "kotlin: ok")
    exitProcess(if (bad > 0) 1 else 0)
}
