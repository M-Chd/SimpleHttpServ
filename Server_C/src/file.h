#ifndef FILE_H
#define FILE_H

#include "common.h"

typedef struct HttpResponse
{
    int statusCode;
    const char* statusText;
    const char* contentType;
    size_t contentLength;
} HttpResponse;

char* openFileFromRequest(const char* path);
char* buildHttpHeader(char *content, int errorCode);

#endif