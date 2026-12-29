#ifndef GEYMA_NDS_CONNECTION_H
#define GEYMA_NDS_CONNECTION_H
#include <stddef.h>

typedef enum { CONN_DOWN, CONN_UP, CONN_RECONNECTING } conn_state_t;

typedef struct
{
    int sockfd;
    conn_state_t state;
    char host[64];
    unsigned short port;
} connection_t;

extern connection_t g_conn;

typedef struct
{
    int status_code;
    int content_length;
} response_info;

typedef int (*body_chunk_handler)(const char *data, int len, void *user_data);

void conn_set(const char* host, unsigned short port);
int conn_init();
int conn_ensure_ready(void);
void conn_close(void);
int conn_send(const void *data, size_t len);
int conn_recv(response_info *info, body_chunk_handler handler, void *user_data);


#endif