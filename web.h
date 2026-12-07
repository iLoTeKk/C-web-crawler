#ifndef WEB_H
#define WEB_H
#include <stdio.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <curl/curl.h>

// this for the chunck function so we can store the request as a string
typedef struct
{
    char *string;
    size_t size;
} Response;


char *web_req(char *input);
size_t write_chunk(void *data, size_t size, size_t nmemb, void *userdata);

#endif 