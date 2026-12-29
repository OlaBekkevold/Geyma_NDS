#include "save_menu.h"
#include "nds.h"
#include "stdio.h"

static save_menu menu;

int populate_saves(const char * const *saves, int count)
{
    
    menu.current_index = 0;
    menu.save_count = count;

    if (menu.save_count > MAX_SAVES)
    {
        menu.save_count = MAX_SAVES;
    }

    for (int i = 0; i < menu.save_count; i++)
    {
        strcpy(menu.save_names[i], saves[i]);
    }

    return 0;
}

void draw_menu()
{
    consoleClear();
    for (int i = 0; i < menu.save_count; i++)
    {
        if (i == menu.current_index)
        {
            iprintf("> %d. %s\n", i+1, menu.save_names[i]);
        } else
        {
            iprintf("  %d. %s\n", i+1, menu.save_names[i]);
        }

    }
}

int update_menu()
{
    scanKeys();
    int k_down = keysDown();

    if (k_down & KEY_UP)
    {
        menu.current_index--;
        if (menu.current_index < 0)
        {
            menu.current_index = menu.save_count - 1;
        }
        draw_menu();
    }

    if (k_down & KEY_DOWN)
    {
        menu.current_index++;
        if (menu.current_index >= menu.save_count)
        {
            menu.current_index = 0;
        }
        draw_menu();
    }

    return -2;
}
