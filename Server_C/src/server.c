#include "server.h"

SocketInfo init()
{
	SocketInfo sockInfo;
	sockInfo.clientSocket = INVALID_SOCKET;
	sockInfo.serverSocket = INVALID_SOCKET;
	sockInfo.isInitClear = false;

	WSADATA wsaData;
	int iResult;
	struct addrinfo* result = NULL, *ptr = NULL, hints;

	iResult = WSAStartup(MAKEWORD(2,2), &wsaData);
	if (iResult != 0)
	{
		printf("WSAStartup failed: %d\n", iResult);
		return sockInfo;
	}

	ZeroMemory(&hints, sizeof(hints));
	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_protocol = IPPROTO_TCP;
	hints.ai_flags = AI_PASSIVE;

	iResult = getaddrinfo(NULL, DEFAULT_PORT, &hints, &result);
	if (iResult != 0)
	{
		printf("getaddrinfo failed: %d\n", iResult);
		WSACleanup();
		return sockInfo;
	}

	SOCKET sock = INVALID_SOCKET;
	sock = socket(result->ai_family, result->ai_socktype, result->ai_protocol);
	if (sock == INVALID_SOCKET)
	{
		printf("Error at socket(): %d\n", WSAGetLastError());
		freeaddrinfo(result);
		WSACleanup();
		return sockInfo;
	}
	sockInfo.serverSocket = sock;

	iResult = bind(sock, result->ai_addr, (int)result->ai_addrlen);
	if (iResult == SOCKET_ERROR)
	{
		printf("bind failed with error: %d\n", WSAGetLastError());
		freeaddrinfo(result);
		closesocket(sock);
		WSACleanup();
		sockInfo.serverSocket = INVALID_SOCKET;
		return sockInfo;
	}
	freeaddrinfo(result);

	if (listen(sock, SOMAXCONN) == SOCKET_ERROR)
	{
		printf("Listen failed with error: %d\n", WSAGetLastError());
		closesocket(sock);
		WSACleanup();
		sockInfo.serverSocket = INVALID_SOCKET;
		return sockInfo;
	}

	sockInfo.isInitClear = true;

	return sockInfo;
}

SocketInfo recieve(SocketInfo* sockInfo)
{
	char recvBuff[BUFFER_SIZE];
	int result, sendResult;
	int recvBuffLen = BUFFER_SIZE;

	SOCKET clientSocket;
	clientSocket = INVALID_SOCKET;

	clientSocket = accept(sockInfo->serverSocket, NULL, NULL);
	if (clientSocket == INVALID_SOCKET)
	{
		printf("accept failed: %d\n", WSAGetLastError());
		closesocket(sockInfo->serverSocket);
		WSACleanup();
		return *sockInfo;
	}
	sockInfo->clientSocket = clientSocket;

	closesocket(sockInfo->serverSocket);

	do {
		result = recv(sockInfo->clientSocket, recvBuff, recvBuffLen, 0);
		if (result > 0)
		{
			printf("Bytes received: %d\n", result);

			sendResult = send(sockInfo->clientSocket, recvBuff, result, 0);
			if (sendResult == SOCKET_ERROR)
			{
				printf("send failed: %d\n", WSAGetLastError());
				closesocket(sockInfo->clientSocket);
				WSACleanup();
				sockInfo->clientSocket = INVALID_SOCKET;
				return *sockInfo;
			}
			printf("Bytes sent: %d\n", sendResult);
			printf("----------Data recieved--------------\n");
			fwrite(recvBuff, 1, result, stdout);
			printf("-------------------------------------\n");
			
			sockInfo->bufferSize = sizeof(recvBuff);
			sockInfo->bytesRecieved = sendResult;
			memcpy(sockInfo->readBuffer, recvBuff, sizeof(sockInfo->readBuffer));

		} else if (result == 0)
		{
			printf("Connection closing... \n");
		} else
		{
			printf("recv failed: %d\n", WSAGetLastError());
			closesocket(sockInfo->clientSocket);
			WSACleanup();
			sockInfo->clientSocket = INVALID_SOCKET;
			return *sockInfo;
		}
	} while (result > 0);

	return *sockInfo;
}

void shutdownServer(SocketInfo* sockInfo)
{
	int result;
	
	result = shutdown(sockInfo->clientSocket, SD_SEND);
	if (result == SOCKET_ERROR)
	{
		printf("shutdown failed: %d\n", WSAGetLastError());
		closesocket(sockInfo->clientSocket);
		sockInfo->serverSocket = INVALID_SOCKET;
		WSACleanup();
		return;
	}

	closesocket(sockInfo->clientSocket);
	WSACleanup();
}