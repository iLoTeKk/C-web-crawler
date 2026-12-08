#ifndef CRAWL_H
#define CRAWL_H

typedef struct{
    char*url;
    int depth;
}Front;

typedef struct{
    Front *front;
    char **visited;
    int visitedCount;
}Crawler;

#endif