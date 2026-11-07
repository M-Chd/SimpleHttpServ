#include "server.h"
#include "parser.h"

#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1

int main()
{
    SocketInfo result = init();

    if (!result.isInitClear)
        return EXIT_FAILURE;

    recieve(&result);

    parserRequest(result.readBuffer,result.bytesRecieved, DEBUGM);

    shutdownServer(&result);

    return EXIT_SUCCESS;
}