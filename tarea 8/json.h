#ifndef JSON_H
#define JSON_H

#include <stddef.h>

typedef enum { J_NULL, J_BOOL, J_NUMBER, J_STRING, J_ARRAY, J_OBJECT } JType;

typedef struct JValue JValue;
typedef struct JPair JPair;

struct JPair {
    char *key;
    JValue *value;
    JPair *next;
};

struct JValue {
    JType type;
    char *string;
    double number;
    int boolean;
    JValue **items;
    size_t count;
    JPair *pairs;
};

JValue *json_parse(const char *text);
void json_free(JValue *value);
JValue *json_object(void);
JValue *json_array(void);
JValue *json_string(const char *value);
JValue *json_number(double value);
JValue *json_bool(int value);
void json_object_set(JValue *object, const char *key, JValue *value);
void json_array_add(JValue *array, JValue *value);
JValue *json_object_get(const JValue *object, const char *key);
JValue *json_array_get(const JValue *array, size_t index);
const char *json_as_string(const JValue *value);
double json_as_number(const JValue *value, double fallback);
char *json_stringify(const JValue *value);

#endif
