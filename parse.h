#ifndef PARSE_H
#define PARSE_H

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <libxml2/libxml/HTMLparser.h>
#include <libxml2/libxml/xpath.h>
#include <stdbool.h>
#include <libxml2/libxml/uri.h>
#include <libxml2/libxml/parser.h>


typedef struct{
    int count;
    xmlChar **urls;
}Hrefs;

Hrefs parseHtml(char*html);
bool normalizeHref(xmlChar **href, const char *base_url);
void freeHrefs(Hrefs *href);

#endif