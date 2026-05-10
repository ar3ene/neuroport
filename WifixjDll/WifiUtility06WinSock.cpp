#include "stdafx.h"
#include "WifiUtility06WinSock.h"
#include <Mq.h>


UINT meHandConnect(LPVOID pParam)
{
	//Get the socket descriptor
	int sock = *(int*)pParam;
	int read_size;
	char *message, client_message[2000];

	//Send some messages to the client
	message = "Greetings! I am your connection handler\n";
	send(sock, message, strlen(message), 0);

	message = "Now type something and i shall repeat what you type \n";
	send(sock, message, strlen(message), 0);

	//Receive a message from client
	while ((read_size = recv(sock, client_message, 2000, 0)) > 0) {
		//Send the message back to client
		send(sock, client_message, strlen(client_message), 0);
	}

	if (read_size == 0) {
		puts("Client disconnected");
		fflush(stdout);
	} else if (read_size == -1) {
		perror("recv failed");
	}

	//Free the socket pointer
	closesocket(sock);
	free(pParam);// socket_desc);

	return 0;
}


CWifiUtility06WinSock::CWifiUtility06WinSock()
{
}


CWifiUtility06WinSock::~CWifiUtility06WinSock()
{
}


int CWifiUtility06WinSock::testWinsock(CStringA sNodeName, CStringA sServiceName)
{
	WSADATA wsaData;
	int iResult;

	// Initialize Winsock
	iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (iResult != 0) {
		TRACE("WSAStartup failed: %d\n", iResult);
		return 1;
	}


	//declare an addrinfo
	struct addrinfo *result = NULL, *ptr = NULL, hints;

	ZeroMemory(&hints, sizeof(hints));
	hints.ai_family = AF_UNSPEC;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_protocol = IPPROTO_TCP;

	//getaddrinfo
	// Resolve the server address and port
	//iResult = getaddrinfo(argv[1], DEFAULT_PORT, &hints, &result);
	iResult = getaddrinfo(sNodeName, DEFAULT_PORT, &hints, &result);
	if (iResult != 0) {
		TRACE("getaddrinfo failed: %d\n", iResult);
		WSACleanup();
		return 1;
	}

	//create and call docket;
	SOCKET ConnectSocket = INVALID_SOCKET;
	// Attempt to connect to the first address returned by  the call to getaddrinfo
	ptr = result;
	// Create a SOCKET for connecting to server
	ConnectSocket = socket(ptr->ai_family, ptr->ai_socktype, ptr->ai_protocol);
	if (ConnectSocket == INVALID_SOCKET) {
		TRACE("Error at socket(): %ld\n", WSAGetLastError());
		freeaddrinfo(result);
		WSACleanup();
		return 1;
	}

	// Connect to server.
	iResult = connect(ConnectSocket, ptr->ai_addr, (int)ptr->ai_addrlen);
	if (iResult == SOCKET_ERROR) {
		closesocket(ConnectSocket);
		ConnectSocket = INVALID_SOCKET;
	}


	int recvbuflen = WIFI_DEFAULT_BUFLEN;

	const char *sendbuf = "this is a test";
	char recvbuf[WIFI_DEFAULT_BUFLEN];


	// Send an initial buffer
	iResult = send(ConnectSocket, sendbuf, (int)strlen(sendbuf), 0);
	if (iResult == SOCKET_ERROR) {
		TRACE("send failed: %d\n", WSAGetLastError());
		closesocket(ConnectSocket);
		WSACleanup();
		return 1;
	}

	TRACE("Bytes Sent: %ld\n", iResult);

	// shutdown the connection for sending since no more data will be sent
	// the client can still use the ConnectSocket for receiving data
	iResult = shutdown(ConnectSocket, SD_SEND);
	if (iResult == SOCKET_ERROR) {
		TRACE("shutdown failed: %d\n", WSAGetLastError());
		closesocket(ConnectSocket);
		WSACleanup();
		return 1;
	}

	// Receive data until the server closes the connection
	do {
		iResult = recv(ConnectSocket, recvbuf, recvbuflen, 0);
		if (iResult > 0)
			TRACE("Bytes received: %d\n", iResult);
		else if (iResult == 0)
			TRACE("Connection closed\n");
		else
			TRACE("recv failed: %d\n", WSAGetLastError());
	} while (iResult > 0);

	return TRUE;
}


int CWifiUtility06WinSock::winsock2()
{
	WSADATA wsaData;
	int iResult;
	iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (iResult != 0) {
		TRACE("WSAStartup failed: %d\n", iResult);
		return 1;
	}


	struct addrinfo *result = NULL, *ptr = NULL, hints;

	ZeroMemory(&hints, sizeof(hints));
	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_protocol = IPPROTO_TCP;
	hints.ai_flags = AI_PASSIVE;

	// Resolve the local address and port to be used by the server
	iResult = getaddrinfo(NULL, DEFAULT_PORT, &hints, &result);
	if (iResult != 0) {
		TRACE("getaddrinfo failed: %d\n", iResult);
		WSACleanup();
		return 1;
	}

	WSACleanup();

	return 0;
}


int CWifiUtility06WinSock::sock3(CStringA sNodeName, CStringA sServiceName)
{
	//-----------------------------------------
	// Declare and initialize variables
	WSADATA wsaData;
	int iResult;
	INT iRetval;

	DWORD dwRetval;

	int i = 1;

	struct addrinfo *result = NULL;
	struct addrinfo *ptr = NULL;
	struct addrinfo hints;

	struct sockaddr_in  *sockaddr_ipv4;
	//    struct sockaddr_in6 *sockaddr_ipv6;
	LPSOCKADDR sockaddr_ip;

	TCHAR ipstringbuffer[46];
	DWORD ipbufferlength = 46;

	// Validate the parameters
	if (sNodeName.IsEmpty()) {
		TRACE("usage: %s <hostname> <servicename>\n", sNodeName);// argv[0]);
		TRACE("getaddrinfo provides protocol-independent translation\n");
		TRACE("   from an ANSI host name to an IP address\n");
		//TRACE("%s example usage\n", argv[0]);
		//TRACE("   %s www.contoso.com 0\n", argv[0]);
		return 1;
	}

	// Initialize Winsock
	iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (iResult != 0) {
		TRACE("WSAStartup failed: %d\n", iResult);
		return 1;
	}

	//--------------------------------
	// Setup the hints address info structure
	// which is passed to the getaddrinfo() function
	ZeroMemory(&hints, sizeof(hints));
	hints.ai_family = AF_UNSPEC;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_protocol = IPPROTO_TCP;

	TRACE("Calling getaddrinfo with following parameters:\n");
	//TRACE("\tnodename = %s\n", argv[1]);
	//TRACE("\tservname (or port) = %s\n\n", argv[2]);

	//--------------------------------
	// Call getaddrinfo(). If the call succeeds,
	// the result variable will hold a linked list
	// of addrinfo structures containing response
	// information
	dwRetval = getaddrinfo(sNodeName, sServiceName, &hints, &result); // argv[1], argv[2], &hints, &result);
	if (dwRetval != 0) {
		TRACE("getaddrinfo failed with error: %d\n", dwRetval);
		WSACleanup();
		return 1;
	}

	TRACE("getaddrinfo returned success\n");

	// Retrieve each address and print out the hex bytes
	for (ptr = result; ptr != NULL; ptr = ptr->ai_next) {

		TRACE("getaddrinfo response %d\n", i++);
		TRACE("\tFlags: 0x%x\n", ptr->ai_flags);
		TRACE("\tFamily: ");
		char str1[INET_ADDRSTRLEN];

		switch (ptr->ai_family) {
			case AF_UNSPEC:
				TRACE("Unspecified\n");
				break;
			case AF_INET:
				TRACE("AF_INET (IPv4)\n");
				sockaddr_ipv4 = (struct sockaddr_in *) ptr->ai_addr;
				//TRACE("\tIPv4 address %s\n", inet_ntoa(sockaddr_ipv4->sin_addr));
				TRACE("\tIPv4 address %s\n", inet_ntop(AF_INET, &sockaddr_ipv4->sin_addr, str1, INET_ADDRSTRLEN));
				break;
			case AF_INET6:
				TRACE("AF_INET6 (IPv6)\n");
				// the InetNtop function is available on Windows Vista and later
				// sockaddr_ipv6 = (struct sockaddr_in6 *) ptr->ai_addr;
				// TRACE("\tIPv6 address %s\n",
				//    InetNtop(AF_INET6, &sockaddr_ipv6->sin6_addr, ipstringbuffer, 46) );

				// We use WSAAddressToString since it is supported on Windows XP and later
				sockaddr_ip = (LPSOCKADDR)ptr->ai_addr;
				// The buffer length is changed by each call to WSAAddresstoString
				// So we need to set it for each iteration through the loop for safety
				ipbufferlength = 46;
				iRetval = WSAAddressToString(sockaddr_ip, (DWORD)ptr->ai_addrlen, NULL,
											 ipstringbuffer, &ipbufferlength);
				if (iRetval)
					TRACE("WSAAddressToString failed with %u\n", WSAGetLastError());
				else
					TRACE("\tIPv6 address %s\n", ipstringbuffer);
				break;
			case AF_NETBIOS:
				TRACE("AF_NETBIOS (NetBIOS)\n");
				break;
			default:
				TRACE("Other %ld\n", ptr->ai_family);
				break;
		}

		TRACE("\tSocket type: ");
		switch (ptr->ai_socktype) {
			case 0:
				TRACE("Unspecified\n");
				break;
			case SOCK_STREAM:
				TRACE("SOCK_STREAM (stream)\n");
				break;
			case SOCK_DGRAM:
				TRACE("SOCK_DGRAM (datagram) \n");
				break;
			case SOCK_RAW:
				TRACE("SOCK_RAW (raw) \n");
				break;
			case SOCK_RDM:
				TRACE("SOCK_RDM (reliable message datagram)\n");
				break;
			case SOCK_SEQPACKET:
				TRACE("SOCK_SEQPACKET (pseudo-stream packet)\n");
				break;
			default:
				TRACE("Other %ld\n", ptr->ai_socktype);
				break;
		}

		TRACE("\tProtocol: ");
		switch (ptr->ai_protocol) {
			case 0:
				TRACE("Unspecified\n");
				break;
			case IPPROTO_TCP:
				TRACE("IPPROTO_TCP (TCP)\n");
				break;
			case IPPROTO_UDP:
				TRACE("IPPROTO_UDP (UDP) \n");
				break;
			default:
				TRACE("Other %ld\n", ptr->ai_protocol);
				break;
		}
		TRACE("\tLength of this sockaddr: %d\n", ptr->ai_addrlen);
		TRACE("\tCanonical name: %s\n", ptr->ai_canonname);
	}

	freeaddrinfo(result);
	WSACleanup();


	return true;
}


int CWifiUtility06WinSock::socktest4()
{
	int sock, rv, numbytes;
	char buffer[MAXBUFLEN];
	struct addrinfo hints, *servinfo, *p;

	memset(&hints, 0, sizeof(hints));
	hints.ai_family = AF_UNSPEC;
	hints.ai_socktype = SOCK_DGRAM;

	rv = getaddrinfo(NULL, SER_PORT, &hints, &servinfo);
	if (rv != 0) {
		fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(rv));
		exit(1);
	}

	// Printing IP, should provide same result
	for (p = servinfo; p != NULL; p = p->ai_next) {
		char str1[INET_ADDRSTRLEN];
		inet_ntop(AF_INET, &p->ai_addr, str1, INET_ADDRSTRLEN);	 //==ntop:160.80.142.0
		TRACE("ntop:%s\n", str1);
		//		TRACE("inet_ntoa:%s \n", inet_ntoa(((struct sockaddr_in *)p->ai_addr)->sin_addr));
		TRACE("\n");

		TRACE("me ntop:%s \n", CStringA(str1));
	}

	return true;
}


int CWifiUtility06WinSock::sock5(CStringA sNodeName)
{


	//-----------------------------------------
	// Declare and initialize variables
	WSADATA wsaData;
	int iResult;

	DWORD dwRetval;

	int i = 1;

	struct addrinfo *result = NULL;
	struct addrinfo *ptr = NULL;
	struct addrinfo hints;


	// Validate the parameters
	if (sNodeName.IsEmpty()) {
		TRACE("usage: %s <IP Address String>\n", sNodeName);
		TRACE("  getaddrinfo determines the IP binary network address\n");
		TRACE("       %s 207.46.197.32\n", sNodeName);  /* www.contoso.com */
		return 1;
	}
	// Initialize Winsock
	iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (iResult != 0) {
		TRACE("WSAStartup failed: %d\n", iResult);
		return 1;
	}

	//--------------------------------
	// Setup the hints address info structure
	// which is passed to the getaddrinfo() function
	ZeroMemory(&hints, sizeof(hints));
	hints.ai_flags = AI_NUMERICHOST;
	hints.ai_family = AF_UNSPEC;
	//    hints.ai_socktype = SOCK_STREAM;
	//    hints.ai_protocol = IPPROTO_TCP;


	//--------------------------------
	// Call getaddrinfo(). If the call succeeds,
	// the result variable will hold a linked list
	// of addrinfo structures containing response
	// information
	dwRetval = getaddrinfo(sNodeName, NULL, &hints, &result);
	if (dwRetval != 0) {
		TRACE("getaddrinfo failed with error: %d\n", dwRetval);
		WSACleanup();
		return 1;
	}

	TRACE("getaddrinfo returned success\n");

	// Retrieve each address and print out the hex bytes
	for (ptr = result; ptr != NULL; ptr = ptr->ai_next) {

		TRACE("getaddrinfo response %d\n", i++);
		TRACE("\tFlags: 0x%x\n", ptr->ai_flags);
		TRACE("\tFamily: ");
		switch (ptr->ai_family) {
			case AF_UNSPEC:
				TRACE("Unspecified\n");
				break;
			case AF_INET:
				TRACE("AF_INET (IPv4)\n");
				break;
			case AF_INET6:
				TRACE("AF_INET6 (IPv6)\n");
				break;
			case AF_NETBIOS:
				TRACE("AF_NETBIOS (NetBIOS)\n");
				break;
			default:
				TRACE("Other %ld\n", ptr->ai_family);
				break;
		}
		TRACE("\tSocket type: ");
		switch (ptr->ai_socktype) {
			case 0:
				TRACE("Unspecified\n");
				break;
			case SOCK_STREAM:
				TRACE("SOCK_STREAM (stream)\n");
				break;
			case SOCK_DGRAM:
				TRACE("SOCK_DGRAM (datagram) \n");
				break;
			case SOCK_RAW:
				TRACE("SOCK_RAW (raw) \n");
				break;
			case SOCK_RDM:
				TRACE("SOCK_RDM (reliable message datagram)\n");
				break;
			case SOCK_SEQPACKET:
				TRACE("SOCK_SEQPACKET (pseudo-stream packet)\n");
				break;
			default:
				TRACE("Other %ld\n", ptr->ai_socktype);
				break;
		}
		TRACE("\tProtocol: ");
		switch (ptr->ai_protocol) {
			case 0:
				TRACE("Unspecified\n");
				break;
			case IPPROTO_TCP:
				TRACE("IPPROTO_TCP (TCP)\n");
				break;
			case IPPROTO_UDP:
				TRACE("IPPROTO_UDP (UDP) \n");
				break;
			default:
				TRACE("Other %ld\n", ptr->ai_protocol);
				break;
		}
		TRACE("\tLength of this sockaddr: %d\n", ptr->ai_addrlen);
		TRACE("\tCanonical name: %s\n", ptr->ai_canonname);
	}

	freeaddrinfo(result);
	WSACleanup();

	return 0;
}


int CWifiUtility06WinSock::connect2wifi(CStringA sServerName)
{
	WSAData wsaData;
	SOCKET ConnectSocket = INVALID_SOCKET;
	struct addrinfo *result = NULL,
		*ptr = NULL,
		hints;
	char *sendbuf = "this is a test";
	char recvbuf[WIFI_DEFAULT_BUFLEN];
	int iResult;
	int recvbuflen = WIFI_DEFAULT_BUFLEN;

	// Validate the parameters
	if (sServerName.IsEmpty()) {
		TRACE("usage: %s server-name\n", sServerName);// argv[0]);
		return 1;
	}

	// Initialize Winsock
	iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (iResult != 0) {
		TRACE("WSAStartup failed with error: %d\n", iResult);
		return 1;
	}

	ZeroMemory(&hints, sizeof(hints));
	hints.ai_family = AF_UNSPEC;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_protocol = IPPROTO_TCP;

	// Resolve the server address and port
	iResult = getaddrinfo(sServerName, DEFAULT_PORT, &hints, &result);
	if (iResult != 0) {
		TRACE("getaddrinfo failed with error: %d\n", iResult);
		WSACleanup();
		return 1;
	}

	// Attempt to connect to an address until one succeeds
	for (ptr = result; ptr != NULL; ptr = ptr->ai_next) {

		// Create a SOCKET for connecting to server
		ConnectSocket = socket(ptr->ai_family, ptr->ai_socktype, ptr->ai_protocol);
		if (ConnectSocket == INVALID_SOCKET) {
			TRACE("socket failed with error: %ld\n", WSAGetLastError());
			WSACleanup();
			return 1;
		}

		// Connect to server.
		iResult = connect(ConnectSocket, ptr->ai_addr, (int)ptr->ai_addrlen);
		if (iResult == SOCKET_ERROR) {
			closesocket(ConnectSocket);
			ConnectSocket = INVALID_SOCKET;
			continue;
		}
		break;
	}

	freeaddrinfo(result);

	if (ConnectSocket == INVALID_SOCKET) {
		TRACE("Unable to connect to server!\n");
		WSACleanup();
		return 1;
	}

	// Send an initial buffer
	iResult = send(ConnectSocket, sendbuf, (int)strlen(sendbuf), 0);
	if (iResult == SOCKET_ERROR) {
		TRACE("send failed with error: %d\n", WSAGetLastError());
		closesocket(ConnectSocket);
		WSACleanup();
		return 1;
	}

	TRACE("Bytes Sent: %ld\n", iResult);

	// shutdown the connection since no more data will be sent
	iResult = shutdown(ConnectSocket, SD_SEND);
	if (iResult == SOCKET_ERROR) {
		TRACE("shutdown failed with error: %d\n", WSAGetLastError());
		closesocket(ConnectSocket);
		WSACleanup();
		return 1;
	}

	// Receive until the peer closes the connection
	do {

		iResult = recv(ConnectSocket, recvbuf, recvbuflen, 0);
		if (iResult > 0)
			TRACE("Bytes received: %d\n", iResult);
		else if (iResult == 0)
			TRACE("Connection closed\n");
		else
			TRACE("recv failed with error: %d\n", WSAGetLastError());

	} while (iResult > 0);

	// cleanup
	closesocket(ConnectSocket);
	WSACleanup();

	return 0;
}



int CWifiUtility06WinSock::sockTcpIpClient(CStringA sServerName)
{

	WSADATA wsaData;
	SOCKET ConnectSocket = INVALID_SOCKET;
	struct addrinfo *result = NULL,
		*ptr = NULL,
		hints;
	const char *sendbuf = "this is a test";
	char recvbuf[WIFI_DEFAULT_BUFLEN];
	int iResult;
	int recvbuflen = WIFI_DEFAULT_BUFLEN;

	// Validate the parameters
	if (sServerName.IsEmpty()) {
		TRACE("usage: %s server-name\n", sServerName); //argv[0]);
		return 1;
	}

	// Initialize Winsock
	iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (iResult != 0) {
		TRACE("WSAStartup failed with error: %d\n", iResult);
		return 1;
	}

	ZeroMemory(&hints, sizeof(hints));
	hints.ai_family = AF_UNSPEC;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_protocol = IPPROTO_TCP;

	// Resolve the server address and port
	iResult = getaddrinfo(sServerName, DEFAULT_PORT, &hints, &result);
	if (iResult != 0) {
		TRACE("getaddrinfo failed with error: %d\n", iResult);
		WSACleanup();
		return 1;
	}

	// Attempt to connect to an address until one succeeds
	for (ptr = result; ptr != NULL; ptr = ptr->ai_next) {

		// Create a SOCKET for connecting to server
		ConnectSocket = socket(ptr->ai_family, ptr->ai_socktype,
							   ptr->ai_protocol);
		if (ConnectSocket == INVALID_SOCKET) {
			TRACE("socket failed with error: %ld\n", WSAGetLastError());
			WSACleanup();
			return 1;
		}

		// Connect to server.
		iResult = connect(ConnectSocket, ptr->ai_addr, (int)ptr->ai_addrlen);
		if (iResult == SOCKET_ERROR) {
			closesocket(ConnectSocket);
			ConnectSocket = INVALID_SOCKET;
			continue;
		}
		break;
	}

	freeaddrinfo(result);

	if (ConnectSocket == INVALID_SOCKET) {
		TRACE("Unable to connect to server!\n");
		WSACleanup();
		return 1;
	}

	// Send an initial buffer
	iResult = send(ConnectSocket, sendbuf, (int)strlen(sendbuf), 0);
	if (iResult == SOCKET_ERROR) {
		TRACE("send failed with error: %d\n", WSAGetLastError());
		closesocket(ConnectSocket);
		WSACleanup();
		return 1;
	}

	TRACE("Bytes Sent: %ld\n", iResult);

	// shutdown the connection since no more data will be sent
	iResult = shutdown(ConnectSocket, SD_SEND);
	if (iResult == SOCKET_ERROR) {
		TRACE("shutdown failed with error: %d\n", WSAGetLastError());
		closesocket(ConnectSocket);
		WSACleanup();
		return 1;
	}

	// Receive until the peer closes the connection
	do {

		iResult = recv(ConnectSocket, recvbuf, recvbuflen, 0);
		if (iResult > 0)
			TRACE("Bytes received: %d\n", iResult);
		else if (iResult == 0)
			TRACE("Connection closed\n");
		else
			TRACE("recv failed with error: %d\n", WSAGetLastError());

	} while (iResult > 0);

	// cleanup
	closesocket(ConnectSocket);
	WSACleanup();

	return 0;
}


int CWifiUtility06WinSock::sockTcpIpServer()
{

	WSADATA wsaData;
	int iResult;

	SOCKET ListenSocket = INVALID_SOCKET;
	SOCKET ClientSocket = INVALID_SOCKET;

	struct addrinfo *result = NULL;
	struct addrinfo hints;

	int iSendResult;
	char recvbuf[WIFI_DEFAULT_BUFLEN];
	int recvbuflen = WIFI_DEFAULT_BUFLEN;

	// Initialize Winsock
	iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (iResult != 0) {
		TRACE("WSAStartup failed with error: %d\n", iResult);
		return 1;
	}

	ZeroMemory(&hints, sizeof(hints));
	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_protocol = IPPROTO_TCP;
	hints.ai_flags = AI_PASSIVE;

	// Resolve the server address and port
	iResult = getaddrinfo(NULL, DEFAULT_PORT, &hints, &result);
	if (iResult != 0) {
		TRACE("getaddrinfo failed with error: %d\n", iResult);
		WSACleanup();
		return 1;
	}

	// Create a SOCKET for connecting to server
	ListenSocket = socket(result->ai_family, result->ai_socktype, result->ai_protocol);
	if (ListenSocket == INVALID_SOCKET) {
		TRACE("socket failed with error: %ld\n", WSAGetLastError());
		freeaddrinfo(result);
		WSACleanup();
		return 1;
	}

	// Setup the TCP listening socket
	iResult = bind(ListenSocket, result->ai_addr, (int)result->ai_addrlen);
	if (iResult == SOCKET_ERROR) {
		TRACE("bind failed with error: %d\n", WSAGetLastError());
		freeaddrinfo(result);
		closesocket(ListenSocket);
		WSACleanup();
		return 1;
	}

	freeaddrinfo(result);

	iResult = listen(ListenSocket, SOMAXCONN);
	if (iResult == SOCKET_ERROR) {
		TRACE("listen failed with error: %d\n", WSAGetLastError());
		closesocket(ListenSocket);
		WSACleanup();
		return 1;
	}

	// Accept a client socket
	ClientSocket = accept(ListenSocket, NULL, NULL);
	if (ClientSocket == INVALID_SOCKET) {
		TRACE("accept failed with error: %d\n", WSAGetLastError());
		closesocket(ListenSocket);
		WSACleanup();
		return 1;
	}

	// No longer need server socket
	closesocket(ListenSocket);

	// Receive until the peer shuts down the connection
	do {

		iResult = recv(ClientSocket, recvbuf, recvbuflen, 0);
		if (iResult > 0) {
			TRACE("Bytes received: %d\n", iResult);

			// Echo the buffer back to the sender
			iSendResult = send(ClientSocket, recvbuf, iResult, 0);
			if (iSendResult == SOCKET_ERROR) {
				TRACE("send failed with error: %d\n", WSAGetLastError());
				closesocket(ClientSocket);
				WSACleanup();
				return 1;
			}
			TRACE("Bytes sent: %d\n", iSendResult);
		} else if (iResult == 0)
			TRACE("Connection closing...\n");
		else {
			TRACE("recv failed with error: %d\n", WSAGetLastError());
			closesocket(ClientSocket);
			WSACleanup();
			return 1;
		}

	} while (iResult > 0);

	// shutdown the connection since we're done
	iResult = shutdown(ClientSocket, SD_SEND);
	if (iResult == SOCKET_ERROR) {
		TRACE("shutdown failed with error: %d\n", WSAGetLastError());
		closesocket(ClientSocket);
		WSACleanup();
		return 1;
	}

	// cleanup
	closesocket(ClientSocket);
	WSACleanup();

	return 0;
}


int CWifiUtility06WinSock::tcpEchoServer()
{
	WSADATA wsa;
	SOCKET master, new_socket, client_socket[30], s;
	struct sockaddr_in server, address;
	int max_clients = 30, activity, addrlen, i, valread;
	char *message = "ECHO Daemon v1.0 \r\n";

	//size of our receive buffer, this is string length.
	int MAXRECV = 1024;
	//set of socket descriptors
	fd_set readfds;
	//1 extra for null character, string termination
	char *buffer;
	buffer = (char*)malloc((MAXRECV + 1) * sizeof(char));

	for (i = 0; i < 30; i++) {
		client_socket[i] = 0;
	}

	printf("\nInitialising Winsock...");
	if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
		printf("Failed. Error Code : %d", WSAGetLastError());
		exit(EXIT_FAILURE);
	}

	printf("Initialised.\n");

	//Create a socket
	if ((master = socket(AF_INET, SOCK_STREAM, 0)) == INVALID_SOCKET) {
		printf("Could not create socket : %d", WSAGetLastError());
		exit(EXIT_FAILURE);
	}

	printf("Socket created.\n");

	//Prepare the sockaddr_in structure
	server.sin_family = AF_INET;
	server.sin_addr.s_addr = INADDR_ANY;
	server.sin_port = htons(8888);

	//Bind
	if (bind(master, (struct sockaddr *)&server, sizeof(server)) == SOCKET_ERROR) {
		printf("Bind failed with error code : %d", WSAGetLastError());
		exit(EXIT_FAILURE);
	}

	puts("Bind done");

	//Listen to incoming connections
	listen(master, 3);

	//Accept and incoming connection
	puts("Waiting for incoming connections...");

	addrlen = sizeof(struct sockaddr_in);

	while (TRUE) {
		//clear the socket fd set
		FD_ZERO(&readfds);

		//add master socket to fd set
		FD_SET(master, &readfds);

		//add child sockets to fd set
		for (i = 0; i < max_clients; i++) {
			s = client_socket[i];
			if (s > 0) {
				FD_SET(s, &readfds);
			}
		}

		//wait for an activity on any of the sockets, timeout is NULL , so wait indefinitely
		activity = select(0, &readfds, NULL, NULL, NULL);

		if (activity == SOCKET_ERROR) {
			printf("select call failed with error code : %d", WSAGetLastError());
			exit(EXIT_FAILURE);
		}

		//If something happened on the master socket , then its an incoming connection
		if (FD_ISSET(master, &readfds)) {
			if ((new_socket = accept(master, (struct sockaddr *)&address, (int *)&addrlen))<0) {
				perror("accept");
				exit(EXIT_FAILURE);
			}

			//inform user of socket number - used in send and receive commands
			printf("New connection , socket fd is %d , ip is : %s , port : %d \n", new_socket, inet_ntoa(address.sin_addr), ntohs(address.sin_port));

			//send new connection greeting message
			if (send(new_socket, message, strlen(message), 0) != strlen(message)) {
				perror("send failed");
			}

			puts("Welcome message sent successfully");

			//add new socket to array of sockets
			for (i = 0; i < max_clients; i++) {
				if (client_socket[i] == 0) {
					client_socket[i] = new_socket;
					printf("Adding to list of sockets at index %d \n", i);
					break;
				}
			}
		}

		//else its some IO operation on some other socket :)
		for (i = 0; i < max_clients; i++) {
			s = client_socket[i];
			//if client presend in read sockets             
			if (FD_ISSET(s, &readfds)) {
				//get details of the client
				getpeername(s, (struct sockaddr*)&address, (int*)&addrlen);

				//Check if it was for closing , and also read the incoming message
				//recv does not place a null terminator at the end of the string (whilst printf %s assumes there is one).
				valread = recv(s, buffer, MAXRECV, 0);

				if (valread == SOCKET_ERROR) {
					int error_code = WSAGetLastError();
					if (error_code == WSAECONNRESET) {
						//Somebody disconnected , get his details and print
						printf("Host disconnected unexpectedly , ip %s , port %d \n", inet_ntoa(address.sin_addr), ntohs(address.sin_port));

						//Close the socket and mark as 0 in list for reuse
						closesocket(s);
						client_socket[i] = 0;
					} else {
						printf("recv failed with error code : %d", error_code);
					}
				}
				if (valread == 0) {
					//Somebody disconnected , get his details and print
					printf("Host disconnected , ip %s , port %d \n", inet_ntoa(address.sin_addr), ntohs(address.sin_port));

					//Close the socket and mark as 0 in list for reuse
					closesocket(s);
					client_socket[i] = 0;
				}

				//Echo back the message that came in
				else {
					//add null character, if you want to use with printf/puts or other string handling functions
					buffer[valread] = '\0';
					printf("%s:%d - %s \n", inet_ntoa(address.sin_addr), ntohs(address.sin_port), buffer);
					send(s, buffer, valread, 0);
				}
			}
		}
	}

	closesocket(s);
	WSACleanup();

	return 0;
}


int CWifiUtility06WinSock::serverMultiHandles()
{
	int socket_desc, new_socket, c, *new_sock;
	struct sockaddr_in server, client;
	char *message;

	//Create socket
	socket_desc = socket(AF_INET, SOCK_STREAM, 0);
	if (socket_desc == -1) {
		printf("Could not create socket");
	}

	//Prepare the sockaddr_in structure
	server.sin_family = AF_INET;
	server.sin_addr.s_addr = INADDR_ANY;
	server.sin_port = htons(8888);

	//Bind
	if (bind(socket_desc, (struct sockaddr *)&server, sizeof(server)) < 0) {
		puts("bind failed");
		return 1;
	}
	puts("bind done");

	//Listen
	listen(socket_desc, 3);

	//Accept and incoming connection
	puts("Waiting for incoming connections...");
	c = sizeof(struct sockaddr_in);
	while ((new_socket = accept(socket_desc, (struct sockaddr *)&client, (socklen_t*)&c))) {
		puts("Connection accepted");

		//Reply to the client
		message = "Hello Client , I have received your connection. And now I will assign a handler for you\n";
		send(new_socket, message, strlen(message), 0);

		//pthread_t sniffer_thread;
		new_sock = (int*)malloc(1);
		*new_sock = new_socket;

		AfxBeginThread(&meHandConnect, new_sock);
		//if (pthread_create(&sniffer_thread, NULL, connection_handler, (void*)new_sock) < 0) {
		// perror("could not create thread");
		// return 1;
		//}

		//Now join the thread , so that we dont terminate before the thread
		//pthread_join( sniffer_thread , NULL);
		puts("Handler assigned");
		//Reply to the client
		message = "Hello Client , I have received your connection. But I have to go now, bye\n";
		send(new_socket, message, strlen(message), 0); // write
	}

	if (new_socket<0) {
		perror("accept failed");
		return 1;
	}

	return 0;
}




HRESULT CWifiUtility06WinSock::sendMulticast(WCHAR * wszAddress)
{
	//// Validate the input string.  
	//if (wszAddress == NULL) {
	//	return MQ_ERROR_INVALID_PARAMETER;
	//}

	//// Define the required variables and constants.  
	//const int NUMBEROFPROPERTIES = 5;              // Number of properties  
	//DWORD cPropId = 0;                             // Properties counter  

	//HRESULT hr = MQ_OK;                            // Return code  
	//HANDLE hQueue = NULL;                          // Queue handle  

	//// Define an MQMSGPROPS structure.  
	//MQMSGPROPS msgProps;
	//MSGPROPID aMsgPropId[NUMBEROFPROPERTIES];
	//MQPROPVARIANT aMsgPropVar[NUMBEROFPROPERTIES];
	//HRESULT aMsgStatus[NUMBEROFPROPERTIES];

	//// Specify the message properties to be sent.  
	//aMsgPropId[cPropId] = PROPID_M_LABEL;               // Property ID  
	//aMsgPropVar[cPropId].vt = VT_LPWSTR;                // Type indicator  
	//aMsgPropVar[cPropId].pwszVal = L"test message";     // The message's label  
	//cPropId++;

	//// Initialize the MQMSGPROPS structure.  
	//msgProps.cProp = cPropId;                           // Number of message properties  
	//msgProps.aPropID = aMsgPropId;                      // IDs of the message properties  
	//msgProps.aPropVar = aMsgPropVar;                    // Values of the message properties  
	//msgProps.aStatus = aMsgStatus;                      // Error reports  

	//// Generate a multicast address format name.  
	//WCHAR * wszFormatName = NULL;
	//DWORD dwFormatNameLength = 0;
	//dwFormatNameLength = wcslen(wszAddress) + 11;
	//wszFormatName = new WCHAR[wcslen(wszAddress) + 11];
	//if (wszFormatName == NULL) {
	//	return MQ_ERROR_INSUFFICIENT_RESOURCES;
	//}
	//memset(wszFormatName, 0, dwFormatNameLength*sizeof(WCHAR));

	//// ************************************  
	//// You must concatenate the string "MULTICAST=" and wszAddress into   
	//// the wszFormatName buffer.  
	//// wszFormatName = "MULTICAST=" + wszAddress  
	//// If the format name is too long for the buffer, return   
	//// FALSE.  
	//// ************************************  

	//// Open the queues using the multicast address format name.  
	//hr = MQOpenQueue(
	//	wszFormatName,                     // Multicast address format name  
	//	MQ_SEND_ACCESS,                    // Access mode  
	//	MQ_DENY_NONE,                      // Share mode  
	//	&hQueue                            // OUT: queue handle  
	//	);
	//// Free the memory that was allocated for the format name string.  
	//delete[] wszFormatName;

	//// Handle any error returned by MQOpenQueue.  
	//if (FAILED(hr)) {
	//	return hr;
	//}

	//// Send the message to the queues listening to the multicast  
	//// address.  
	//hr = MQSendMessage(
	//	hQueue,                         // Queue handle  
	//	&msgProps,                      // Message property structure  
	//	MQ_NO_TRANSACTION               // No transaction  
	//	);

	//if (FAILED(hr)) {
	//	MQCloseQueue(hQueue);
	//	return hr;
	//}

	//// Close the queue.  
	//hr = MQCloseQueue(hQueue);

	return 0;
 
}
