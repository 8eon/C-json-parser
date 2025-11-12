#ifndef JSON_H
#define JSON_H

#include <stddef.h>
#include <stdbool.h>

// JSON value types
typedef enum {
    JSON_NULL,
    JSON_BOOL,
    JSON_NUMBER,
    JSON_STRING,
    JSON_ARRAY,
    JSON_OBJECT
} JsonType;

// Forward declarations
typedef struct JsonValue JsonValue;
typedef struct JsonObject JsonObject;
typedef struct JsonArray JsonArray;

// JSON array structure
struct JsonArray {
    JsonValue **values;
    size_t count;
    size_t capacity;
};

// JSON object key-value pair
typedef struct {
    char *key;
    JsonValue *value;
} JsonPair;

// JSON object structure
struct JsonObject {
    JsonPair *pairs;
    size_t count;
    size_t capacity;
};

// JSON value structure
struct JsonValue {
    JsonType type;
    union {
        bool boolean;
        double number;
        char *string;
        JsonArray *array;
        JsonObject *object;
    } value;
};

// Parse JSON string into value
// Returns NULL on error
JsonValue* json_parse(const char *json_string);

// Free JSON value and all nested values
void json_free(JsonValue *value);

// Print JSON value (for debugging/output)
void json_print(const JsonValue *value);

#endif /* JSON_H */

