#ifndef SERVER_H
#define SERVER_H

#include "common.h"
#include "file.h"

#ifdef _WIN32

#include <WinSock2.h>
#include <WS2tcpip.h>

#pragma comment(lib, "Ws2_32.lib")

typedef struct socket_info
{
	SOCKET		clientSocket;
	SOCKET		serverSocket;
	char 		readBuffer[BUFFER_SIZE];
	size_t		bufferSize;
	size_t		bytesRecieved;
	bool		isInitClear;
}SocketInfo;

#else

#include <socket.h>

#endif

#define DEFAULT_PORT "8080"

SocketInfo 	init();
int 		recieve(SocketInfo*);
void 		shutdownServer(SocketInfo*);
int			sendResponse(SOCKET client,HttpResponse*);
int 		sendAll(SOCKET, const char*, size_t);

#endif /* SERVER_H */
