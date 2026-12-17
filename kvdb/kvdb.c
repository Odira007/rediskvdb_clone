//
// Created by user on 12/14/2026.
//
#include "kvdb.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void init_kv_pair(kv_pair *kv, const char *key, const char *value, int id) {
    // if (strlen(name) > 255) {
    //     fprintf(stderr, "name is too long");
    //     exit(1);
    // }

    // use calloc first
    // if (user->id >= 1)
        // user->id = user->id + 1;
    // else
    kv->id = id;

    strncpy(kv->key, key, sizeof(kv->key) - 1);

    kv->key[sizeof(kv->key) - 1] = '\0';

    strncpy(kv->value, value, sizeof(kv->value) - 1);

    kv->value[sizeof(kv->value) - 1] = '\0';
    // return *u;
}

void get_kv_pair(kv_pair_array *arr, const char *key) {
    if (key == NULL) {
        fprintf(stderr, "name is required");
        return;
    }

    const kv_pair *kv_pair_array_end = arr->kvs + arr->count;

    bool present = false;

    for (kv_pair *kv = arr->kvs; kv < kv_pair_array_end; kv++) {
        if (strncmp(key, kv->key, sizeof(kv->key)) == 0) {
            printf("Retrieved %s\n", kv->value);
            present = true;
        }
    }

    if (!present) {
        printf("Not found: (nil)\n");
    }
}

int init_kv_pair_array(kv_pair_array *arr) {
    arr->capacity = 2;
    arr->count = 0;
    arr->kvs = malloc(arr->capacity * sizeof(kv_pair));
    return arr->kvs == NULL ? -1 : 0;
}

int kv_pair_array_insert(kv_pair_array *arr, const char *key, const char *value) {
    if (strlen(key) > 50 || strlen(value) > 50) {
        fprintf(stderr, "ERR key or value too long\n");
        return -1;
    }

    const kv_pair *kv_pair_array_end = arr->kvs + arr->count;

    bool present = false;

    for (kv_pair *u = arr->kvs; u < kv_pair_array_end; u++) {
        if (strncmp(key, u->key, sizeof(u->key)) == 0) {
            present = true;
        }
    }

    // keep simple, no duplicate keys
    if (present) {
        fprintf(stderr, "ERR key already exist");
        return -1;
    }
    // insert in resizable manner

    // int count = arr->count;

    // space will be created later
    // user *new_user = malloc(sizeof(user));

    if (arr->count == arr->capacity) {
        // available memory used
        // resize
        int new_capacity = arr->capacity * 2;
        // const int tmp = arr->capacity;
        // arr->capacity = arr->capacity * 2;
        // arr->users should point to the users memory block
        kv_pair *temp = realloc(arr->kvs, new_capacity * sizeof(kv_pair));

        if (temp == NULL) {
            // realloc failed
            fprintf(stderr, "realloc");
            // free(temp); // freeing temp when its null? lol
            return -1;
        }

        arr->kvs = temp; // enlarging the block. capacity is X2
        // arr->size = arr->capacity;
        arr->capacity = new_capacity;

        // we need to use pointer arithmetic to add the new user
        // user *new_user_addr = arr->users + arr->count;
        ;
        // calculate the location in memory for the last created user
        // return 0;
    }

    // user *new_user_addr = arr->users + arr->count;
    // *new_user_addr = init_user(new_user_addr, name);
    // arr->count++;

    init_kv_pair(&arr->kvs[arr->count], key, value, arr->count + 1); // study
    arr->count++;
    return 0;
}

// for GET command
void split_line(char *line, char **cmd, char **key, char **value) {
    *cmd = line;
    *key = NULL;
    *value = NULL;

    // char *value = NULL;

    // if (mem == NULL) {
    //     return NULL;
    // }

    char *space = strchr(line, ' ');
    if (space == NULL) return; // means nothing after key

    // no dereferencing of value. this should point
    // to the first character of key and keep moving
    // in memory until the next null terminating
    // character is encountered. fgets() should
    // provide this termination
    *space = '\0';
    *key = space + 1;

    space = strchr(*key, ' ');
    if (space == NULL) return; // means nothing after key
    *space = '\0';
    *value = space + 1;
}

void delete_kv_pair(kv_pair_array *arr, char *key) {
    if (key == NULL || arr->count == 0) {
        return;
    }

    // swap and pop
    kv_pair *last_kv_pair = &arr->kvs[arr->count - 1];

    const kv_pair *kv_pair_array_end = arr->kvs + arr->count;

    for (kv_pair *u = arr->kvs; u < kv_pair_array_end; u++) {
        if (strncmp(key, u->key, sizeof(u->key)) == 0) {
            printf("Deleted %s\n", u->value);
            *u = *last_kv_pair;
            arr->count--;
            return;
        }
    }
}

// void parse_command(
//     const operation_enum op,
//     user_array *arr,
//     const char *name,
//     char *command) {
//
//     // strcspn gives the first time the index
//     // of an unwanted character was encountered
//     while (fgets(command,
//         sizeof(command), stdin)) {
//         command[strcspn(command, "\n")] = '\0';
//
//         // parse
//         switch (op) {
//             case SET: {
//                 if (validate_key_and_value(command))
//                     insert(arr, name);
//                 break;
//             }
//             case GET: {
//                 const char *k = get_key(command); // bug here. this is getting by value
//                 if (k == NULL) {
//                     fprintf(stderr, "key cannot be null");
//                     exit(1);
//                 }
//                 get_user(arr, name);
//                 break;
//             }
//             case EXIT:
//                 printf("Existing program\n");
//                 exit(0);
//             default:
//                 fprintf(stderr, "ERR unknown command\n");
//                 exit(1);
//         }
//     }
// }

operation_enum parse_op(const char *cmd) {
    if (strcasecmp(cmd, "SET") == 0) return SET; // 0
    if (strcasecmp(cmd, "GET") == 0) return GET;    // 1
    if (strcasecmp(cmd, "EXIT") == 0) return EXIT;   // 3
    if (strcasecmp(cmd, "DEL") == 0) return DEL;   // 3

    return UNKNOWN;
}

// // int main(int argc, char **argv) {
// int main(void) {
//     // if (argc == 0) {
//     //     fprintf(stderr,"no arguments");
//     //     exit(1);
//     // }
//     user_array arr;
//
//     if (init_user_array(&arr) != 0) return 1;
//
//     char line[256];
//     while (fgets(line,
//         sizeof(line), stdin)) {
//         line[strcspn(line, "\n")] = '\0';
//
//         if (line[0] == '\0') continue;
//
//         char *cmd, *key, *value;
//         split_line(line, &cmd, &key, &value);
//
//         // parse
//         switch (parse_op(cmd)) {
//             case SET: {
//                 if (key == NULL
//                     || value == NULL) {
//                     // if (validate_key_and_value(command))
//                     // insert(arr, name);
//                     fprintf(stderr, "ERR wrong args");
//                     break;
//                     }
//             }
//             case GET: {
//                 // const char *k = get_key(command); // bug here. this is getting by value
//                 if (key == NULL) {
//                     fprintf(stderr, "ERR wrong args");
//                     break;
//                 }
//                 get_user(&arr, key);
//                 break;
//             }
//             case EXIT:
//                 free(arr.users);
//                 exit(0);
//             default:
//                 fprintf(stderr, "ERR unknown command\n");
//         }
//     }
//     // char *op_str = strchr(*argv, ' ');
//     //
//     // operation_enum operation = parse_op(op_str);
//     //
//     // user_array *arr = malloc(sizeof(user_array));
//     //
//     // init_user_array(arr);
//     // user *users = malloc(sizeof(user));
//     // arr->users = users;
//     //
//     // parse_command(operation, arr)
//     free(arr.users);
//     return 0;
// }

//
// void list_users(user_array *arr) {
//     
//
//
//     user *end = arr->users + arr->count;
//
//     for (user *u = 0; u < end; u++) {
//         printf("{ ");
//     }
//
//
// }
