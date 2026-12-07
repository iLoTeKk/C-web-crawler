#include "crawler.h"
#include "web.h"



//main function
int main(int argc, char* argv[])
    {
        //this to check that the user inputed the right amount of arguments
        if (argc != 5)
            {
                printf("Usage ./main [URL] [links_wanted] [mode(1 or 2)] [Depth]\n \
                     note: idk what is the deffirence between those 2 modes but they are 2 different logic \n");
                printf("e.g: ./main https://cs50.harvard.edu/x/ 100 1\n");
                return 0;
            }
        //to store the result_mode as an int so we can deal with it
        int Depth = atoi(argv[4]);
        //also to store the Mode in an int variable so we can use it
        int Mode = atoi(argv[3]);
        //to make sure that the mode is either 1 or 2
        if (Mode < 1 || Mode > 2)
        {
            printf("mode should only be 1 or 2\n");
            return 1;
        }
        // ..
        // int tot_crw = atoi(argv[5]);
        int links_wanted = atoi(argv[2]);
        // here we're allocating memory for the urlman
        urlman = malloc(sizeof(urltmp) * Depth);
        //cheack that it's not empty and the allocating goes well
        if(urlman == NULL)
        {
            printf("failed to allocate memory");
            return 1;
        }
        //store the link as a string so we can deal with it
        char *user_link = argv[1];
        //cheack that the url is valid from the beginning
        if (strncmp(user_link, "http://", 7) != 0 && strncmp(user_link, "https://", 8) != 0)
        {
            printf("the url should be include the http or https beginnig");
        }
        //cheack that the request worked
        if (web_req(user_link) == NULL)
        {
        fprintf(stderr, "No Html found Or Invalid link (make sure that the URL deosn't redirect you) \n");
        free(urlman);
        return 1;
        }
        //here we're allocating memory for the linkes array we initiated before
        linkes = malloc(sizeof(Links) * links_wanted);
        //make sure that the allocation goes well
        if (linkes == NULL)
        {
            fprintf(stderr, "Memory Allocation Field \n");
            free(urlman);
            return 1;
        }
        // i think this is not efficient, but to initiate the link_found with false values as the default
        for (int i = 0; i < links_wanted; i++)
        {
            linkes[i].link_found = false;
        }

            parse_links(user_link, links_wanted, Mode, Depth);


        //freeing the allocation
        free(linkes);
        free(urlman);
    }