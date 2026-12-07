#ifndef PARSE_H
#define PARSE_H

#include "web.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <libxml2/libxml/HTMLparser.h>
#include <libxml2/libxml/xpath.h>
#include <stdbool.h>
#include <libxml2/libxml/uri.h>
#include <libxml2/libxml/parser.h>


typedef struct
{
    char name[2048];
    bool duplicated;
}urltmp;

typedef struct
{
    char link_url[2048];
    bool link_found;
} Links;

typedef struct{
    int count;
    xmlChar **urls;
}Hrefs;


Hrefs parse_html(char*html);

#endif