#ifndef GEYMA_NDS_SAVEMENU_H
#define GEYMA_NDS_SAVEMENU_H

#define MAX_SAVES 10

typedef struct
{
    char save_names[MAX_SAVES][64];
    int save_count;
    int current_index;
} save_menu;

void draw_menu();
int update_menu();
int populate_saves(const char * const *saves, int count);

#endif //GEYMA_NDS_SAVEMENU_H
