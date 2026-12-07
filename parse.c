// Libraries
#include "parse.h"
#include "web.h"
#include <stdio.h>
#include <string.h>
#include <libxml2/libxml/HTMLparser.h>
#include <libxml2/libxml/xpath.h>
#include <stdbool.h>
#include <libxml2/libxml/uri.h>
#include <libxml2/libxml/parser.h>


// functions calling And constant values
void parse_links(char *url, int links_wanted, int Mode, int Depth);
bool is_duplicate(char *url);


#define AC_RED "\x1b[31m"
#define AC_GREEN "\x1b[32m"
#define AC_NORMAL "\x1b[m"
#define AC_BLUE "\x1b[34m"


//this struct to keep track of the link url and if the link is found

// we initiate it so we can allocate it later
Links *linkes = NULL;

//this is the count of the total links
int link_count = 0;
//this is the count of the crawled times AKA links_wanted
int link_crawled = 0;
//we initiate it also
urltmp *urlman = NULL;



//parsing function
void parse_links(char *url,int links_wanted, int Mode, int Depth)
{
    //the statements to end the recursion
    if (link_count >= links_wanted)
    {
        printf("finished crawling due links limit\n");
        return;
    }
    if (link_crawled >= Depth)
    {
        printf("finished crawling deu Depth\n");
        return;
    }
    if (!url)
    {
        printf("Invalid URL\n");
        return;
    }

    //copy the url to the urlman.name and the link_crawled is the number of how many time we crawled the web
    //and me made this step so we can keep track of the number of crawling and so we don't have duplication
    //and so we can control and add feutures
    strcpy(urlman[link_crawled].name, url);
    urlman[link_crawled].duplicated = false;

    //TO DO Later: deal with the problem of broken websites
    if (web_req(url) == 0)
    {
        return;
    }
    //store the web request in a variable
    char *html = web_req(url);
    if(!html)
    {
        printf("failed to make a request for this url: %s", url);
        return;
    }


    /*the htmlDocPtr is a html doc datatype so we made a variable named doc
    and the htmlReadMemory() function which will take the web_request and convert it into a html tree
    the first argument is the html string 2nd is the length 3rd and 4th idk why but 5th is for handling errors and ignore them*/
    htmlDocPtr doc = htmlReadMemory(html, strlen(html), NULL, NULL, HTML_PARSE_NOERROR | HTML_PARSE_NOWARNING); //
    if (!doc)
    {
        fprintf(stderr, "Failed to parse HTML.\n");//fprintf means to decide the type of the print and we have 3 types stderr stdout stdin
        return;
    }

    //the xmlXPathContextPtr is data type for the XPath conrtext and the function of it will convert from html tree to xpath context
    xmlXPathContextPtr content = xmlXPathNewContext(doc);
    if (!content)
    {
        fprintf(stderr,"Failed to create a xpath query\n");
        xmlFreeDoc(doc);
        return;
    }

    //the data type for pointing to an object and the xmlpathEvalExpression function is for reading the xpath and making
    //xpath qeuries and //a[@href] means that find every <a> tag that has href inside it from the 2nd atgument which is Xpath
    xmlXPathObjectPtr result = xmlXPathEvalExpression((xmlChar*)"//a[@href]", content);

    //if the webrequest is ok but either the result didn't occur or there's no hrefs print that
    if (!result || xmlXPathNodeSetIsEmpty(result->nodesetval))
    {
        printf("No links found for this url: %s\n", url);
        link_count++;
    }

    // this is an integer for the total links so we can make the loop perfect for indexing
    int total_links = result->nodesetval->nodeNr;
    for (int i = 0; i < total_links && link_count < links_wanted; i++)
    {
        //if the Depth ended or links number end the loop so we don't make any mistake for the counting
        if (link_count >= links_wanted || link_crawled >= Depth)
        {
            break;
        }

        //the node varaible will have that stores every <a> tags found
        xmlNodePtr node = result->nodesetval->nodeTab[i];

        //here we're taking using the xmlGetProp function which will take from the first argument every thing inside the href
        xmlChar *href = xmlGetProp(node, (xmlChar *)"href");

        //to make sure that nothing is duplicated and so we don't get into an infinite loop
        if(is_duplicate(href) == true)
        {
            xmlFree(href);
            continue;
        }

        //here to handle hrefs that don't start with http/https and combine them
        if (href && strncmp(href, "http", 4) != 0)
        {
            //if the href start from a-z, A-Z, or '.' take it and combine it
            if ((href[0]  >= 'a' && href[0] <= 'z')  || (href[0]  >= 'A' && href[0] <= 'Z') || href[0] == '.' )
            {
                xmlChar *href_updated = xmlBuildURI(href, (xmlChar *)url);  
                href = xmlStrdup(href_updated);
            }
            //if it's only 1 '/' also take it and combine it
            else if (href[0] == '/' && href[1] != '/' && strlen(href) > 2)
            {
                xmlChar *href_updated = xmlBuildURI(href, (xmlChar *)url);  
                href = xmlStrdup(href_updated);
            }
            //if it's only one '/' alone free it and continue
            else if (href[0] == '/' && href[1] == '\0')
            {
                xmlFree(href);
                continue;
            }
            //otherwise free and continue and inform the user that this were found but didn't got crawled
            else
            {

                printf("this link is not valid for parsing you can check it: %s %s %s\n", AC_BLUE, href, AC_NORMAL);
                xmlFree(href);
                continue;
            }
            //another duplicated statement so if it got processed with a new href it don't escape the duplication check
            if(is_duplicate(href) == true)
            {
                xmlFree(href);
                continue;
            }
        }

        // i also can add at the beginning of the function link_count = 0 if he wants to seperate links from other sublinks.
        //to make sure that the siblinks aren't duplicated
        for (int k = 0; k < link_count; k++)
        {
            if (strcmp(linkes[link_count].link_url , href) == 0)
            {
                if (linkes[link_count].link_found == true)
                {
                    continue;
                }
            }
        }

        //here if the process of href successeeded and the link is not found go and start the proccess
        if(href && linkes[link_count].link_found != true)
        {
            //store the hrefs into a varaibles so we can check them later
            strcpy(linkes[link_count].link_url, href);
            linkes[link_count].link_found = true;
            printf("%i- Found this sublink:%s %s %s|  From this origignal link:%s %s %s\n",link_count + 1, AC_GREEN , linkes[link_count].link_url, AC_NORMAL ,AC_RED, url, AC_NORMAL);
            //increase the count for the links so we can keep track
            link_count ++;
            //free the html for any memory leaks
            xmlFree(href);
            //another check
            if (link_count >= links_wanted)
            {
                break;
            }

        }
        //another check
        if (link_count < links_wanted && !href)
        {
            break;
        }
        //if mode ==2 it'll make the crawler inside the loop this means that the crawler will be single single
        if (Mode == 2)
        {
            //update the number of crawled links
            link_crawled ++;
            //check that it's not duplicated
            if (is_duplicate(linkes[link_crawled - 1].link_url) == false)
            {
                //this is optional i think
                urlman[link_crawled].duplicated = true;
                //make the recursion
                //note that it's -1 because we want to crawl the prevuos one because we adde the number of link_crawled
                //so we can store it at the new recursion
                parse_links(linkes[link_crawled - 1].link_url, links_wanted, Mode, Depth);
            }
        }
    }
    //here make the recursion outside the loop this will make the crawler as lists and more organized
    if (Mode == 1)
    {
        link_crawled ++;
        if (is_duplicate(linkes[link_crawled - 1].link_url) == false)
        {
            printf("new original link \n");
            parse_links(linkes[link_crawled - 1].link_url, links_wanted, Mode, Depth);
        }
    }
    //free every thing
    xmlXPathFreeObject(result);
    xmlXPathFreeContext(content);
    xmlFreeDoc(doc);
}



//duplicate, to check that the links aren't duplicated
bool is_duplicate(char *url)
{
    for (int i = 0; i < link_crawled; i++)
    {
        if (strcmp(urlman[i].name, url) == 0)
        {
            return true;
        }
    }
    return false;
}

