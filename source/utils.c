#include "utils.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

// DYNAMIC ARRAY OF STRINGS

dyn_array init_dyn_array(const int capacity)
{
    char **arr = calloc(capacity, sizeof(char *));
    if (arr == NULL)
    {
        iprintf("Calloc failed\n");
        return (dyn_array){.arr = NULL, .capacity = 0, .size = 0};
    }
    return (dyn_array){arr, capacity, 0};
}

int append_dyn_array(dyn_array *arr_struct, const char *str)
{

    if (arr_struct->size >= arr_struct->capacity)
    {
        arr_struct->capacity *= 2;
        char **tmp = realloc(arr_struct->arr, arr_struct->capacity * sizeof(char *));
        if (tmp == NULL)
        {
            iprintf("Realloc failed\n");
            for (int i = 0; i < arr_struct->size; i++)
            {
                free((arr_struct->arr)[i]);
            }
            free(arr_struct->arr);
            return -1;
        }
        arr_struct->arr = tmp;
    }
    (arr_struct->arr)[arr_struct->size] = strdup(str);
    (arr_struct->size)++;
    return 0;
}

void free_dyn_array(dyn_array *arr_struct)
{
    for (int i = 0; i < arr_struct->size; i++)
    {
        free(arr_struct->arr[i]);
    }
    free(arr_struct->arr);
    // Nulling to prevent use-after-free and double-free bugs
    arr_struct->arr = NULL;
    arr_struct->capacity = 0;
    arr_struct->size = 0;
}

// KEYBOARD

void on_key_press(int key)
{
    if (key > 0) iprintf("%c", key);
}