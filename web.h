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


char *webRequest(char *input);
size_t writeChunk(void *data, size_t size, size_t nmemb, void *userdata);

#endif 