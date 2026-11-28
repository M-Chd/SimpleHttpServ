#include "server.h"
#include "parserHttp.h"
#include "file.h"

#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1

int main(int argc, char** argv)
{
    int flag = NODEBUGM;

    if (argc > 2)
    {
        printf("Error, to much options. Use -d for debug mode\n");
        return EXIT_FAILURE;
    }
    if (argc == 2)
    {
        if (strcmp(argv[1],"-d") == 0)
        {
            flag = DEBUGM;
        }
        else
        {
            printf("Error, wrong option. Use -d for debug mode\n");
            return EXIT_FAILURE;
        }
    }

    SocketInfo result = init();
    ParserResult parserResult;
    parserResult.path = NULL;
    parserResult.httpVersion = NULL;
    parserResult.method = UNKNOWN;

    if (!result.isInitClear)
        return EXIT_FAILURE;

    if (recieve(&result) < 0)
    {
        printf("Recieve failed...\n");
        return EXIT_FAILURE;
    }

    parserResult = parserRequest(result.readBuffer,result.bytesRecieved, flag);

    openFileFromRequest(parserResult.path);

    shutdownServer(&result);

    return EXIT_SUCCESS;
}