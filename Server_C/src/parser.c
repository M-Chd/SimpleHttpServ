#include "parser.h"

ParserResult parserRequest(char* requestBuffer, size_t buffer_size, int flag)
{
    if (flag == 1) /* debug */
    {
        printf("----------------------------\n");
        printf("[PARSER DEBUG]: bytes recieved - %zu\n", buffer_size);
        printf("---\n");

        printHexDump(requestBuffer, buffer_size);

        printf("\n");
        printf("----------------------------\n");
    }

    /* Parse */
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