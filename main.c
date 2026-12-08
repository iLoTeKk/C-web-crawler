#include "parse.h"
#include "web.h"


int main(int argc, char* argv[])
{
    /*
    * Validate and store CLI Arguments
    */
    if (argc != 5)
    {
        printf("Usage ./main [URL] [links_wanted] [mode (1|2)] [Depth]\n");
        printf("e.g: ./main https://cs50.harvard.edu/x/ 100 1\n");
        return 0;
    }
    char *userLink = argv[1];
    int maxLinks = atoi(argv[2]);
    int mode = atoi(argv[3]);
    int depth = atoi(argv[4]);

    if (mode < 1 || mode > 2)
    {
        printf("Mode should only be 1 or 2\n");
        return 1;
    }

    if (strncmp(userLink, "http://", 7) != 0 && strncmp(userLink, "https://", 8) != 0)
    {
        printf("the url should be include the http or https beginnig");
    }

}