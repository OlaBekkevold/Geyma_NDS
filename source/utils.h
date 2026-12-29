#ifndef GEYMA_NDS_UTILS_H
#define GEYMA_NDS_UTILS_H

typedef struct
{
    char **arr;
    int capacity;
    int size;
} dyn_array;

dyn_array init_dyn_array(int capacity);
int append_dyn_array(dyn_array *arr_struct, const char *str);
void free_dyn_array(dyn_array *arr_struct);

void on_key_press(int key);

#endif //GEYMA_NDS_UTILS_H
