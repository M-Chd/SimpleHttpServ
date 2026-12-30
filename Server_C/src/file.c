#include "file.h"
#include <stdio.h>

FileResponse openFileFromRequest(const char* path)
{
    FileResponse result = {0};
    result.fileName = NULL;
    result.stream = NULL;
    static char newPath[512];

    if (strstr(path, ".."))
    {
        result.stream = fopen("./templates/404.html", "rb");
        result.status_code = 404;
        return result;
    }

    /*Open file*/
    if (strcmp(path,"/") == 0)
    {
        printf("Opening file...\n");
        result.stream = fopen("./templates/index.html","rb");

        if (!result.stream)
        {
            printf("[ERROR] File dont exist...\n");
            fclose(result.stream);
            result.status_code = 404;
            return result;
        }
        result.fileName = "./templates/index.html";
    }
    else
    {
        snprintf(newPath, sizeof(newPath), "./templates%s",path);
        result.fileName = newPath;

        printf("Opening: %s\n", result.fileName);
        result.stream = fopen(newPath, "rb");
        if (!result.stream)
        {
            printf("Error, cant open the file\n");
            fclose(result.stream);
            result.status_code = 404;
            return result;
        }
    }

    result.status_code = 200;
    return result;
}

char* readFile(FileResponse* result)
{
    if(!result->stream) return NULL;

    /*Allocate for the header*/
    fseek(result->stream,0,SEEK_END);
    size_t fileSize = ftell(result->stream);
    rewind(result->stream);

    char* content = malloc(fileSize + 1);
    if (!content)
    {
        printf("[ERROR] Failed memory allocation...\n");
        return NULL;
    }

    result->bytesRead = fread(content,1,fileSize,result->stream);
    content[result->bytesRead] = '\0';

    fclose(result->stream);
    return content;
}

HttpResponse buildHttpResponse(FileResponse *response, char *content)
{
    HttpResponse error = {0};

    if (!response || !content)
    {
        printf("[ERROR] Invalid response or content...\n");
        free(content);
        return error;
    }

    Http_header header = {
        .statusCode = response->status_code,
        .contentType = "text/html",
        .contentLength = response->bytesRead
    };

    switch (response->status_code)
    {
    case 200:
        header.statusText = "OK";
        break;

    case 404:
        header.statusText = "Not Found";
        break;

    case 500:
        header.statusText = "Internal Server Error";
        break;

    default:
        printf("[ERROR] Unknown HTTP status code...\n");
        free(content);
        return error;
    }

    // Calculate the required header size
    int requiredSize = snprintf(
        NULL,
        0,
        "HTTP/1.1 %d %s\r\n"
        "Content-Type: %s\r\n"
        "Content-Length: %zu\r\n"
        "\r\n",
        header.statusCode,
        header.statusText,
        header.contentType,
        header.contentLength);

    if (requiredSize < 0)
    {
        printf("[ERROR] Failed to calculate header size...\n");
        free(content);
        return error;
    }

    // Allocate memory for the header
    char *headerBuffer = malloc((size_t)requiredSize + 1);

    if (!headerBuffer)
    {
        printf("[ERROR] Header allocation failed...\n");
        free(content);
        return error;
    }

    // Build the header
    int headerSize = snprintf(
        headerBuffer,
        (size_t)requiredSize + 1,
        "HTTP/1.1 %d %s\r\n"
        "Content-Type: %s\r\n"
        "Content-Length: %zu\r\n"
        "\r\n",
        header.statusCode,
        header.statusText,
        header.contentType,
        header.contentLength);

    if (headerSize != requiredSize)
    {
        printf("[ERROR] Failed to build HTTP header...\n");
        free(headerBuffer);
        free(content);
        return error;
    }

    HttpResponse result = {
        .header = header,
        .headerBuffer = headerBuffer,
        .headerSize = (size_t)headerSize,
        .body = content,
        .bodySize = response->bytesRead};

    return result;
}

void freeHttpResponse(HttpResponse *response)
{
    if (!response)
        return;

    free(response->body);
    free(response->headerBuffer);

    response->body = NULL;
    response->headerBuffer = NULL;

    response->bodySize = 0;
    response->headerSize = 0;
}
