#ifndef PARSERHTTP_H
#define PARSERHTTP_H

#include "common.h"

typedef enum method
{
    GET,
    POST,
    UNKNOWN
}Method;

typedef struct parser_result
{
    char*     path;
    char*     httpVersion;
    Method    method;
}ParserResult;


ParserResult parserRequest(char*, size_t buffer_size, int flag);
void printHexDump(const unsigned char *buffer, size_t size);

#endif