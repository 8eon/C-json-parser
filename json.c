#include "json.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// TODO: Implement parser
// Starting with basic structure

JsonValue* json_parse(const char *json_string) {
    if (json_string == NULL) {
        return NULL;
    }
    
    // TODO: Implement parsing logic
    fprintf(stderr, "Parser not yet implemented\n");
    return NULL;
}

void json_free(JsonValue *value) {
    if (value == NULL) {
        return;
    }
    
    // TODO: Implement recursive freeing
    free(value);
}

void json_print(const JsonValue *value) {
    if (value == NULL) {
        printf("null");
        return;
    }
    
    // TODO: Implement printing
    printf("(not implemented)");
}

