#include "connection.h"
#include "save_menu.h"
#include "utils.h"
#include "config.h"
#include <nds.h>
#include <stdio.h>
#include <dswifi9.h>
#include <sys/socket.h>
#include <fat.h>
#include <dirent.h>


typedef struct
{
    char *buf;
    int pos;
    int cap;
} buffer_sink;

int append_to_buffer(const char *data, int len, void *user_data);
int get_saves();
int get_local_saves();


int main(void)
{
    videoSetModeSub(MODE_0_2D);
    vramSetBankC(VRAM_C_SUB_BG);
    dmaFillWords(0, BG_GFX_SUB, 128 * 1024);

    consoleDemoInit();
    Keyboard *kbd = keyboardDemoInit();
    kbd->OnKeyPressed = on_key_press;
    keyboardHide();

    if (isDSiMode())
    {
        iprintf("DSiMode enabled\n");
    } else
    {
        iprintf("DSiMode disabled\n");
    }

    iprintf("dsSync started\n");

    if (!fatInitDefault())
    {
        iprintf("Fat initialisation failed\n");
        return -1;
    }

    iprintf("Initializing Wifi...\n");
    if (!Wifi_InitDefault(WFC_CONNECT))
    {
        iprintf("Wifi connection failed\n");
        return -1;
    }
    iprintf("Wifi connection established\n");

    config cfg = {0};
    if (config_load(&cfg) != 0)
    {
        while (config_prompt(&cfg) != 0)
        {
            iprintf("Try again\n");
        }
        if (config_save(&cfg) != 0) iprintf("Could not save config\n");
    }

    conn_set(cfg.host, cfg.port);

    get_saves();

    draw_menu();

    while (pmMainLoop())
    {
        int result = update_menu();
        swiWaitForVBlank();
        int keys = keysDown();
        if (keys & KEY_SELECT)
        {
            conn_close();
            if (config_prompt(&cfg) == 0)
            {
                config_save(&cfg);
                conn_set(cfg.host, cfg.port);
            }
            get_saves();
            draw_menu();
        }
        if (keys & KEY_START) break;
    }
    conn_close();
    return 0;
}


int get_local_saves()
{
    struct dirent *pent;
    DIR* pdir = opendir("/roms/nds");

    if (!pdir)
    {
        iprintf("Error opening directory\n");
        closedir(pdir);
        return -1;
    }


    dyn_array arrStruct = init_dyn_array(5);
    if (arrStruct.arr == NULL)
    {
        iprintf("Realloc failed\n");
        return -1;
    }

    while ((pent = readdir(pdir)) != NULL)
    {
        append_dyn_array(&arrStruct, pent->d_name);
    }
    populate_saves((const char * const *)arrStruct.arr, arrStruct.size);

    free_dyn_array(&arrStruct);
    closedir(pdir);
    return 0;
}


int append_to_buffer(const char *data, int len, void *user_data)
{
    buffer_sink *sink = (buffer_sink *)user_data;
    if (sink->pos + len < sink->cap)
    {
        memcpy(sink->buf + sink->pos, data, len);
        sink->pos += len;
        sink->buf[sink->pos] = 0;
    } else
    {
        iprintf("Buffer overflow\n");
        return -1;
    }

    return 0;
}

int get_saves()
{
    if (conn_ensure_ready() == -1) return -1;

    char request[256];

    int n = sniprintf(request, sizeof(request),
                    "GET /saves HTTP/1.1\r\n"
                    "Host: %s:%u\r\n"
                    "User-Agent: DsSync\r\n\r\n",
                    g_conn.host, g_conn.port);
    if (n < 0 || n >= (int)sizeof(request))
    {
        iprintf("Request too long\n");
        return -1;
    }

    if (conn_send(request, (size_t)n) == -1) return -1;

    static char list_buf[2096];
    buffer_sink sink = {list_buf, 0, sizeof(list_buf)};
    response_info info;
    // Make sure listBuf does not contain old data
    list_buf[0] = '\0';
    if (conn_recv(&info, append_to_buffer, &sink) == -1)
    {
        iprintf("Error receiving response from server\n");
        return -1;
    }


    dyn_array arrStruct = init_dyn_array(5);
    if (arrStruct.arr == NULL)
    {
        iprintf("Realloc failed\n");
        return -1;
    }

    char *token = strtok(list_buf, "\r\n");
    while (token != NULL)
    {
        append_dyn_array(&arrStruct, token);

        token = strtok(nullptr, "\r\n");
    }

    populate_saves((const char * const *)arrStruct.arr, arrStruct.size);

    free_dyn_array(&arrStruct);
    return 0;
}