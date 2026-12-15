#include <cmath>
#include <cstdio>
#include <string>
#include <vector>
#include "json.h"
#include "../psg1102r1utf16.hpp"

using namespace psg1102r1;

static std::u16string utf16(const char *s) {
    std::u16string o;
    const unsigned char *p = reinterpret_cast<const unsigned char *>(s);
    while (*p) {
        char32_t u;
        if (*p < 0x80) {
            u = *p++;
        } else if (*p < 0xE0) {
            u = (*p++ & 0x1Fu) << 6;
            u |= *p++ & 0x3Fu;
        } else if (*p < 0xF0) {
            u = (*p++ & 0x0Fu) << 12;
            u |= (*p++ & 0x3Fu) << 6;
            u |= *p++ & 0x3Fu;
        } else {
            u = (*p++ & 0x07u) << 18;
            u |= (*p++ & 0x3Fu) << 12;
            u |= (*p++ & 0x3Fu) << 6;
            u |= *p++ & 0x3Fu;
        }
        if (u >= 0x10000) {
            u -= 0x10000;
            o += static_cast<char16_t>(0xD800 + (u >> 10));
            o += static_cast<char16_t>(0xDC00 + (u & 0x3FF));
        } else {
            o += static_cast<char16_t>(u);
        }
    }
    return o;
}

int main(int argc, char **argv) {
    char *src = argc > 1 ? json_slurp(argv[1]) : nullptr;
    if (!src) {
        std::puts("cpp utf16: no cases");
        return 1;
    }
    json_at = src;
    json *cases = json_value();
    int bad = 0;
    json *set = json_get(cases, "lines");
    for (std::size_t i = 0; i < set->count; i++) {
        json *c = set->items[i];
        json *want = json_get(c, "lines");
        std::vector<psg1102r1_B_b__Line> expected;
        for (std::size_t k = 0; k < want->count; k++) {
            json *w = want->items[k];
            expected.push_back({utf16(json_get(w, "text")->string), static_cast<std::size_t>(json_get(w, "tabs")->number), json_get(w, "justify")->number != 0});
        }
        if (psg1102r1_B_b__Setting_of_the_Line(utf16(json_get(c, "text")->string)) != expected) {
            bad++;
            std::printf("lines %u\n", static_cast<unsigned>(i));
        }
    }
    set = json_get(cases, "width");
    for (std::size_t i = 0; i < set->count; i++) {
        json *c = set->items[i];
        double got = psg1102r1_B_b__Width(json_get(c, "available")->number, static_cast<std::size_t>(json_get(c, "tabs")->number), json_get(c, "tabWidth")->number);
        if (std::fabs(got - json_get(c, "out")->number) > 1e-9) {
            bad++;
            std::printf("width %u\n", static_cast<unsigned>(i));
        }
    }
    set = json_get(cases, "spacing");
    for (std::size_t i = 0; i < set->count; i++) {
        json *c = set->items[i];
        double got = psg1102r1_B_b__Spacing(json_get(c, "width")->number, json_get(c, "natural")->number, static_cast<std::size_t>(json_get(c, "gaps")->number));
        if (std::fabs(got - json_get(c, "out")->number) > 1e-9) {
            bad++;
            std::printf("spacing %u\n", static_cast<unsigned>(i));
        }
    }
    set = json_get(cases, "sinister");
    for (std::size_t i = 0; i < set->count; i++) {
        json *c = set->items[i];
        auto [x, y] = psg1102r1_B_b__Sinister_End(json_get(c, "x0")->number, json_get(c, "y0")->number, json_get(c, "width")->number, json_get(c, "mode")->string, static_cast<std::size_t>(json_get(c, "line")->number));
        if (std::fabs(x - json_get(c, "x")->number) > 1e-9 || std::fabs(y - json_get(c, "y")->number) > 1e-9) {
            bad++;
            std::printf("sinister %u\n", static_cast<unsigned>(i));
        }
    }
    set = json_get(cases, "scaling");
    for (std::size_t i = 0; i < set->count; i++) {
        json *c = set->items[i];
        auto [k, s] = psg1102r1_B_b__Proportional_Scaling(json_get(c, "width")->number, json_get(c, "letters")->number, json_get(c, "spaces")->number, static_cast<std::size_t>(json_get(c, "gaps")->number));
        if (std::fabs(k - json_get(c, "k")->number) > 1e-9 || std::fabs(s - json_get(c, "s")->number) > 1e-9) {
            bad++;
            std::printf("scaling %u\n", static_cast<unsigned>(i));
        }
    }
    set = json_get(cases, "cursive");
    for (std::size_t i = 0; i < set->count; i++) {
        json *c = set->items[i];
        auto [per, rem, spacing] = psg1102r1_B_b__Cursive_Justification(json_get(c, "width")->number, json_get(c, "natural")->number, static_cast<std::size_t>(json_get(c, "joins")->number), static_cast<std::size_t>(json_get(c, "gaps")->number), static_cast<std::size_t>(json_get(c, "spaces")->number), json_get(c, "unit")->number);
        if (per != static_cast<std::size_t>(json_get(c, "per")->number) || rem != static_cast<std::size_t>(json_get(c, "rem")->number) || std::fabs(spacing - json_get(c, "spacing")->number) > 1e-9) {
            bad++;
            std::printf("cursive %u\n", static_cast<unsigned>(i));
        }
    }
    set = json_get(cases, "properties");
    for (std::size_t i = 0; i < set->count; i++) {
        std::string_view key = set->keys[i];
        bool ok = false;
        if (key == "count") {
            ok = psg1102r1_Table_B_3__Properties.size() == static_cast<std::size_t>(set->items[i]->number);
        } else {
            for (const auto &p : psg1102r1_Table_B_3__Properties) {
                if (p.first == key) {
                    ok = p.second == set->items[i]->string;
                    break;
                }
            }
        }
        if (!ok) {
            bad++;
            std::printf("property %s\n", set->keys[i]);
        }
    }
    if (bad) std::printf("cpp utf16: %d failed\n", bad);
    else std::puts("cpp utf16: ok");
    return bad ? 1 : 0;
}
