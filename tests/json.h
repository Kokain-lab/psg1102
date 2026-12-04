#ifndef RUN_JSON_H
#define RUN_JSON_H

#include <stdlib.h>
#include <string.h>

typedef struct json json;

struct json {
    char type;
    double number;
    char *string;
    size_t count;
    char **keys;
    json **items;
};

static const char *json_at;

static void json_ws(void) {
    while (*json_at == ' ' || *json_at == '\n' || *json_at == '\r' || *json_at == '\t') json_at++;
}

static unsigned long json_hex(const char *p) {
    char b[5];
    memcpy(b, p, 4);
    b[4] = 0;
    return strtoul(b, NULL, 16);
}

static char *json_utf8(char *w, unsigned long u) {
    if (u < 0x80) {
        *w++ = (char)u;
    } else if (u < 0x800) {
        *w++ = (char)(0xC0 | (u >> 6));
        *w++ = (char)(0x80 | (u & 0x3F));
    } else if (u < 0x10000) {
        *w++ = (char)(0xE0 | (u >> 12));
        *w++ = (char)(0x80 | ((u >> 6) & 0x3F));
        *w++ = (char)(0x80 | (u & 0x3F));
    } else {
        *w++ = (char)(0xF0 | (u >> 18));
        *w++ = (char)(0x80 | ((u >> 12) & 0x3F));
        *w++ = (char)(0x80 | ((u >> 6) & 0x3F));
        *w++ = (char)(0x80 | (u & 0x3F));
    }
    return w;
}

static char *json_string(void) {
    char *o = (char *)malloc(strlen(json_at) + 1);
    char *w = o;
    json_at++;
    while (*json_at != '"') {
        if (*json_at != '\\') {
            *w++ = *json_at++;
            continue;
        }
        json_at++;
        switch (*json_at) {
        case 'n': *w++ = '\n'; break;
        case 't': *w++ = '\t'; break;
        case 'r': *w++ = '\r'; break;
        case 'u': {
            unsigned long u = json_hex(json_at + 1);
            json_at += 4;
            if (u >= 0xD800 && u < 0xDC00 && json_at[1] == '\\' && json_at[2] == 'u') {
                u = 0x10000 + ((u - 0xD800) << 10) + (json_hex(json_at + 3) - 0xDC00);
                json_at += 6;
            }
            w = json_utf8(w, u);
            break;
        }
        default: *w++ = *json_at;
        }
        json_at++;
    }
    json_at++;
    *w = 0;
    return o;
}

static json *json_value(void) {
    json *v = (json *)calloc(1, sizeof *v);
    json_ws();
    if (*json_at == '{' || *json_at == '[') {
        char close = *json_at == '{' ? '}' : ']';
        v->type = *json_at++;
        json_ws();
        if (*json_at == close) {
            json_at++;
            return v;
        }
        for (;;) {
            v->keys = (char **)realloc(v->keys, (v->count + 1) * sizeof *v->keys);
            v->items = (json **)realloc(v->items, (v->count + 1) * sizeof *v->items);
            v->keys[v->count] = NULL;
            if (close == '}') {
                json_ws();
                v->keys[v->count] = json_string();
                json_ws();
                json_at++;
            }
            v->items[v->count++] = json_value();
            json_ws();
            if (*json_at++ == close) return v;
        }
    }
    if (*json_at == '"') {
        v->type = 's';
        v->string = json_string();
    } else if (*json_at == 't') {
        v->type = 'b';
        v->number = 1;
        json_at += 4;
    } else if (*json_at == 'f') {
        v->type = 'b';
        json_at += 5;
    } else if (*json_at == 'n') {
        v->type = 'z';
        json_at += 4;
    } else {
        char *end;
        v->type = 'n';
        v->number = strtod(json_at, &end);
        json_at = end;
    }
    return v;
}

static json *json_get(const json *o, const char *k) {
    size_t i;
    for (i = 0; i < o->count; i++) {
        if (strcmp(o->keys[i], k) == 0) return o->items[i];
    }
    return NULL;
}

static char *json_slurp(const char *path) {
    FILE *f = fopen(path, "rb");
    long n;
    char *s;
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    n = ftell(f);
    fseek(f, 0, SEEK_SET);
    s = (char *)malloc((size_t)n + 1);
    n = (long)fread(s, 1, (size_t)n, f);
    s[n] = 0;
    fclose(f);
    return s;
}

#endif
