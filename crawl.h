#ifndef CRAWL_H
#define CRAWL_H
#include<stdio.h>
#include<stdlib.h>
#include"stack.h"
#include"queue.h"
#include"parse.h"
#include"web.h"


#define AC_RED "\x1b[31m"
#define AC_GREEN "\x1b[32m"
#define AC_NORMAL "\x1b[m"
#define AC_BLUE "\x1b[34m"

typedef struct{
    char*url;
    int depth;
}Front;

typedef struct{
    Stack stack;
    Queue queue;
    char **visited;
    size_t visitedCount;
    size_t maxLinks;
    size_t maxDepth;
    size_t mode;
    size_t foundLinks;
}Crawler;

void Crawl(Crawler* crawler, const char* start_url);
bool isVisited(const Crawler*crawler, const char* url);
void crawlerVisitedFree(Crawler *crawler);

#endif