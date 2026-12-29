#include "connection.h"
#include <nds.h>
#include <stdio.h>
#include <dswifi9.h>
#include <sys/socket.h>
#include <string.h>
#include <netdb.h>

connection_t g_conn = { .sockfd =  -1, .state = CONN_DOWN };


// CONNECTION SETUP

void conn_set(const char* host, unsigned short port)
{
    if (g_conn.state == CONN_UP) conn_close();
    snprintf(g_conn.host, sizeof(g_conn.host), "%s", host);
    g_conn.port = port;
}

int conn_ensure_ready(void)
{
    if (g_conn.state == CONN_UP) return 0;

    if (conn_init() != 0)
    {
        iprintf("Unable to connect to server\n");
        return -1;
    }

    iprintf("Connection established\n");
    return 0;
}

int conn_init()
{
    struct sockaddr_in sain;
    memset(&sain, 0, sizeof(sain));
    sain.sin_family = AF_INET;
    sain.sin_port = htons(g_conn.port);

    if (inet_aton(g_conn.host, &sain.sin_addr) == 0)
    {
        iprintf("Resolving %s...\n", g_conn.host);
        struct hostent *he = gethostbyname(g_conn.host);
        if (he == NULL || he->h_addr_list[0] == NULL)
        {
            iprintf("Could not resolve %s\n", g_conn.host);
            return -1;
        }
        memcpy(&sain.sin_addr, he->h_addr_list[0], sizeof(sain.sin_addr));
    }

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1)
    {
        iprintf("Socket creation failed\n");
        return -1;
    }

    if (connect(sock, (struct sockaddr*)&sain, sizeof(sain)) == -1)
    {
        iprintf("Connection failed\n");
        closesocket(sock);
        return -1;
    }

    g_conn.sockfd = sock;
    g_conn.state = CONN_UP;
    return 0;
}

void conn_close(void)
{
    if (g_conn.state != CONN_UP) return;
    shutdown(g_conn.sockfd, 0);
    closesocket(g_conn.sockfd);
    g_conn.state = CONN_DOWN;
    iprintf("Closed connection\n");
}

// SENDING AND RECEIVING DATA

int conn_send(const void* data, size_t len)
{
    if (conn_ensure_ready() == - 1) return -1;

    if (send(g_conn.sockfd, data, len, 0) == -1)
    {
        iprintf("Failed to send request\n");
        return -1;
    }
    iprintf("Sent %d bytes\n", len);
    return 0;
}

int conn_recv(response_info *info, body_chunk_handler handler, void *user_data)
{
    static char header_buffer[1024];
    int header_len = 0;
    int recvd_len;
    char *body_start = nullptr;

    while ((recvd_len = recv(g_conn.sockfd, header_buffer + header_len, sizeof(header_buffer) - 1 - header_len, 0)) > 0)
    {
        header_len += recvd_len;
        header_buffer[header_len] = 0;

        body_start = strstr(header_buffer, "\r\n\r\n");
        if (body_start)
        {
            body_start += 4;
            break;
        }
        if (header_len >= (int)sizeof(header_buffer) - 1)
        {
            iprintf("Header too large\n");
            return -1;
        }

    }
    if (!body_start)
    {
        iprintf("Failed to find end of header\n");
        return -1;
    }

    info->content_length = 0;
    char *cl = strstr(header_buffer, "Content-Length:");
    if (cl)
    {
        info->content_length = atoi(cl + 16);
    } else
    {
        iprintf("Content-Length not found\n");
        return -1;
    }

    int already_recvd = header_len - (body_start - header_buffer);
    if (already_recvd > 0)
    {
       if (handler(body_start, already_recvd, user_data) == -1) return -1;
    }

    int body_recvd = already_recvd;
    char chunk[512];
    int chunk_len = 0;
    while (body_recvd < info->content_length)
    {
        chunk_len = recv(g_conn.sockfd, chunk, sizeof(chunk), 0);
        if (chunk_len <= 0) break;
        if (handler(chunk, chunk_len, user_data) == -1) return -1;
        body_recvd += chunk_len;

    }

    return body_recvd == info->content_length ? 0 : -1;


}
