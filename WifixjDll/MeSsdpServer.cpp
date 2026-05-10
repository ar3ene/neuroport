#include "stdafx.h"
#include "MeSsdpServer.h"


CMeSsdpServer::CMeSsdpServer()
	: m_bListen2Connect(FALSE)
{
}


CMeSsdpServer::~CMeSsdpServer()
{
}


int CMeSsdpServer::listen2Connect()
{
	WSADATA wsaData;
	if (0 != WSAStartup(MAKEWORD(2, 2), &wsaData)) {
		TRACE("Failed. Error Code : %d", WSAGetLastError());
		return false;
	}

	SOCKET sockListen = socket(AF_INET, SOCK_DGRAM, 0);
	if (INVALID_SOCKET == sockListen) {
		TRACE("Could not create socket : %d", WSAGetLastError());
		return false;
	}

	struct sockaddr_in my_addr;            // my address information
	my_addr.sin_family = AF_INET;         // host byte order
	my_addr.sin_port = htons(MYPORT);     // short, network byte order
	my_addr.sin_addr.s_addr = INADDR_ANY; // automatically fill with my IP
	int nSzMyDrs = sizeof(my_addr);

	struct sockaddr_in their_addr;         // connector's address information  
	m_bListen2Connect = true;
	char rcvdbuff[400];
	while (m_bListen2Connect) {

		if (bind(sockListen, (struct sockaddr*)&my_addr, sizeof(my_addr)) < 0) {
			TRACE("Error in BINDING");
			continue;
		}

		TRACE("BINDING successfull ...");
		while (m_bListen2Connect) {
			TRACE("\nWaiting to receive ...");
			int nSzTheirAdr = sizeof(their_addr);

			//Receiving Text from Client     
			int Ret = recvfrom(sockListen, rcvdbuff, sizeof(rcvdbuff), 0, (struct sockaddr *)&their_addr, &nSzTheirAdr);
			if (Ret > 0) {
				rcvdbuff[Ret] = '\0';
				TRACE("\nReq:-\n%s", rcvdbuff);

				TRACE("\n\nReceived packet of length %i from %s:%d\n\n", Ret, inet_ntoa(their_addr.sin_addr), ntohs(their_addr.sin_port));
			} else {
				TRACE("Error in Receiving");
				continue;
			}

			Ret = sendto(sockListen, MeSsdpMsg, strlen(MeSsdpMsg), 0, (struct sockaddr*)&their_addr, sizeof(their_addr));
			if (Ret < 0) {
				TRACE("error in SENDTO() function");
			}
		}
	}
	closesocket(sockListen);
	WSACleanup();

	return true;
}


int CMeSsdpServer::bindlisten2()
{
	WSADATA wsaData;
	if (0 != WSAStartup(MAKEWORD(2, 2), &wsaData)) {
		TRACE("Failed. Error Code : %d", WSAGetLastError());
		return false;
	}

	SOCKET sock = socket(AF_INET, SOCK_STREAM, 0); //SOCK_STREAM  imply TCP
	if (INVALID_SOCKET == sock) {
		TRACE("Could not create socket : %d", WSAGetLastError());
		return false;
	}

	struct sockaddr_in server;
	ZeroMemory(&server, sizeof(sockaddr_in));
	server.sin_family = AF_INET;
	server.sin_addr.s_addr = INADDR_ANY;
	server.sin_port = htons(8888);	//Bind socket to port 8888 on localhost
	//Bind
	if (bind(sock, (struct sockaddr *)&server, sizeof(server)) == SOCKET_ERROR) {
		TRACE("Bind failed with error code : %d", WSAGetLastError());
	}
	//Listen to incoming connections
	listen(sock, 3); ////Accept and incoming connection
	TRACE("Waiting for incoming connections...\n");

	struct sockaddr_in  client;
	SOCKET new_socket = NULL;
	int c = sizeof(struct sockaddr_in);
	while (INVALID_SOCKET != (new_socket = accept(sock, (struct sockaddr *)&client, &c))) {
		TRACE("Connection accepted");
		//Reply to client
		char* message = "Hello Client , I have received your connection. But I have to go now, bye\n";
		send(new_socket, message, strlen(message), 0);
	}
	if (new_socket == INVALID_SOCKET) {
		TRACE("accept failed with error code : %d \n", WSAGetLastError());
	}
	//getchar();

	closesocket(sock);
	WSACleanup();

	return true;
}

