#include "json.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static const char *P;

static void skip_ws(void) { while (*P && isspace((unsigned char)*P)) P++; }

static JValue *new_value(JType t) {
    JValue *v = (JValue *)calloc(1, sizeof(JValue));
    if (v) v->type = t;
    return v;
}

JValue *json_object(void) { return new_value(J_OBJECT); }
JValue *json_array(void) { return new_value(J_ARRAY); }
JValue *json_string(const char *s) {
    JValue *v = new_value(J_STRING);
    if (v) {
        v->string = (char *)malloc(strlen(s ? s : "") + 1);
        if (v->string) strcpy(v->string, s ? s : "");
    }
    return v;
}
JValue *json_number(double n) { JValue *v = new_value(J_NUMBER); if (v) v->number = n; return v; }
JValue *json_bool(int b) { JValue *v = new_value(J_BOOL); if (v) v->boolean = !!b; return v; }

void json_free(JValue *v) {
    size_t i;
    JPair *p, *next;
    if (!v) return;
    free(v->string);
    for (i = 0; i < v->count; i++) json_free(v->items[i]);
    free(v->items);
    for (p = v->pairs; p; p = next) {
        next = p->next;
        free(p->key);
        json_free(p->value);
        free(p);
    }
    free(v);
}

void json_object_set(JValue *o, const char *key, JValue *value) {
    JPair *p;
    if (!o || o->type != J_OBJECT || !key || !value) return;
    for (p = o->pairs; p; p = p->next) {
        if (strcmp(p->key, key) == 0) { json_free(p->value); p->value = value; return; }
    }
    p = (JPair *)calloc(1, sizeof(JPair));
    if (!p) { json_free(value); return; }
    p->key = (char *)malloc(strlen(key) + 1);
    if (!p->key) { free(p); json_free(value); return; }
    strcpy(p->key, key);
    p->value = value;
    p->next = o->pairs;
    o->pairs = p;
}

void json_array_add(JValue *a, JValue *v) {
    JValue **tmp;
    if (!a || a->type != J_ARRAY || !v) return;
    tmp = (JValue **)realloc(a->items, (a->count + 1) * sizeof(JValue *));
    if (!tmp) { json_free(v); return; }
    a->items = tmp;
    a->items[a->count++] = v;
}

JValue *json_object_get(const JValue *o, const char *key) {
    JPair *p;
    if (!o || o->type != J_OBJECT) return NULL;
    for (p = o->pairs; p; p = p->next) if (strcmp(p->key, key) == 0) return p->value;
    return NULL;
}
JValue *json_array_get(const JValue *a, size_t i) {
    return (a && a->type == J_ARRAY && i < a->count) ? a->items[i] : NULL;
}
const char *json_as_string(const JValue *v) { return (v && v->type == J_STRING) ? v->string : ""; }
double json_as_number(const JValue *v, double fallback) { return (v && v->type == J_NUMBER) ? v->number : fallback; }

static char *parse_string(void) {
    size_t cap = 32, len = 0;
    char *out = (char *)malloc(cap);
    if (!out || *P != '"') { free(out); return NULL; }
    P++;
    while (*P && *P != '"') {
        char c = *P++;
        if (c == '\\') {
            c = *P++;
            if (c == 'n') c = '\n';
            else if (c == 'r') c = '\r';
            else if (c == 't') c = '\t';
            else if (c == 'b') c = '\b';
            else if (c == 'f') c = '\f';
            else if (c == '"' || c == '\\' || c == '/') { /* literal */ }
            else if (c == 'u') {
                int k, code = 0;
                for (k = 0; k < 4 && isxdigit((unsigned char)*P); k++) {
                    char h = *P++;
                    code = code * 16 + (isdigit((unsigned char)h) ? h - '0' :
                           (tolower((unsigned char)h) - 'a' + 10));
                }
                c = (code < 128) ? (char)code : '?';
            }
        }
        if (len + 2 > cap) { char *t; cap *= 2; t = (char *)realloc(out, cap); if (!t) { free(out); return NULL; } out = t; }
        out[len++] = c;
    }
    if (*P == '"') P++;
    out[len] = '\0';
    return out;
}

static JValue *parse_value(void);

static JValue *parse_array(void) {
    JValue *a = json_array();
    if (!a) return NULL;
    P++; skip_ws();
    if (*P == ']') { P++; return a; }
    while (*P) {
        JValue *v = parse_value();
        if (!v) { json_free(a); return NULL; }
        json_array_add(a, v);
        skip_ws();
        if (*P == ']') { P++; return a; }
        if (*P != ',') { json_free(a); return NULL; }
        P++; skip_ws();
    }
    json_free(a); return NULL;
}

static JValue *parse_object(void) {
    JValue *o = json_object();
    if (!o) return NULL;
    P++; skip_ws();
    if (*P == '}') { P++; return o; }
    while (*P) {
        char *key;
        JValue *v;
        if (*P != '"') { json_free(o); return NULL; }
        key = parse_string(); skip_ws();
        if (*P != ':') { free(key); json_free(o); return NULL; }
        P++; skip_ws(); v = parse_value();
        if (!v) { free(key); json_free(o); return NULL; }
        json_object_set(o, key, v); free(key); skip_ws();
        if (*P == '}') { P++; return o; }
        if (*P != ',') { json_free(o); return NULL; }
        P++; skip_ws();
    }
    json_free(o); return NULL;
}

static JValue *parse_value(void) {
    JValue *v;
    skip_ws();
    if (*P == '{') return parse_object();
    if (*P == '[') return parse_array();
    if (*P == '"') { char *s = parse_string(); v = json_string(s ? s : ""); free(s); return v; }
    if (strncmp(P, "true", 4) == 0) { P += 4; return json_bool(1); }
    if (strncmp(P, "false", 5) == 0) { P += 5; return json_bool(0); }
    if (strncmp(P, "null", 4) == 0) { P += 4; return new_value(J_NULL); }
    if (*P == '-' || isdigit((unsigned char)*P)) {
        char *end; double n = strtod(P, &end);
        if (end == P) return NULL;
        P = end; return json_number(n);
    }
    return NULL;
}

JValue *json_parse(const char *text) {
    JValue *v;
    if (!text) return NULL;
    P = text; v = parse_value(); skip_ws();
    if (*P != '\0') { json_free(v); return NULL; }
    return v;
}

static void write_escaped(char **buf, size_t *len, size_t *cap, const char *s) {
    const unsigned char *p = (const unsigned char *)(s ? s : "");
    while (*p) {
        char temp[7]; const char *add = temp; size_t n = 1;
        if (*p == '"' || *p == '\\') { temp[0] = '\\'; temp[1] = (char)*p; n = 2; }
        else if (*p == '\n') { temp[0] = '\\'; temp[1] = 'n'; n = 2; }
        else if (*p == '\r') { temp[0] = '\\'; temp[1] = 'r'; n = 2; }
        else if (*p == '\t') { temp[0] = '\\'; temp[1] = 't'; n = 2; }
        else if (*p < 32) { snprintf(temp, sizeof(temp), "\\u%04x", *p); n = 6; }
        else temp[0] = (char)*p;
        if (*len + n + 1 > *cap) { char *t; *cap = (*cap ? *cap * 2 : 128); while (*len + n + 1 > *cap) *cap *= 2; t = (char *)realloc(*buf, *cap); if (!t) return; *buf = t; }
        memcpy(*buf + *len, add, n); *len += n; (*buf)[*len] = '\0'; p++;
    }
}
static void append(char **b, size_t *l, size_t *c, const char *s) {
    size_t n = strlen(s); char *t;
    if (*l + n + 1 > *c) { size_t nc = *c ? *c * 2 : 128; while (*l+n+1>nc) nc*=2; t=(char*)realloc(*b,nc); if(!t)return; *b=t; *c=nc; }
    memcpy(*b+*l,s,n); *l+=n; (*b)[*l]='\0';
}
static void stringify_into(const JValue *v, char **b, size_t *l, size_t *c) {
    char num[64]; size_t i; JPair *p;
    if (!v) { append(b,l,c,"null"); return; }
    switch (v->type) {
        case J_NULL: append(b,l,c,"null"); break;
        case J_BOOL: append(b,l,c,v->boolean?"true":"false"); break;
        case J_NUMBER: snprintf(num,sizeof(num),"%.0f",v->number); append(b,l,c,num); break;
        case J_STRING: append(b,l,c,"\""); write_escaped(b,l,c,v->string); append(b,l,c,"\""); break;
        case J_ARRAY:
            append(b,l,c,"[");
            for(i=0;i<v->count;i++){ if(i)append(b,l,c,","); stringify_into(v->items[i],b,l,c); }
            append(b,l,c,"]"); break;
        case J_OBJECT:
            append(b,l,c,"{"); i=0;
            for(p=v->pairs;p;p=p->next){ if(i++)append(b,l,c,","); append(b,l,c,"\""); write_escaped(b,l,c,p->key); append(b,l,c,"\":"); stringify_into(p->value,b,l,c); }
            append(b,l,c,"}"); break;
    }
}
char *json_stringify(const JValue *v) {
    char *b=NULL; size_t l=0,c=0; stringify_into(v,&b,&l,&c);
    if (!b) { b=(char*)malloc(5); if(b)strcpy(b,"null"); }
    return b;
}
