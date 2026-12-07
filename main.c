#include "parse.h"
#include "web.h"



//main function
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
    char *user_link = argv[1];
    int links_wanted = atoi(argv[2]);
    int Mode = atoi(argv[3]);
    int Depth = atoi(argv[4]);

    if (Mode < 1 || Mode > 2)
    {
        printf("Mode should only be 1 or 2\n");
        return 1;
    }

    if (strncmp(user_link, "http://", 7) != 0 && strncmp(user_link, "https://", 8) != 0)
    {
        printf("the url should be include the http or https beginnig");
    }
    
}