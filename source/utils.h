#ifndef GEYMA_NDS_UTILS_H
#define GEYMA_NDS_UTILS_H

typedef struct
{
    char **arr;
    int capacity;
    int size;
} DynArray;

DynArray initDynArray(int capacity);
int appendDynArray(DynArray *arrStruct, const char *str);
void freeDynArray(DynArray *arrStruct);

void on_key_press(int key);

#endif //GEYMA_NDS_UTILS_H
