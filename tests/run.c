#include <math.h>
#include <stdio.h>
#include "json.h"
#include "../psg1102r1.h"

int main(int argc, char **argv) {
    char *src = argc > 1 ? json_slurp(argv[1]) : NULL;
    json *cases;
    json *set;
    size_t i;
    size_t k;
    int bad = 0;
    if (!src) {
        puts("c: no cases");
        return 1;
    }
    json_at = src;
    cases = json_value();
    set = json_get(cases, "lines");
    for (i = 0; i < set->count; i++) {
        json *c = set->items[i];
        json *want = json_get(c, "lines");
        size_t n;
        psg1102r1_B_b__Line *got = psg1102r1_B_b__Setting_of_the_Line(json_get(c, "text")->string, &n);
        int ok = got && n == want->count;
        for (k = 0; ok && k < n; k++) {
            json *w = want->items[k];
            const char *t = json_get(w, "text")->string;
            ok = got[k].length == strlen(t) && memcmp(got[k].text, t, got[k].length) == 0
                && got[k].tabs == (size_t)json_get(w, "tabs")->number
                && got[k].justify == (int)json_get(w, "justify")->number;
        }
        if (!ok) {
            bad++;
            printf("lines %u\n", (unsigned)i);
        }
        free(got);
    }
    set = json_get(cases, "width");
    for (i = 0; i < set->count; i++) {
        json *c = set->items[i];
        double got = psg1102r1_B_b__Width(json_get(c, "available")->number, (size_t)json_get(c, "tabs")->number, json_get(c, "tabWidth")->number);
        if (fabs(got - json_get(c, "out")->number) > 1e-9) {
            bad++;
            printf("width %u\n", (unsigned)i);
        }
    }
    set = json_get(cases, "spacing");
    for (i = 0; i < set->count; i++) {
        json *c = set->items[i];
        double got = psg1102r1_B_b__Spacing(json_get(c, "width")->number, json_get(c, "natural")->number, (size_t)json_get(c, "gaps")->number);
        if (fabs(got - json_get(c, "out")->number) > 1e-9) {
            bad++;
            printf("spacing %u\n", (unsigned)i);
        }
    }
    set = json_get(cases, "sinister");
    for (i = 0; i < set->count; i++) {
        json *c = set->items[i];
        double x;
        double y;
        int ok = psg1102r1_B_b__Sinister_End(json_get(c, "x0")->number, json_get(c, "y0")->number, json_get(c, "width")->number, json_get(c, "mode")->string, (size_t)json_get(c, "line")->number, &x, &y);
        if (!ok || fabs(x - json_get(c, "x")->number) > 1e-9 || fabs(y - json_get(c, "y")->number) > 1e-9) {
            bad++;
            printf("sinister %u\n", (unsigned)i);
        }
    }
    set = json_get(cases, "scaling");
    for (i = 0; i < set->count; i++) {
        json *c = set->items[i];
        double kk;
        double s;
        psg1102r1_B_b__Proportional_Scaling(json_get(c, "width")->number, json_get(c, "letters")->number, json_get(c, "spaces")->number, (size_t)json_get(c, "gaps")->number, &kk, &s);
        if (fabs(kk - json_get(c, "k")->number) > 1e-9 || fabs(s - json_get(c, "s")->number) > 1e-9) {
            bad++;
            printf("scaling %u\n", (unsigned)i);
        }
    }
    set = json_get(cases, "cursive");
    for (i = 0; i < set->count; i++) {
        json *c = set->items[i];
        size_t per;
        size_t rem;
        double spacing;
        psg1102r1_B_b__Cursive_Justification(json_get(c, "width")->number, json_get(c, "natural")->number, (size_t)json_get(c, "joins")->number, (size_t)json_get(c, "gaps")->number, (size_t)json_get(c, "spaces")->number, json_get(c, "unit")->number, &per, &rem, &spacing);
        if (per != (size_t)json_get(c, "per")->number || rem != (size_t)json_get(c, "rem")->number || fabs(spacing - json_get(c, "spacing")->number) > 1e-9) {
            bad++;
            printf("cursive %u\n", (unsigned)i);
        }
    }
    set = json_get(cases, "properties");
    for (i = 0; i < set->count; i++) {
        const char *key = set->keys[i];
        size_t total = sizeof psg1102r1_Table_B_3__Properties / sizeof psg1102r1_Table_B_3__Properties[0];
        int ok = 0;
        if (strcmp(key, "count") == 0) {
            ok = total == (size_t)set->items[i]->number;
        } else {
            for (k = 0; k < total; k++) {
                if (strcmp(psg1102r1_Table_B_3__Properties[k][0], key) == 0) {
                    ok = strcmp(psg1102r1_Table_B_3__Properties[k][1], set->items[i]->string) == 0;
                    break;
                }
            }
        }
        if (!ok) {
            bad++;
            printf("property %s\n", key);
        }
    }
    if (bad) printf("c: %d failed\n", bad);
    else puts("c: ok");
    return bad ? 1 : 0;
}
