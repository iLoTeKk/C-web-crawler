#include"crawl.h"
#include"web.h"
#include"parse.h"
#include<string.h>

/*
        stackInit(&crawler->stack, crawler->maxLinks);
*/

void Crawl(Crawler* crawler, const char* start_url){
    /*
    * Crawling Logic
    */
    if(!crawler){
        return;
    }

    if(crawler->mode == 1)
    {
        // should free 
        crawler->visited[crawler->visitedCount++] = strdup(start_url);
        if(!crawler->visited[crawler->visitedCount - 1]){
            crawler->visitedCount--;
            return;
        }

        Front *front = malloc(sizeof(Front));
        if(!front){
            crawlerVisitedFree(crawler);
            return;
        }
        front->url = strdup(start_url);
        if(!front->url){
            free(front);
            crawlerVisitedFree(crawler);
            return;
        }
        front->depth = 0;
        stackAdd(&crawler->stack, front);


        while(!stackIsEmpty(&crawler->stack) && crawler->foundLinks < crawler->maxLinks){
            //Should free current and the url inside current
            Front* current = (Front*)stackPop(&crawler->stack);

            char*html = webRequest(current->url);
            if(!html){
                free(current->url);
                free(current);
                continue;
            }

            //Should Free hrefs
            Hrefs hrefs = parseHtml(html);
            if(hrefs.count == 0){
                free(html);
                free(current->url);
                free(current);
                continue;
            }
            free(html);

            for(int i = 0; (i < hrefs.count) && (crawler->foundLinks < crawler->maxLinks) ; i++){
                if(normalizeHref(&hrefs.urls[i], current->url) && !isVisited(crawler, hrefs.urls[i])){
                    crawler->visited[crawler->visitedCount++] = strdup(hrefs.urls[i]);
                    if(!crawler->visited[crawler->visitedCount - 1]){
                        crawler->visitedCount--;
                        continue;
                    } 

                    fprintf(stdout,"%zu- Found this sublink:%s %s %s |"
                        "From this origignal link:%s %s %s\n",
                        crawler->foundLinks++,
                        AC_GREEN ,
                        hrefs.urls[i],
                        AC_NORMAL ,
                        AC_RED,
                        current->url,
                        AC_NORMAL);

                    if(current->depth + 1 < crawler->maxDepth){

                        Front *next = malloc(sizeof(Front));
                        if(!next){
                            free(crawler->visited[--crawler->visitedCount]);
                            continue;
                        }

                        next->url = strdup(hrefs.urls[i]);
                        if(!next->url){
                            free(crawler->visited[--crawler->visitedCount]);
                            free(next);
                            continue;
                        }

                        next->depth = current->depth + 1;
                        if(!stackAdd(&crawler->stack, next)){
                            free(next->url);
                            free(next);
                            continue;
                        }
                    }

                }
            }
            freeHrefs(&hrefs);
            free(current->url);
            free(current);
        }
        while(!stackIsEmpty(&crawler->stack)){
            Front* clean = (Front*)stackPop(&crawler->stack);
            free(clean->url);
            free(clean);
        }

        crawlerVisitedFree(crawler);
        stackDelete(&crawler->stack);
    }

    else if(crawler->mode == 2)
    {
        crawler->visited[crawler->visitedCount++] = strdup(start_url);
        if(!crawler->visited[crawler->visitedCount - 1]){
            crawler->visitedCount--;
            return;
        }

        Front *front = malloc(sizeof(Front));
        if(!front){
            crawlerVisitedFree(crawler);
            return;
        }
        front->url = strdup(start_url);
        if(!front->url){
            free(front);
            crawlerVisitedFree(crawler);
            return;
        }
        front->depth = 0;
        queueAdd(&crawler->queue, front);


        while(!queueIsEmpty(&crawler->queue) && crawler->foundLinks < crawler->maxLinks){
            //Should free current and the url inside current
            Front* current = (Front*)queuePop(&crawler->queue);

            char*html = webRequest(current->url);
            if(!html){
                free(current->url);
                free(current);
                continue;
            }

            //Should Free hrefs
            Hrefs hrefs = parseHtml(html);
            if(hrefs.count == 0){
                free(html);
                free(current->url);
                free(current);
                continue;
            }
            free(html);

            for(int i = 0; (i < hrefs.count) && (crawler->foundLinks < crawler->maxLinks) ; i++){
                if(normalizeHref(&hrefs.urls[i], current->url) && !isVisited(crawler, hrefs.urls[i])){
                    crawler->visited[crawler->visitedCount++] = strdup(hrefs.urls[i]);
                    if(!crawler->visited[crawler->visitedCount - 1]){
                        crawler->visitedCount--;
                        continue;
                    } 

                    fprintf(stdout,"%zu- Found this sublink:%s %s %s |"
                        "From this origignal link:%s %s %s\n",
                        crawler->foundLinks++,
                        AC_GREEN ,
                        hrefs.urls[i],
                        AC_NORMAL ,
                        AC_RED,
                        current->url,
                        AC_NORMAL);

                    if(current->depth + 1 < crawler->maxDepth){

                        Front *next = malloc(sizeof(Front));
                        if(!next){
                            free(crawler->visited[--crawler->visitedCount]);
                            continue;
                        }

                        next->url = strdup(hrefs.urls[i]);
                        if(!next->url){
                            free(crawler->visited[--crawler->visitedCount]);
                            free(next);
                            continue;
                        }

                        next->depth = current->depth + 1;
                        if(!queueAdd(&crawler->queue, next)){
                            free(next->url);
                            free(next);
                            continue;
                        }
                    }

                }
            }
            freeHrefs(&hrefs);
            free(current->url);
            free(current);
        }
        while(!queueIsEmpty(&crawler->queue)){
            Front* clean = (Front*)queuePop(&crawler->queue);
            free(clean->url);
            free(clean);
        }

        crawlerVisitedFree(crawler);
        queueDelete(&crawler->queue);
    }
    else
    {
        return;
    }
    return;
}


bool isVisited(const Crawler*crawler, const char* url){
    for(int i = 0; i < crawler->visitedCount; i++){
        if(strcmp(url, crawler->visited[i]) == 0)
            return true;
    }
    return false;
}


void crawlerVisitedFree(Crawler *crawler){
    if(!crawler){
        return;
    }

    if(!crawler->visited){
        return;
    }

    for(int i = 0; i < crawler->visitedCount; i++){
        if(crawler->visited[i]){
            free(crawler->visited[i]);
            crawler->visited[i] = NULL;
        }
    }
    free(crawler->visited);
    crawler->visitedCount = 0;
}