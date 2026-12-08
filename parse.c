// Libraries
#include "parse.h"
#include <stdio.h>
#include <string.h>
#include <libxml2/libxml/HTMLparser.h>
#include <libxml2/libxml/xpath.h>
#include <stdbool.h>
#include <libxml2/libxml/uri.h>
#include <libxml2/libxml/parser.h>




Hrefs parseHtml(char*html){

    Hrefs hrefs = {0};
    if(!html)
        return hrefs;

    /*
    * The htmlDocPtr is a html doc datatype so we made a variable named doc
    * and the htmlReadMemory() function which will take the web_request and convert it into a html tree
    * You Should call xmlFreeDoc() on the htmlDocPtr when retreiving it from htmlReadMemory() call.
    */
    htmlDocPtr doc = htmlReadMemory(html, strlen(html), NULL, NULL, HTML_PARSE_NOERROR | HTML_PARSE_NOWARNING); 
    if (!doc)
    {
        fprintf(stderr, "Failed to parse HTML.\n");
        return hrefs;
    }


    /*
    * The xmlXPathContextPtr is data type for the XPath conrtext.
    * And the function of it will convert from html tree to xpath context.
    * We Need this so we can apply XPath Search Query agains it.
    * You Should call xmlXPathFreeContext() on xmlXPathContextPtr returned from xmlXPathNewContext() call.
    */
    xmlXPathContextPtr query_context = xmlXPathNewContext(doc);
    if (!query_context)
    {
        fprintf(stderr,"Failed to create xpath query\n");
        xmlFreeDoc(doc);
        return hrefs;
    }

    /*
    * This Will run An XPath Query on an XPathXContext Object.
    * It'll Return XPathObject which contains the nessearry data you need (represented as nodes).
    * You Should call xmlXPathFreeObject(result) on any XPathObject Returned By xmlXPathEvalExpression() call.
    */
    xmlXPathObjectPtr result = xmlXPathEvalExpression((xmlChar*)"//a[@href]", query_context);
    if(!result || xmlXPathNodeSetIsEmpty(result->nodesetval)){
        xmlXPathFreeObject(result);
        xmlXPathFreeContext(query_context);
        xmlFreeDoc(doc);
        return hrefs;
    }

    /*
    * Parse those result and store them in a custom Struct so we can Free other variable since they're connected.
    */
    int total = result->nodesetval->nodeNr;
    hrefs.urls = malloc(total * sizeof(xmlChar *));
    if(!hrefs.urls){
        xmlXPathFreeObject(result);
        xmlXPathFreeContext(query_context);
        xmlFreeDoc(doc);
        return hrefs;
    }

    for(int i =0; i < total; i++){
        xmlChar *href = xmlGetProp(result->nodesetval->nodeTab[i], (xmlChar *)"href");
        if(href){
            hrefs.urls[hrefs.count++] = href;
        }
    }

    xmlXPathFreeObject(result);
    xmlXPathFreeContext(query_context);
    xmlFreeDoc(doc);
    return hrefs;
}


bool normalizeHref(xmlChar **href, const char *base_url)
{
    if (!href || !*href || !base_url)
        return false;

    xmlChar *resolved = xmlBuildURI(*href, (const xmlChar *)base_url);
    if (!resolved)
        return false;                                                                   
                                                                                        
    // Only accept http:// or https:// URLs
    if (xmlStrncmp(resolved, (const xmlChar *)"http://", 7) != 0 &&
        xmlStrncmp(resolved, (const xmlChar *)"https://", 8) != 0)
    {
        xmlFree(resolved);
        return false;
    }

    xmlFree(*href);
    *href = resolved;
    return true;
}


void freeHrefs(Hrefs *href){
    for(int i =0; i < href->count; i++){
        xmlFree(href->urls[i]);
    }
    free(href->urls);
}


