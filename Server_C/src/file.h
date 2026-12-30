#ifndef FILE_H
#define FILE_H

#include "common.h"

#define HTTP_HEADER_SIZE 512


typedef struct
{
    int         statusCode;
    const char *statusText;
    const char *contentType;
    size_t      contentLength;
} Http_header;


typedef struct HttpResponse
{
    Http_header header;
    char*       headerBuffer;
    size_t      headerSize;
    char*       body;
    size_t      bodySize;
} HttpResponse;

typedef struct FileResponse
{   
    FILE*   stream;
    size_t  bytesRead;
    char*   fileName;
    short   status_code;
} FileResponse;

FileResponse    openFileFromRequest(const char* path);
char*           readFile(FileResponse*);
HttpResponse    buildHttpResponse(FileResponse*,char*);
void            freeHttpResponse(HttpResponse*);

#endif