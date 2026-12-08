#ifndef CRAWL_H
#define CRAWL_H
#include<stdio.h>
#include<stdlib.h>
#include"stack.h"
#include"queue.h"

typedef struct{
    char*url;
    int depth;
}Front;

typedef struct{
    Stack stack;
    Queue queque;
    char **visited;
    size_t visitedCount;
    size_t maxLinks;
    size_t maxDepth;
    size_t mode;
}Crawler;

void Crawl(Crawler* crawler);

#endif