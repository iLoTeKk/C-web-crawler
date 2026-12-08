#include "web.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>


//web request function
char *webRequest(char *input)
{

    Response response;
    response.string = malloc(1 * sizeof(char));
    if(response.string == NULL){
        fprintf(stderr, "Malloc Failed\n");
        return NULL;
    }
    response.string[0] = '\0';
    response.size = 0;

    //this curl variable to access a file handle
    CURL *curl;
    // and the CURLcode to store the return value
    CURLcode result;

    //this will return a curl handle
    curl = curl_easy_init();
    //if the curl fails it'll return null
    if (curl == NULL)
    {
        fprintf(stderr,"Curl handle failed\n");
        free(response.string);
        curl_easy_cleanup(curl);
        return NULL;
    }

    //this functions will set up the option we need for the request there are more opitons we can read the documentation if we need more
    curl_easy_setopt(curl, CURLOPT_URL, input);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeChunk);
    //this one so we can store it as a variable
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *) &response);
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/117.0.0.0 Safari/537.36");
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L); 

    //if the request succeded it'll return CURLE_OK
    result = curl_easy_perform(curl);

    if (result != CURLE_OK)
    {
        fprintf(stderr,"Request failed for %s: %s\n", input, curl_easy_strerror(result));
        free(response.string);
        curl_easy_cleanup(curl);
        return NULL;
    }

    // this to store the response as a string
    char *string_result = response.string;

    //cleaning the memory
    curl_easy_cleanup(curl);

    //string_result is should be freed later
    return string_result;
}

//to store the request in a string function
size_t writeChunk(void *data, size_t size, size_t nmemb, void *userdata)
{
    //to make sure that size doesn't change according to the documintaion
    size_t real_size = size * nmemb;

    //casting the passed variable to Response Struct.
    Response *response = (Response *) userdata;

    //to allocate the data
    char *ptr = realloc(response->string , response->size + real_size +1);
    if (ptr == NULL)
    {
        return CURL_WRITEFUNC_ERROR;
    }
    response->string = ptr;
    memcpy(&(response->string[response->size]), data, real_size);
    response->size += real_size;
    response->string[response->size] = 0;

    return real_size;
}