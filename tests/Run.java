import static psg1102r1.psg1102r1.*;

import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.ArrayList;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Map;

public class Run {
    private final String s;
    private int i;

    private Run(String s) {
        this.s = s;
    }

    private Object parse() {
        ws();
        switch (s.charAt(i)) {
            case '{':
                return obj();
            case '[':
                return arr();
            case '"':
                return str();
            case 't':
                i += 4;
                return true;
            case 'f':
                i += 5;
                return false;
            case 'n':
                i += 4;
                return null;
            default:
                return num();
        }
    }

    private void ws() {
        while (i < s.length() && Character.isWhitespace(s.charAt(i))) i++;
    }

    private Map<String, Object> obj() {
        Map<String, Object> m = new LinkedHashMap<>();
        i++;
        ws();
        if (s.charAt(i) == '}') {
            i++;
            return m;
        }
        while (true) {
            ws();
            String k = str();
            ws();
            i++;
            m.put(k, parse());
            ws();
            if (s.charAt(i++) == '}') return m;
        }
    }

    private List<Object> arr() {
        List<Object> a = new ArrayList<>();
        i++;
        ws();
        if (s.charAt(i) == ']') {
            i++;
            return a;
        }
        while (true) {
            a.add(parse());
            ws();
            if (s.charAt(i++) == ']') return a;
        }
    }

    private String str() {
        StringBuilder b = new StringBuilder();
        i++;
        while (s.charAt(i) != '"') {
            if (s.charAt(i) == '\\') {
                i++;
                switch (s.charAt(i)) {
                    case 'n' -> b.append('\n');
                    case 't' -> b.append('\t');
                    case 'r' -> b.append('\r');
                    case 'u' -> {
                        b.append((char) Integer.parseInt(s.substring(i + 1, i + 5), 16));
                        i += 4;
                    }
                    default -> b.append(s.charAt(i));
                }
            } else {
                b.append(s.charAt(i));
            }
            i++;
        }
        i++;
        return b.toString();
    }

    private Double num() {
        int start = i;
        while (i < s.length() && (Character.isDigit(s.charAt(i)) || "+-.eE".indexOf(s.charAt(i)) >= 0)) i++;
        return Double.parseDouble(s.substring(start, i));
    }

    private static int n(Object o) {
        return ((Double) o).intValue();
    }

    @SuppressWarnings("unchecked")
    public static void main(String[] args) throws Exception {
        Map<String, Object> cases = (Map<String, Object>) new Run(Files.readString(Path.of(args[0]), StandardCharsets.UTF_8)).parse();
        int bad = 0;
        for (Object o : (List<Object>) cases.get("lines")) {
            Map<String, Object> c = (Map<String, Object>) o;
            List<psg1102r1_B_b__Line> want = new ArrayList<>();
            for (Object l : (List<Object>) c.get("lines")) {
                Map<String, Object> m = (Map<String, Object>) l;
                want.add(new psg1102r1_B_b__Line((String) m.get("text"), n(m.get("tabs")), (Boolean) m.get("justify")));
            }
            if (!psg1102r1_B_b__Setting_of_the_Line((String) c.get("text")).equals(want)) {
                bad++;
                System.out.println("lines " + c.get("text"));
            }
        }
        for (Object o : (List<Object>) cases.get("width")) {
            Map<String, Object> c = (Map<String, Object>) o;
            double got = psg1102r1_B_b__Width((Double) c.get("available"), n(c.get("tabs")), (Double) c.get("tabWidth"));
            if (Math.abs(got - (Double) c.get("out")) > 1e-9) {
                bad++;
                System.out.println("width " + c);
            }
        }
        for (Object o : (List<Object>) cases.get("spacing")) {
            Map<String, Object> c = (Map<String, Object>) o;
            double got = psg1102r1_B_b__Spacing((Double) c.get("width"), (Double) c.get("natural"), n(c.get("gaps")));
            if (Math.abs(got - (Double) c.get("out")) > 1e-9) {
                bad++;
                System.out.println("spacing " + c);
            }
        }
        for (Object o : (List<Object>) cases.get("sinister")) {
            Map<String, Object> c = (Map<String, Object>) o;
            double[] got = psg1102r1_B_b__Sinister_End((Double) c.get("x0"), (Double) c.get("y0"), (Double) c.get("width"), (String) c.get("mode"), n(c.get("line")));
            if (Math.abs(got[0] - (Double) c.get("x")) > 1e-9 || Math.abs(got[1] - (Double) c.get("y")) > 1e-9) {
                bad++;
                System.out.println("sinister " + c);
            }
        }
        for (Object o : (List<Object>) cases.get("scaling")) {
            Map<String, Object> c = (Map<String, Object>) o;
            double[] got = psg1102r1_B_b__Proportional_Scaling((Double) c.get("width"), (Double) c.get("letters"), (Double) c.get("spaces"), n(c.get("gaps")));
            if (Math.abs(got[0] - (Double) c.get("k")) > 1e-9 || Math.abs(got[1] - (Double) c.get("s")) > 1e-9) {
                bad++;
                System.out.println("scaling " + c);
            }
        }
        for (Object o : (List<Object>) cases.get("cursive")) {
            Map<String, Object> c = (Map<String, Object>) o;
            double[] got = psg1102r1_B_b__Cursive_Justification((Double) c.get("width"), (Double) c.get("natural"), n(c.get("joins")), n(c.get("gaps")), n(c.get("spaces")), (Double) c.get("unit"));
            if (got[0] != n(c.get("per")) || got[1] != n(c.get("rem")) || Math.abs(got[2] - (Double) c.get("spacing")) > 1e-9) {
                bad++;
                System.out.println("cursive " + c);
            }
        }
        for (Map.Entry<String, Object> e : ((Map<String, Object>) cases.get("properties")).entrySet()) {
            boolean ok = e.getKey().equals("count")
                ? psg1102r1_Table_B_3__Properties.size() == n(e.getValue())
                : e.getValue().equals(psg1102r1_Table_B_3__Properties.get(e.getKey()));
            if (!ok) {
                bad++;
                System.out.println("property " + e.getKey());
            }
        }
        System.out.println(bad > 0 ? "java: " + bad + " failed" : "java: ok");
        System.exit(bad > 0 ? 1 : 0);
    }
}
