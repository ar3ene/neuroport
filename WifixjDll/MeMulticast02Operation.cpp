#include "stdafx.h"
#include "MeMulticast02Operation.h"
//#include <winsock2.h>
//#include <ws2tcpip.h>
//#include <stdio.h>
#include "Wsa\wsrm.h"

#define MCASTADDRV4    "239.255.255.250" //openBCI //windtest "224.0.0.255"
#define MCASTPORT      "1900" //"25000"
#define BUFSIZE        1024
#define DEFAULT_COUNT  500
#define DEFAULT_TTL    8

#define MAX_LOCAL_INTERFACES    64

BOOL  bSender = FALSE,            // Act as sender?
		bUseFec = FALSE,            // Enable FEC
		bFecOnDemand = FALSE,       // Enable FEC on demand
		bSetSendWindow = FALSE;
// For the SOCK_RDM  & IPPROTO_RM to work, you must have the
// MSMQ (Microsoft Message Queuing ) installed lor!
// http://support.microsoft.com/kb/256096
// int   gSocketType=SOCK_DGRAM,
int   gSocketType = SOCK_RDM,     // Reliable datagram
		gProtocol = IPPROTO_RM,     // Reliable multicast protocol
		//gProtocol=IPPROTO_UDP,
		gCount = DEFAULT_COUNT,     // Number of messages to send/receive
		gTtl = DEFAULT_TTL,         // Multicast TTL value
		gBufferSize = BUFSIZE;      // Buffer size for send/recv
int   gInterfaceCount = 0;        // Number of local interfaces specified
char *gListenInterface[MAX_LOCAL_INTERFACES], // Set of listening interfaces
		*gMulticast = MCASTADDRV4,   // Multicast group to join
		*gPort = MCASTPORT;          // Port number to use

// Window size paramters
int   gWindowRateKbitsSec = 0, gWindowSizeBytes = 0, gWindowSizeMSec = 0;
//WindowSizeInBytes = (RateKbitsPerSec / 8) x WindowSizeInMSecs.//rate = 56 Kbps

// FEC parameters
int   gFecBlockSize = 8, gFecGroupSize = 16, gFecProActive = 8;

// Late join option
int   gLateJoin = -1;

CMeMulticast02Operation::CMeMulticast02Operation()
{
}


CMeMulticast02Operation::~CMeMulticast02Operation()
{
}


int CMeMulticast02Operation::PrintAddress(SOCKADDR *sa, int salen)
{
	char    host[NI_MAXHOST], serv[NI_MAXSERV];
	int     hostlen = NI_MAXHOST, servlen = NI_MAXSERV, rc;

	rc = getnameinfo(sa, salen, host, hostlen, serv, servlen, NI_NUMERICHOST | NI_NUMERICSERV);
	if (rc != 0) {
		TRACE("getnameinfo() failed with error code %d\n", rc);
		return rc;
	} else
		TRACE("getnameinfo() is OK!\n");

	// If the port is zero then don't print it
	if (strcmp(serv, "0") != 0) {
		if (sa->sa_family == AF_INET)
			TRACE("[%s]:%s", host, serv);
		else
			TRACE("%s:%s", host, serv);
	} else
		TRACE("%s", host);

	return NO_ERROR;
	// Function: PrintAddress
	// Description:
	//    This routine takes a SOCKADDR structure and its length and prints
	//    converts it to a string representation. This string is printed
	//    to the console via stdout.
}

// Function: FormatAddress
// Description:
//    This is similar to the PrintAddress function except that instead of
//    printing the string address to the console, it is formatted into
//    the supplied string buffer.
int CMeMulticast02Operation::FormatAddress(SOCKADDR *sa, int salen, char *addrbuf, int addrbuflen)
{
	char    host[NI_MAXHOST], serv[NI_MAXSERV];
	int     hostlen = NI_MAXHOST, servlen = NI_MAXSERV, rc;

	rc = getnameinfo(sa, salen, host, hostlen, serv, servlen, NI_NUMERICHOST | NI_NUMERICSERV);
	if (rc != 0) {
		TRACE(" getnameinfo() failed with error code %d\n",rc);
		return rc;
	} else
		TRACE("getnameinfo() is OK!\n");

	if ((strlen(host) + strlen(serv) + 1) > (unsigned)addrbuflen)
		return WSAEFAULT;
	if (sa->sa_family == AF_INET)
		sprintf_s(addrbuf, sizeof(addrbuf), "%s:%s", host, serv);
	else if (sa->sa_family == AF_INET6)
		sprintf_s(addrbuf, sizeof(addrbuf), "[%s]:%s", host, serv);
	else
		addrbuf[0] = '\0';

	return NO_ERROR;
}


struct addrinfo *CMeMulticast02Operation::ResolveAddress(char *addr, char *port, int af, int type, int proto)
{
	struct addrinfo hints, *res = NULL;
	int             rc;

	memset(&hints, 0, sizeof(hints));
	hints.ai_flags = ((addr) ? 0 : AI_PASSIVE);
	hints.ai_family = af;
	hints.ai_socktype = type;
	hints.ai_protocol = proto;

	rc = getaddrinfo(addr, port, &hints, &res);
	if (rc != 0) {
		TRACE("Invalid address %s, getaddrinfo() failed with error code %d\n", addr, rc);
		return NULL;
	} else
		TRACE("getaddrinfo() should be fine!\n");
	return res;
	// Function: ResolveAddress
	// Description:
	//    This routine resolves the specified address and returns a list of addrinfo
	//    structure containing SOCKADDR structures representing the resolved addresses.
	//    Note that if 'addr' is non-NULL, then getaddrinfo will resolve it whether
	//    it is a string listeral address or a hostname.
}



// Function: usage
// Description: Print usage information and exit.
int CMeMulticast02Operation::usage(char *progname)
{
	TRACE("Usage: %s -s -m str -p int -i str -l -n int\n", progname);
	TRACE(" -fb int   FEC block size\n");
	TRACE(" -fg int   FEC group size\n");
	TRACE(" -fo       Enable on-demand FEC\n");
	TRACE(" -fp int   Set FEC pro-active count\n");
	TRACE(" -i        Local interface\n");
	TRACE("              Sender: This specifies the send interface\n");
	TRACE("              Receiver: This is the listen interface - may be specified multiple times\n");
	TRACE(" -j  int   Late join percentage (sender only)\n");
	TRACE(" -m  str   Dotted decimal multicast IP addres to join\n");
	TRACE(" -n  int   Number of messages to send/receive\n");
	TRACE(" -p  int   Port number to use. The default port is: %s\n", MCASTPORT);
	TRACE(" -s        Act as server (send data), otherwise receive data.\n");
	TRACE(" -t  int   Set multicast TTL\n");
	TRACE(" -wb int   Set the send window size in bytes\n");
	TRACE(" -wr int   Set the send window rate in bytes/second\n");
	TRACE(" -ws int   Set the send window size in seconds\n");
	TRACE(" -z  int   Size of the send/recv buffer\n");
	TRACE("\n");
	return true;
}

// Function: ValidateArgs
// Description
//    Parse the command line arguments and set some global flags
//    depeding on the values
void CMeMulticast02Operation::ValidateArgs(int argc, char **argv)
{
	int      i;

	for (i = 1; i < argc; i++) {
		if ((argv[i][0] == '-') || (argv[i][0] == '/')) {
			switch (tolower(argv[i][1])) {
				case 'f':        // Use fec
					if (strlen(argv[i]) != 3)
						usage(argv[0]);
					bUseFec = TRUE;
					switch (tolower(argv[i][2])) {
						case 'b':       // FEC block size
							if (i + 1 >= argc)
								usage(argv[0]);
							gFecBlockSize = atol(argv[++i]);
							break;
						case 'g':       // FEC group size
							if (i + 1 >= argc)
								usage(argv[0]);
							gFecGroupSize = atol(argv[++i]);
							break;
						case 'o':       // FEC on demand
							bFecOnDemand = TRUE;
							break;
						case 'p':       // Pro active FEC count
							if (i + 1 >= argc)
								usage(argv[0]);
							gFecProActive = atol(argv[++i]);
							break;
						default:
							usage(argv[0]);
							break;
					}
					break;
				case 'i':        // local interface to use
					if (i + 1 >= argc)
						usage(argv[0]);
					gListenInterface[gInterfaceCount++] = argv[++i];
					break;
				case 'j':        // Late join value
					if (i + 1 >= argc)
						usage(argv[0]);
					gLateJoin = atol(argv[++i]);
					if (gLateJoin > SENDER_MAX_LATE_JOINER_PERCENTAGE) {
						gLateJoin = SENDER_MAX_LATE_JOINER_PERCENTAGE;
						TRACE("Exceeded maximum late join value (%d%%)!\n", gLateJoin);
						TRACE("   Setting value to maximum allowed\n");
					}
					break;
				case 'm':        // multicast group to join
					if (i + 1 >= argc)
						usage(argv[0]);
					gMulticast = argv[++i];
					break;
				case 'n':        // Number of messages to send/recv
					if (i + 1 >= argc)
						usage(argv[0]);
					gCount = atoi(argv[++i]);
					break;
				case 'p':        // Port number to use
					if (i + 1 >= argc)
						usage(argv[0]);
					gPort = argv[++i];
					break;
				case 's':        // sender
					bSender = TRUE;
					break;
				case 't':        // Multicast ttl
					if (i + 1 >= argc)
						usage(argv[0]);
					gTtl = atoi(argv[++i]);
					break;
				case 'w':        // Send window size
					if ((i + 1 >= argc) || (strlen(argv[i]) != 3))
						usage(argv[0]);
					bSetSendWindow = TRUE;
					switch (tolower(argv[i][2])) {
						case 'b':           // Window size in bytes
							gWindowSizeBytes = atol(argv[++i]);
							break;
						case 's':           // Window size in seconds
							gWindowSizeMSec = atol(argv[++i]) * 1000;
							break;
						case 'r':           // Window size in bytes/sec
							gWindowRateKbitsSec = (atol(argv[++i]) / 1000) * 8;
							break;
						default:
							usage(argv[0]);
							break;
					}
					break;
				case 'z':        // Buffer size for send/recv
					if (i + 1 >= argc)
						usage(argv[0]);
					gBufferSize = atol(argv[++i]);
					break;
				default:
					usage(argv[0]);
					break;
			}
		}
	}
	return;
}

// Function: SetSendInterface
// Description: This routine sets the sending interface. This option may only be set on senders
int CMeMulticast02Operation::SetSendInterface(SOCKET s, struct addrinfo *iface)
{
	int   rc;

	// Set the send interface
	rc = setsockopt(
		s,
		IPPROTO_RM,
		RM_SET_SEND_IF,
		(char *)&((SOCKADDR_IN *)iface->ai_addr)->sin_addr.s_addr,
		sizeof(ULONG)
		);
	if (rc == SOCKET_ERROR) {
		TRACE("setsockopt() failed with error code %d\n", WSAGetLastError());
	} else {
		TRACE("Set sending interface to: ");
		PrintAddress(iface->ai_addr, iface->ai_addrlen);
		TRACE("\n");
	}
	return rc;
}

// Function: AddReceiveInterface
// Description:
//    This routine adds the given interface to the receiving interfac
//    list. This option is valid only for receivers
int CMeMulticast02Operation::AddReceiveInterface(SOCKET s, struct addrinfo *iface)
{
	int rc;

	rc = setsockopt(
		s,
		IPPROTO_RM,
		RM_ADD_RECEIVE_IF,
		(char *)&((SOCKADDR_IN *)iface->ai_addr)->sin_addr.s_addr,
		sizeof(ULONG)
		);
	if (rc == SOCKET_ERROR) {
		TRACE("setsockopt(): RM_ADD_RECEIVE_IF failed with error code %d\n", WSAGetLastError());
	} else {
		TRACE("Adding receive interface: ");
		PrintAddress(iface->ai_addr, iface->ai_addrlen);
		TRACE("\n");
	}
	return rc;
}

// Function: SetMulticastTtl
// Description: This routine sets the multicast TTL value for the socket.
int CMeMulticast02Operation::SetMulticastTtl(SOCKET s, int af, int ttl)
{
	int   rc;

	// Set the TTL value
	rc = setsockopt(
		s,
		IPPROTO_RM,
		RM_SET_MCAST_TTL,
		(char *)&ttl,
		sizeof(ttl)
		);

	if (rc == SOCKET_ERROR) {
		TRACE("SetMulticastTtl: setsockopt() failed with error code %d\n", WSAGetLastError());
	} else {
		TRACE("Set multicast ttl to: %d\n", ttl);
	}

	return rc;
}

// Function: SetFecParamters
// Description:
//    This routine sets the requested FEC parameters on a sender socket.
//    A client does not have to do anything special when the sender enables or disables FEC
int CMeMulticast02Operation::SetFecParameters(SOCKET s, int blocksize, int groupsize, int ondemand, int proactive)
{
	RM_FEC_INFO fec;
	int         rc;

	memset(&fec, 0, sizeof(fec));

	fec.FECBlockSize = (USHORT)blocksize;
	fec.FECProActivePackets = (USHORT)proactive;
	fec.FECGroupSize = (UCHAR)blocksize;
	fec.fFECOnDemandParityEnabled = (BOOLEAN)ondemand;

	rc = setsockopt(s, IPPROTO_RM, RM_USE_FEC, (char *)&fec, sizeof(fec));
	if (rc == SOCKET_ERROR) {
		TRACE("Setting FEC parameters:\n");
		TRACE("   Block size: %d\n", blocksize);
		TRACE("   Pro active: %d\n", proactive);
		TRACE("   Group size: %d\n", groupsize);
		TRACE("   On demand : %s\n", (ondemand ? "TRUE" : "FALSE"));
	} else {
		TRACE("setsockopt(): RM_USE_FEC failed with error code %d\n", WSAGetLastError());
	}
	return rc;
}

// Function: SetWindowSize
// Description:
//     This routine sets the window size for the sending socket which includes
//     the byte rate, window size, and window time parameters. Before setting
//     the parameters a simple calculation is performed to determine whether
//     the values passed in make sense. If they don't an error message is
//     displayed but the set is attempted anyway. If the values don't jive
//     then the option will fail with WSAEINVAL and the default window
//     rate, size, and time are used instead.
int CMeMulticast02Operation::SetWindowSize(SOCKET s, int windowsize, int windowtime, int windowrate)
{
	RM_SEND_WINDOW  window;
	int	rc;

	memset(&window, 0, sizeof(window));

	if (windowsize != ((windowrate / 8) * windowtime)) {
		TRACE("Window parameters don't compute!\n");
	}

	window.RateKbitsPerSec = windowrate;
	window.WindowSizeInMSecs = windowtime;
	window.WindowSizeInBytes = windowsize;

	rc = setsockopt(s, IPPROTO_RM, RM_RATE_WINDOW_SIZE, (char *)&window, sizeof(window));
	if (rc == SOCKET_ERROR) {
		TRACE("setsockopt(): RM_RATE_WINDOW_SIZE failed with error code %d\n", WSAGetLastError());
	} else {
		TRACE("Setting window parameters:\n");
		TRACE("   Rate (kbits/sec): %d\n", windowrate);
		TRACE("   Size (bytes)    : %d\n", windowsize);
		TRACE("   Time (msec)     : %d\n", windowtime);
	}
	return rc;
}

// Function: SetLateJoin
// Description:
//    This option sets the latejoin value. This specifies the percentage of the
//    window that a receiver can NAK in the event the receiver picked up the
//    session in the middle of the sender's transmission. This option is set
//    on the sender side and is advertised to the receivers when the session is joined.
int CMeMulticast02Operation::SetLateJoin(SOCKET s, int latejoin)
{
	int     rc;

	rc = setsockopt(s, IPPROTO_RM, RM_LATEJOIN, (char *)&latejoin, sizeof(latejoin));
	if (rc == SOCKET_ERROR) {
		TRACE("setsockopt(): RM_LATEJOIN failed with error code %d\n", WSAGetLastError());
	} else {
		TRACE("Setting latejoin: %d\n", latejoin);
	}
	return rc;
}

// Function: main
// Description:
//    Parse the command line arguments, load the Winsock library,
//    create a socket and join the multicast group. If set as a
//    sender then begin sending messages to the multicast group;
//    otherwise, call recvfrom() to read messages send to the group
int CMeMulticast02Operation::testMulticast(int argc, char **argv)
{
	WSADATA             wsd;
	SOCKET              s, sc;
	SOCKADDR_STORAGE    remote;
	struct addrinfo    *resmulti = NULL, *resif = NULL, *resbind = NULL;
	char               *buf = NULL;
	int                 remotelen, err, rc, i = 0;

	// If no arguments supplied, exit and shows the usage
	if (argc < 2) {
		usage(argv[0]);
		return false;
	}

	// Parse the command line
	ValidateArgs(argc, argv);

	// Load Winsock
	if (WSAStartup(MAKEWORD(2, 2), &wsd) != 0) {
		TRACE("WSAStartup() failed with error code %d\n", WSAGetLastError());
		return -1;
	} else
		TRACE("WSAStartup() is OK!\n");

	// Resolve the multicast address
	resmulti = ResolveAddress(gMulticast, gPort, AF_INET, 0, 0);
	if (resmulti == NULL) {
		TRACE("Unable to convert multicast address '%s': %d\n", gMulticast, WSAGetLastError());
		return -1;
	} else
		TRACE("ResolveAddress() should be fine!\n");

	// Create the socket. In Winsock 1 you don't need any special
	// flags to indicate multicasting.
	s = socket(resmulti->ai_family, gSocketType, gProtocol);//SOCK_DGRAM, IPPROTO_UDP
	if (s == INVALID_SOCKET) {
		TRACE("socket() failed with error code %d\n", WSAGetLastError());
		return -1;
	} else
		TRACE("socket() is working...\n");

	TRACE("socket handle = 0x%p\n", s);

	// Allocate the send/receive buffer
	buf = (char *)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, gBufferSize);
	if (buf == NULL) {
		TRACE("HeapAlloc() failed with error code %d\n", GetLastError());
		return -1;
	} else
		TRACE("HeapAlloc() for buffer is OK!\n");

	if (bSender) {
		// Bind to the wildcard address
		resbind = ResolveAddress(NULL, gPort, AF_INET, 0, 0);
		if (resbind == NULL) {
			TRACE("Unable to obtain bind address!\n");
			return -1;
		} else
			TRACE("ResolveAddress() should be fine!\n");

		// Bind the socket
		rc = bind(s, resbind->ai_addr, resbind->ai_addrlen);
		if (rc == SOCKET_ERROR) {
			TRACE("bind() failed with error code %d\n", WSAGetLastError());
			return -1;
		} else
			TRACE("bind() is OK!\n");

		freeaddrinfo(resbind);

		// If sepcified, set the send interface
		if (gInterfaceCount == 1) {
			resif = ResolveAddress(gListenInterface[0], gPort, AF_INET, 0, 0);
			if (resif == NULL) {
				return -1;
			} else
				TRACE("Setting the interface count...\n");

			rc = SetSendInterface(s, resif);

			freeaddrinfo(resif);

			// Set the TTL to something else. The default TTL is one.
			rc = SetMulticastTtl(s, resmulti->ai_family, gTtl);
			if (rc == SOCKET_ERROR) {
				return -1;
			} else
				TRACE("Setting the TTL...\n");

		}

		// If specified set the late joiner option
		if (gLateJoin != -1) {
			TRACE("Setting the late joiner...\n");
			SetLateJoin(s, gLateJoin);
		}

		// If specified set the window parameters
		if (bSetSendWindow) {
			TRACE("Setting the window size...\n");
			SetWindowSize(s, gWindowSizeBytes, gWindowSizeMSec, gWindowRateKbitsSec);
		}

		// If specified set the FEC paramters
		if (bUseFec == TRUE) {
			TRACE("Setting the FEC...\n");
			SetFecParameters(s, gFecBlockSize, gFecGroupSize, bFecOnDemand, gFecProActive);
		}

		// Connect the socket to the multicast group the session is to be on
		rc = connect(s, resmulti->ai_addr, resmulti->ai_addrlen);
		if (rc == SOCKET_ERROR) {
			TRACE("connect() failed with error code %d\n", WSAGetLastError());
			return -1;
		} else
			TRACE("connect() looks fine!\n");

		memset(buf, '$', gBufferSize);

		// Send some data
		for (i = 0; i < gCount; i++) {
			rc = send(s, buf, gBufferSize, 0);
			if (rc == SOCKET_ERROR) {
				TRACE("send() failed with error code %d\n", WSAGetLastError());
				return -1;
			}

			TRACE("Sent %d bytes\n", rc);
		}
	} else {
		// Bind the socket to the multicast address on which the session will take place
		rc = bind(s, resmulti->ai_addr, resmulti->ai_addrlen);
		if (rc == SOCKET_ERROR) {
			TRACE("bind() failed with error code %d\n", WSAGetLastError());
			return -1;
		} else
			TRACE("bind() is pretty fine!\n");

		TRACE("Binding to ");
		PrintAddress(resmulti->ai_addr, resmulti->ai_addrlen);
		TRACE("\n");

		// Add each supplied interface as a receive interface
		if (gInterfaceCount > 0) {
			for (i = 0; i < gInterfaceCount; i++) {
				resif = ResolveAddress(gListenInterface[i], "0", AF_INET, 0, 0);
				if (resif == NULL) {
					return -1;
				}
				rc = AddReceiveInterface(s, resif);

				freeaddrinfo(resif);
			}
		}

		// Listen for sessions
		rc = listen(s, 1);
		if (rc == SOCKET_ERROR) {
			TRACE("listen() failed with error code %d\n", WSAGetLastError());
			return -1;
		} else
			TRACE("listen() is OK!\n");

		// Wait for a session to become available
		remotelen = sizeof(remote);
		sc = accept(s, (SOCKADDR *)&remote, &remotelen);
		if (sc == INVALID_SOCKET) {
			TRACE("accept() failed with error code %d\n", WSAGetLastError());
			return -1;
		} else
			TRACE("accept() is OK!\n");

		TRACE("Join multicast session from: ");
		PrintAddress((SOCKADDR *)&remote, remotelen);
		TRACE("\n");

		while (1) {
			// Receive data until an error or until the session is closed
			rc = recv(sc, buf, gBufferSize, 0);
			if (rc == SOCKET_ERROR) {
				if ((err = WSAGetLastError()) != WSAEDISCON) {
					TRACE("recv() failed with error code %d\n", err);
				}
				break;
			} else {
				TRACE("received %d bytes\n", rc);
			}
		}

		// Close the session socket
		if (closesocket(sc) == 0)
			TRACE("closesocket(sc) is OK!\n");
		else
			TRACE("closesocket(sc) failed with error code %d\n", WSAGetLastError());
	}

	// Clean up
	freeaddrinfo(resmulti);

	if (closesocket(s) == 0)
		TRACE("closesocket(s) is OK!\n");
	else
		TRACE("closesocket(s) failed with error code %d\n", WSAGetLastError());

	if (WSACleanup() == 0)
		TRACE("WSACleanup() is OK!\n");
	else
		TRACE("WSACleanup() failed with error code %d\n", WSAGetLastError());

	return true;
}
