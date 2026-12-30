#include "parserHttp.h"

ParserResult parserRequest(char* requestBuffer, size_t buffer_size, int flag)
{
    /* debug */
    if (flag == 1)
    {
        printf("----------------------------\n");
        printf("[PARSER DEBUG]: bytes recieved - %zu\n", buffer_size);
        printf("---\n");

        printHexDump((const unsigned char*)requestBuffer, buffer_size);

        printf("\n");
        printf("----------------------------\n");
    }

    /* Parse */
    char* tok = strtok(requestBuffer, " \r\n\r\n");
    ParserResult result;

    /* Get basics info on HTTP request */
    if (strcmp(tok, "GET") == 0)
    {
        result.method = GET;
    }
    else if (strcmp(tok, "POST") == 0)
    {
        result.method = POST;
    }
    else
        result.method = UNKNOWN;

    tok = strtok(NULL, " \r\n\r\n");
    result.path = (char*)tok;

    tok = strtok(NULL, " \r\n\r\n");
    result.httpVersion = (char*)tok;

    printf("Path: %s\n",result.path);
    printf("HttpVersion: %s\n", result.httpVersion);

    return result;
}

void printHexDump(const unsigned char *buffer, size_t size)
{
    printf("OFFSET   HEX                                              ASCII\n");
    printf("-------------------------------------------------------------------\n");

    for (size_t i = 0; i < size; i += 16)
    {
        printf("%06zX   ", i);

        for (size_t j = 0; j < 16; j++)
        {
            if (i + j < size)
                printf("%02X ", buffer[i + j]);
            else
                printf("   ");
        }

        printf(" ");

        for (size_t j = 0; j < 16 && i + j < size; j++)
        {
            unsigned char c = buffer[i + j];
            printf("%c", (c >= 32 && c <= 126) ? c : '.');
        }

        printf("\n");
    }
}