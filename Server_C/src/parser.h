#ifndef PARSER_H
#define PARSER_H

#include <stdlib.h>
#include <stdio.h>

#include "common.h"

typedef enum method
{
    GET,
    POST
}Method;

typedef struct parser_result
{
    char*     path;
    Method    method;
    int       errorCode;
}ParserResult;


ParserResult parserRequest(char*, size_t buffer_size, int flag);
void printHexDump(const unsigned char *buffer, size_t size);

#endif