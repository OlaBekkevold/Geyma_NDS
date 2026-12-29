#ifndef GEYMA_NDS_CONFIG_H
#define GEYMA_NDS_CONFIG_H

#define CONFIG_PATH "/dssync.ini"
#define HOST_MAX 64

typedef struct
{
    char host[HOST_MAX];
    unsigned int port;
} config;

int config_load(config *cfg);
int config_save(const config *cfg);
int config_prompt(config *cfg);

#endif
