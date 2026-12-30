#include "server.h"

SocketInfo init()
{
	SocketInfo sockInfo;
	sockInfo.clientSocket = INVALID_SOCKET;
	sockInfo.serverSocket = INVALID_SOCKET;
	sockInfo.isInitClear = false;

	WSADATA wsaData;
	int iResult;
	struct addrinfo* result = NULL, hints;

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

int recieve(SocketInfo* sockInfo)
{
	int result;

	SOCKET clientSocket;
	clientSocket = INVALID_SOCKET;

	clientSocket = accept(sockInfo->serverSocket, NULL, NULL);
	if (clientSocket == INVALID_SOCKET)
	{
		printf("accept failed: %d\n", WSAGetLastError());
		closesocket(sockInfo->serverSocket);
		WSACleanup();
		return -1;
	}
	sockInfo->clientSocket = clientSocket;

	closesocket(sockInfo->serverSocket);

	size_t total = 0;
	while (total < BUFFER_SIZE - 1)
	{
        result = recv(sockInfo->clientSocket, sockInfo->readBuffer + total,
                      (int)(BUFFER_SIZE - 1 - total), 0);
        if (result <= 0)
            return -1;
        total += result;
        sockInfo->readBuffer[total] = '\0';
        if (strstr(sockInfo->readBuffer, "\r\n\r\n"))
            break;
	}
	sockInfo->bytesRecieved = total;

	return 0;
}

void shutdownServer(SocketInfo* sockInfo)
{
	int result;

	result = shutdown(sockInfo->clientSocket, SD_SEND);
	if (result == SOCKET_ERROR)
	{
		printf("shutdown failed: %d\n", WSAGetLastError());
		sockInfo->clientSocket = INVALID_SOCKET;
		sockInfo->serverSocket = INVALID_SOCKET;
		WSACleanup();
		return;
	}

	closesocket(sockInfo->clientSocket);
	WSACleanup();
}

int sendAll(SOCKET socket, const char* buffer, size_t size)
{
	size_t totalSent = 0;

	while (totalSent < size)
	{
		int result = send(
			socket,
			buffer + totalSent,
			(int)(size - totalSent),
			0
		);

		if (result == SOCKET_ERROR)
		{
			printf("[ERROR] send failed: %d\n", WSAGetLastError());
			return -1;
		}

		if (result == 0)
			return -1;

		totalSent += result;
	}

	return 0;
}

int sendResponse(SOCKET socket, HttpResponse *response)
{
	if (!response || !response->headerBuffer)
		return -1;

	if (sendAll(socket, response->headerBuffer, response->headerSize) != 0)
		return -1;

	if (response->bodySize > 0)
	{
		if (!response->body)
			return -1;

		if (sendAll(socket, response->body, response->bodySize) != 0)
			return -1;
	}

	return 0;
}
