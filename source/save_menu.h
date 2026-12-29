#ifndef GEYMA_NDS_SAVEMENU_H
#define GEYMA_NDS_SAVEMENU_H

#define MAX_SAVES 10

typedef struct
{
    char saveNames[MAX_SAVES][64];
    int saveCount;
    int currentIndex;
} SaveMenu;

void drawMenu();
int updateMenu();
int populateSaves(const char * const *saves, int count);

#endif //GEYMA_NDS_SAVEMENU_H
