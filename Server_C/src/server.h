#ifndef SERVER_H
#define SERVER_H

#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>

#include "common.h"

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
SocketInfo 	recieve(SocketInfo*);
void 		shutdownServer(SocketInfo*);

#endif /* SERVER_H */