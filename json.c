#include "json.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Parser context
typedef struct {
    const char *json;
    size_t pos;
    size_t length;
} Parser;

// Helper: skip whitespace
static void skip_whitespace(Parser *p) {
    while (p->pos < p->length && isspace(p->json[p->pos])) {
        p->pos++;
    }
}

// Helper: current character
static char peek(Parser *p) {
    if (p->pos >= p->length) {
        return '\0';
    }
    return p->json[p->pos];
}

// Helper: consume character
static char next(Parser *p) {
    if (p->pos >= p->length) {
        return '\0';
    }
    return p->json[p->pos++];
}

// Forward declaration
static JsonValue* parse_value(Parser *p);

// Parse null
static JsonValue* parse_null(Parser *p) {
    if (p->pos + 4 > p->length || strncmp(&p->json[p->pos], "null", 4) != 0) {
        return NULL;
    }
    p->pos += 4;
    
    JsonValue *value = malloc(sizeof(JsonValue));
    value->type = JSON_NULL;
    return value;
}

// Parse boolean
static JsonValue* parse_bool(Parser *p) {
    if (p->pos + 4 <= p->length && strncmp(&p->json[p->pos], "true", 4) == 0) {
        p->pos += 4;
        JsonValue *value = malloc(sizeof(JsonValue));
        value->type = JSON_BOOL;
        value->value.boolean = true;
        return value;
    }
    
    if (p->pos + 5 <= p->length && strncmp(&p->json[p->pos], "false", 5) == 0) {
        p->pos += 5;
        JsonValue *value = malloc(sizeof(JsonValue));
        value->type = JSON_BOOL;
        value->value.boolean = false;
        return value;
    }
    
    return NULL;
}

// Parse string
static JsonValue* parse_string(Parser *p) {
    if (peek(p) != '"') {
        return NULL;
    }
    next(p);  // Skip opening quote
    
    // Count length first (for allocation)
    size_t start = p->pos;
    size_t len = 0;
    
    while (peek(p) != '"' && peek(p) != '\0') {
        if (peek(p) == '\\') {
            next(p);  // Skip backslash
            if (peek(p) == '\0') {
                return NULL;  // Invalid escape at end
            }
            next(p);  // Skip escaped char
        } else {
            next(p);
        }
        len++;
    }
    
    if (peek(p) != '"') {
        return NULL;  // Unterminated string
    }
    
    // Allocate and copy
    char *str = malloc(len + 1);
    p->pos = start;  // Reset to start of string content
    size_t i = 0;
    
    while (peek(p) != '"') {
        if (peek(p) == '\\') {
            next(p);  // Skip backslash
            char escaped = next(p);
            // Handle escape sequences
            switch (escaped) {
                case '"':  str[i++] = '"'; break;
                case '\\': str[i++] = '\\'; break;
                case '/':  str[i++] = '/'; break;
                case 'b':  str[i++] = '\b'; break;
                case 'f':  str[i++] = '\f'; break;
                case 'n':  str[i++] = '\n'; break;
                case 'r':  str[i++] = '\r'; break;
                case 't':  str[i++] = '\t'; break;
                case 'u':  // Unicode escape - simplified (just copy for now)
                    str[i++] = '?';
                    // Skip 4 hex digits
                    for (int j = 0; j < 4 && peek(p) != '\0'; j++) {
                        next(p);
                    }
                    break;
                default:
                    str[i++] = escaped;
                    break;
            }
        } else {
            str[i++] = next(p);
        }
    }
    str[i] = '\0';
    
    next(p);  // Skip closing quote
    
    JsonValue *value = malloc(sizeof(JsonValue));
    value->type = JSON_STRING;
    value->value.string = str;
    return value;
}

// Parse object
static JsonValue* parse_object(Parser *p) {
    if (peek(p) != '{') return NULL;
    next(p);
    
    JsonObject *obj = malloc(sizeof(JsonObject));
    obj->capacity = 8;
    obj->count = 0;
    obj->pairs = malloc(sizeof(JsonPair) * obj->capacity);
    
    skip_whitespace(p);
    if (peek(p) == '}') {
        next(p);
        JsonValue *value = malloc(sizeof(JsonValue));
        value->type = JSON_OBJECT;
        value->value.object = obj;
        return value;
    }
    
    while (true) {
        skip_whitespace(p);
        
        // Parse key (must be string)
        if (peek(p) != '"') goto error;
        JsonValue *key_val = parse_string(p);
        if (!key_val) goto error;
        
        skip_whitespace(p);
        if (peek(p) != ':') {
            json_free(key_val);
            goto error;
        }
        next(p);
        
        // Parse value
        JsonValue *val = parse_value(p);
        if (!val) {
            json_free(key_val);
            goto error;
        }
        
        // Grow if needed
        if (obj->count >= obj->capacity) {
            obj->capacity *= 2;
            obj->pairs = realloc(obj->pairs, sizeof(JsonPair) * obj->capacity);
        }
        
        obj->pairs[obj->count].key = key_val->value.string;
        obj->pairs[obj->count].value = val;
        obj->count++;
        free(key_val);  // Free the key JsonValue wrapper (not the string)
        
        skip_whitespace(p);
        if (peek(p) == '}') {
            next(p);
            break;
        } else if (peek(p) == ',') {
            next(p);
        } else goto error;
    }
    
    JsonValue *value = malloc(sizeof(JsonValue));
    value->type = JSON_OBJECT;
    value->value.object = obj;
    return value;
    
error:
    for (size_t i = 0; i < obj->count; i++) {
        free(obj->pairs[i].key);
        json_free(obj->pairs[i].value);
    }
    free(obj->pairs);
    free(obj);
    return NULL;
}

// Parse array
static JsonValue* parse_array(Parser *p) {
    if (peek(p) != '[') {
        return NULL;
    }
    next(p);  // Skip [
    
    JsonArray *array = malloc(sizeof(JsonArray));
    array->capacity = 8;
    array->count = 0;
    array->values = malloc(sizeof(JsonValue*) * array->capacity);
    
    skip_whitespace(p);
    
    // Empty array
    if (peek(p) == ']') {
        next(p);
        JsonValue *value = malloc(sizeof(JsonValue));
        value->type = JSON_ARRAY;
        value->value.array = array;
        return value;
    }
    
    // Parse elements
    while (true) {
        skip_whitespace(p);
        
        JsonValue *element = parse_value(p);
        if (element == NULL) {
            // Cleanup on error
            for (size_t i = 0; i < array->count; i++) {
                json_free(array->values[i]);
            }
            free(array->values);
            free(array);
            return NULL;
        }
        
        // Grow array if needed
        if (array->count >= array->capacity) {
            array->capacity *= 2;
            array->values = realloc(array->values, sizeof(JsonValue*) * array->capacity);
        }
        
        array->values[array->count++] = element;
        
        skip_whitespace(p);
        
        if (peek(p) == ']') {
            next(p);
            break;
        } else if (peek(p) == ',') {
            next(p);
        } else {
            // Error: expected , or ]
            for (size_t i = 0; i < array->count; i++) {
                json_free(array->values[i]);
            }
            free(array->values);
            free(array);
            return NULL;
        }
    }
    
    JsonValue *value = malloc(sizeof(JsonValue));
    value->type = JSON_ARRAY;
    value->value.array = array;
    return value;
}

// Parse number
static JsonValue* parse_number(Parser *p) {
    size_t start = p->pos;
    
    // Handle negative
    if (peek(p) == '-') {
        next(p);
    }
    
    // Must have at least one digit
    if (!isdigit(peek(p))) {
        p->pos = start;
        return NULL;
    }
    
    // Parse integer part
    while (isdigit(peek(p))) {
        next(p);
    }
    
    // Parse decimal part
    if (peek(p) == '.') {
        next(p);
        if (!isdigit(peek(p))) {
            p->pos = start;
            return NULL;
        }
        while (isdigit(peek(p))) {
            next(p);
        }
    }
    
    // Parse exponent
    if (peek(p) == 'e' || peek(p) == 'E') {
        next(p);
        if (peek(p) == '+' || peek(p) == '-') {
            next(p);
        }
        if (!isdigit(peek(p))) {
            p->pos = start;
            return NULL;
        }
        while (isdigit(peek(p))) {
            next(p);
        }
    }
    
    // Convert to number
    char *endptr;
    double num = strtod(&p->json[start], &endptr);
    
    JsonValue *value = malloc(sizeof(JsonValue));
    value->type = JSON_NUMBER;
    value->value.number = num;
    return value;
}

// Parse value (dispatcher)
static JsonValue* parse_value(Parser *p) {
    skip_whitespace(p);
    
    char c = peek(p);
    
    if (c == 'n') {
        return parse_null(p);
    } else if (c == 't' || c == 'f') {
        return parse_bool(p);
    } else if (c == '"') {
        return parse_string(p);
    } else if (c == '[') {
        return parse_array(p);
    } else if (c == '{') {
        return parse_object(p);
    } else if (c == '-' || isdigit(c)) {
        return parse_number(p);
    }
    
    return NULL;
}

// Main parse function
JsonValue* json_parse(const char *json_string) {
    if (json_string == NULL) {
        return NULL;
    }
    
    Parser parser = {
        .json = json_string,
        .pos = 0,
        .length = strlen(json_string)
    };
    
    return parse_value(&parser);
}

// Free JSON value
void json_free(JsonValue *value) {
    if (value == NULL) {
        return;
    }
    
    // Free nested data
    if (value->type == JSON_STRING && value->value.string != NULL) {
        free(value->value.string);
    } else if (value->type == JSON_ARRAY && value->value.array != NULL) {
        JsonArray *array = value->value.array;
        for (size_t i = 0; i < array->count; i++) {
            json_free(array->values[i]);
        }
        free(array->values);
        free(array);
    } else if (value->type == JSON_OBJECT && value->value.object != NULL) {
        JsonObject *obj = value->value.object;
        for (size_t i = 0; i < obj->count; i++) {
            free(obj->pairs[i].key);
            json_free(obj->pairs[i].value);
        }
        free(obj->pairs);
        free(obj);
    }
    
    free(value);
}

// Print JSON value
void json_print(const JsonValue *value) {
    if (value == NULL) {
        printf("null");
        return;
    }
    
    switch (value->type) {
        case JSON_NULL:
            printf("null");
            break;
        case JSON_BOOL:
            printf("%s", value->value.boolean ? "true" : "false");
            break;
        case JSON_NUMBER:
            printf("%g", value->value.number);
            break;
        case JSON_STRING:
            printf("\"%s\"", value->value.string ? value->value.string : "");
            break;
        case JSON_ARRAY:
            printf("[");
            if (value->value.array) {
                for (size_t i = 0; i < value->value.array->count; i++) {
                    if (i > 0) printf(", ");
                    json_print(value->value.array->values[i]);
                }
            }
            printf("]");
            break;
        case JSON_OBJECT:
            printf("{");
            if (value->value.object) {
                for (size_t i = 0; i < value->value.object->count; i++) {
                    if (i > 0) printf(", ");
                    printf("\"%s\": ", value->value.object->pairs[i].key);
                    json_print(value->value.object->pairs[i].value);
                }
            }
            printf("}");
            break;
    }
}

