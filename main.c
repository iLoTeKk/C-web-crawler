#include"crawl.h"


int main(int argc, char* argv[])
{
    /*
    * Validate and store CLI Arguments
    */
    if (argc != 5)
    {
        printf("Usage ./main [URL] [links_wanted] [mode (1|2)] [Depth]\n");
        printf("e.g: ./main https://cs50.harvard.edu/x/ 100 1\n");
        return -1;
    }
    char *userLink = argv[1];
    int maxLinks = atoi(argv[2]);
    int mode = atoi(argv[3]);
    int depth = atoi(argv[4]);


    if (mode < 1 || mode > 2)
    {
        fprintf(stderr,"Mode should only be 1 or 2\n");
        return -1;
    }

    if (strncmp(userLink, "http://", 7) != 0 && strncmp(userLink, "https://", 8) != 0)
    {
        fprintf(stderr,"the url should be include the http or https beginnig\n");
        return -1;
    }

    if(maxLinks <= 0 || depth <= 0)
    {
        fprintf(stderr, "Links Or Depth can't be less or equal to 0\n");
        return -1;
    }


    Crawler crawler = {0};

    crawler.visited = malloc((maxLinks + 1) * sizeof(char *));
    if (!crawler.visited) {
        fprintf(stderr,"Heap have Problems try again\n");
       return -1;
    }

    crawler.maxDepth = depth;
    crawler.maxLinks = maxLinks;
    crawler.mode = mode;
    if(mode == 1)
        stackInit(&crawler.stack, maxLinks);
    if(mode == 2)
        queueInit(&crawler.queue, crawler.maxLinks);

    Crawl(&crawler,userLink);

    return 0;
}