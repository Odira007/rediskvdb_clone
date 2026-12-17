#include <stdio.h>

#include <string.h>

#include <stddef.h>
#include <stdlib.h>

#include "kvdb/kvdb.h"

// int main(int argc, char **argv) {
int main(void) {
    // if (argc == 0) {
    //     fprintf(stderr,"no arguments");
    //     exit(1);
    // }
    kv_pair_array arr;

    if (init_kv_pair_array(&arr) != 0) return 1;

    char line[256];
    while (fgets(line,
        sizeof(line), stdin)) {
        line[strcspn(line, "\n")] = '\0';

        if (line[0] == '\0') continue;

        char *cmd, *key, *value;
        split_line(line, &cmd, &key, &value);

        // parse
        switch (parse_op(cmd)) {
            case SET: {
                if (key == NULL || value == NULL) {
                    // if (validate_key_and_value(command))
                    // insert(arr, name);
                    fprintf(stderr, "ERR wrong args");
                    break;
                }
                if (kv_pair_array_insert(&arr, key, value) == 0)
                    printf("OK\n");
                break;
            }
            case GET: {
                if (key == NULL) {
                    fprintf(stderr, "ERR wrong args");
                    break;
                }
                get_kv_pair(&arr, key);
                break;
            }
            case DEL: {
                if (key == NULL) {
                    fprintf(stderr, "ERR wrong args");
                    break;
                }
                delete_kv_pair(&arr, key);
                break;
            }
            case EXIT:
                free(arr.kvs);
                exit(0);
            default:
                fprintf(stderr, "ERR unknown command\n");
        }
    }
    // char *op_str = strchr(*argv, ' ');
    //
    // operation_enum operation = parse_op(op_str);
    //
    // user_array *arr = malloc(sizeof(user_array));
    //
    // init_user_array(arr);
    // user *users = malloc(sizeof(user));
    // arr->users = users;
    //
    // parse_command(operation, arr)
    free(arr.kvs);
    return 0;
}
