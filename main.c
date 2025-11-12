#include "json.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <json_string>\n", argv[0]);
        return 1;
    }
    
    const char *json_input = argv[1];
    
    printf("Parsing: %s\n", json_input);
    
    JsonValue *value = json_parse(json_input);
    
    if (value == NULL) {
        fprintf(stderr, "Failed to parse JSON\n");
        return 1;
    }
    
    printf("Result: ");
    json_print(value);
    printf("\n");
    
    json_free(value);
    
    return 0;
}

