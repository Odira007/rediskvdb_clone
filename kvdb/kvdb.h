//
// Created by user on 12/14/2026.
//

#ifndef LEARNING_C_KVDB_H
#define LEARNING_C_KVDB_H



#define NAME_MAX_CHARS = 255;

typedef struct kv_pair {
    char key[51];
    int id;
    char value[51];
} kv_pair;

typedef struct kv_pair_array {
    kv_pair *kvs;
    int capacity;
    int count;
} kv_pair_array;

typedef enum {
    SET = 0, GET = 1, DEL = 2, EXIT = 3, UNKNOWN = 4
} operation_enum;

void init_kv_pair(kv_pair *user, const char *key, const char *value, int id);

// int create_user(user *user);

void get_kv_pair(kv_pair_array *arr, const char *key);
// void process_op(operation_enum op, user_array *arr, const char *name);
operation_enum parse_op(const char *cmd);
int init_kv_pair_array(kv_pair_array *arr);

int kv_pair_array_insert(kv_pair_array *arr, const char *name, const char *value);

void split_line(char *line, char **cmd, char **key, char **value);

void delete_kv_pair(kv_pair_array *arr, char *key);
#endif //LEARNING_C_KVDB_H


