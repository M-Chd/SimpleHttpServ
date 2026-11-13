#include "server.h"
#include "parser.h"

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

    if (!result.isInitClear)
        return EXIT_FAILURE;

    recieve(&result);

    parserRequest(result.readBuffer,result.bytesRecieved, flag);

    shutdownServer(&result);

    return EXIT_SUCCESS;
}