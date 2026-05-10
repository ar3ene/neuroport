#include "stdafx.h"
#include "MeMulticast.h"


CMeMulticast::CMeMulticast()
	: m_bMulticastListen(0)
	, m_uSocketTimeOut(5000)
	, m_nTrials(3)
{
}


CMeMulticast::~CMeMulticast()
{
}
int CMeMulticast::join_source_group(int sd, u_int32 grpaddr,u_int32 srcaddr, u_int32 iaddr)
{
	struct ip_mreq_source imr;

	imr.imr_multiaddr.s_addr = grpaddr;
	imr.imr_sourceaddr.s_addr = srcaddr;
	imr.imr_interface.s_addr = iaddr;
	return setsockopt(sd, IPPROTO_IP, IP_ADD_SOURCE_MEMBERSHIP, (char *)&imr, sizeof(imr));
}

int CMeMulticast::leave_source_group(int sd, u_int32 grpaddr, u_int32 srcaddr, u_int32 iaddr)
{
	struct ip_mreq_source imr;

	imr.imr_multiaddr.s_addr = grpaddr;
	imr.imr_sourceaddr.s_addr = srcaddr;
	imr.imr_interface.s_addr = iaddr;

	return setsockopt(sd, IPPROTO_IP, IP_DROP_SOURCE_MEMBERSHIP, (char *)&imr, sizeof(imr));
}

int CMeMulticast::multicastListener(const char* pcAdrsGroup, int nPort)
{
	// Initialize Windows Socket API with given VERSION.
	WSADATA wsaData;
	if (0 != WSAStartup(MAKEWORD(2, 2), &wsaData)) {
		TRACE("Failed. Error Code : %d", WSAGetLastError());
		return false;
	}

	// create what looks like an ordinary UDP socket
	int fd = socket(AF_INET, SOCK_DGRAM, 0);
	if (fd < 0) {
		TRACE("socket");
		return false;
	}

	// allow multiple sockets to use the same PORT number
	u_int yes = 1;
	if ( setsockopt( fd, SOL_SOCKET, SO_REUSEADDR, (char*)&yes, sizeof(yes) ) < 0  ) {
		TRACE("Reusing ADDR failed");
		return false;
	}
	// ensure that library will not hang in blocking recv/send call
	DWORD timeout = m_uSocketTimeOut;
	setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, (char *)&timeout, sizeof(timeout));
	setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, (char *)&timeout, sizeof(timeout));

	// set up destination address
 	struct sockaddr_in addr;
	memset(&addr, 0, sizeof(addr));
	addr.sin_family = AF_INET;
	addr.sin_addr.s_addr = htonl(INADDR_ANY); // differs from sender
	addr.sin_port = htons(nPort);
	if (bind(fd, (struct sockaddr*) &addr, sizeof(addr)) < 0) {		// bind to receive address
 		TRACE("Error binding socket to interface");
		return false;
	}

	// use setsockopt() to request that the kernel join a multicast group
 	struct ip_mreq mreq;
	memset(&mreq, 0, sizeof(struct ip_mreq));
	mreq.imr_multiaddr.s_addr = inet_addr(pcAdrsGroup);
	mreq.imr_interface.s_addr = htonl(INADDR_ANY);
	if (setsockopt( fd, IPPROTO_IP, IP_ADD_MEMBERSHIP, (char*)&mreq, sizeof(mreq)) < 0) {
		TRACE("setsockopt");
		return false;
	}

	// now just enter a read-print loop
	m_bMulticastListen = true;
	do {
		char msgbuf[MSGBUFSIZE];
		int addrlen = sizeof(addr);
		int nbytes = recvfrom( fd, msgbuf,  MSGBUFSIZE,	 0, (struct sockaddr *) &addr, &addrlen );
		if (nbytes < 0) {
			TRACE("recvfrom");
			return false;
		}
		msgbuf[nbytes] = '\0';
		TRACE(msgbuf);
	} while (m_bMulticastListen);
 
	closesocket(fd);
	WSACleanup();
 
	return true;
}


int CMeMulticast::multicastSender(const char* pcAdrsGroup, int nPort)
{
	// !!! If test requires, make these configurable via args
	const int delay_secs = 1;
	const char *message = "Hello, World!";
	//
	// Initialize Windows Socket API with given VERSION.
	WSADATA wsaData;
	if (0 != WSAStartup(MAKEWORD(2, 2), &wsaData)) {
		TRACE("Failed. Error Code : %d", WSAGetLastError());
		return false;
	}

	// create what looks like an ordinary UDP socket
	//
	SOCKET fd = socket(AF_INET, SOCK_DGRAM, 0);
	if (fd < 0) {
		TRACE("socket");
		return 1;
	}
	// ensure that library will not hang in blocking recv/send call
	DWORD timeout = m_uSocketTimeOut;
	setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, (char *)&timeout, sizeof(timeout));
	setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, (char *)&timeout, sizeof(timeout));

	// set up destination address
	struct sockaddr_in addr;
	memset(&addr, 0, sizeof(addr));
	addr.sin_family = AF_INET;
	addr.sin_addr.s_addr = inet_addr(pcAdrsGroup);
	addr.sin_port = htons(nPort);

	// now just sendto() our destination!
	//
	while (1) {
		char ch = 0;
		int nbytes = sendto(fd, message, strlen(message), 0, (struct sockaddr*) &addr, sizeof(addr));
		if (nbytes < 0) {
			TRACE("sendto");
			return 1;
		}

		Sleep(delay_secs * 1000); // Windows Sleep is milliseconds
	}

	WSACleanup();


	return true;
}


int CMeMulticast::broadcasetServerListener(const char* pcIpAdrs, int nPort)
{
	// Initialize Windows Socket API with given VERSION.
	WSADATA wsaData;
	if (0 != WSAStartup(MAKEWORD(2, 2), &wsaData)) {
		TRACE("Failed. Error Code : %d", WSAGetLastError());
		return false;
	}

	// open a UDP socket
	SOCKET sock = socket(PF_INET, SOCK_DGRAM, IPPROTO_UDP);
	if (sock < 0) {
		TRACE("Error creating socket");
		return false;// exit(0);
 	}

	char yes = 1;
	if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes)) < 0) {
		TRACE("reuseaddr setsockopt");
		return false;
	}
 
	// set content of struct mcast_group and imreq to zero
	struct sockaddr_in broadcast_group;
	memset(&broadcast_group, 0, sizeof(struct sockaddr_in));
	broadcast_group.sin_family = PF_INET;
	broadcast_group.sin_addr.s_addr =  htonl(INADDR_ANY); // bind socket to any interface  inet_addr(pcIpAdrs);//
	broadcast_group.sin_port = htons(nPort ); // listen on port 4096
	int status = bind(sock, (struct sockaddr *)&broadcast_group, sizeof(struct sockaddr_in));
 	if (status < 0) {
		TRACE("Error binding socket to interface");
		return false;// exit(0);
 	}

	int socklen = sizeof(struct sockaddr_in);
	status = getsockname(sock, (struct sockaddr *)&broadcast_group, &socklen);
	printf("Sock port %d\n", htons(broadcast_group.sin_port));


	// receive packet from socket
	//struct utsname name;
 	socklen = sizeof(struct sockaddr_in);
	char buffer[MAXBUFSIZE];
	do {
		status = recvfrom(sock, buffer, MAXBUFSIZE, 0, (struct sockaddr *)&broadcast_group, &socklen);// mcast_group, &socklen);
		if (status < 0) {
			m_bMulticastListen = false;
		} else {
			buffer[status - 1] = '\0'; /* null-terminate string */
			TRACE("%s: Received message from %s, size=%d !!\n", inet_ntoa(broadcast_group.sin_addr), status);
			TRACE("\t%s \n", buffer);
		}

	} while (m_bMulticastListen);

	// shutdown socket
	shutdown(sock, 2);
	// close socket
	closesocket(sock);

	return true;
}

int CMeMulticast::broadCasetClientSpeaker(const char* pcIpAdrs, int nPort)
{
	// Initialize Windows Socket API with given VERSION.
	WSADATA wsaData;
	if (0 != WSAStartup(MAKEWORD(2, 2), &wsaData)) {
		TRACE("Failed. Error Code : %d", WSAGetLastError());
		return false;
	}

	// open a UDP socket
	SOCKET sock = socket(PF_INET, SOCK_DGRAM, 0);
	if (sock < 0) {
		TRACE("Error creating socket");
		return false;// exit(0);

	}

	// set content of struct saddr and imreq to zero
	struct sockaddr_in adrs4bind;
	memset(&adrs4bind, 0, sizeof(struct sockaddr_in));
	adrs4bind.sin_family = PF_INET;
	adrs4bind.sin_port = htons(0); // Use the first free port
	adrs4bind.sin_addr.s_addr = htonl(INADDR_ANY); // bind socket to any interface
	int status = bind(sock, (struct sockaddr *)&adrs4bind, sizeof(struct sockaddr_in));
	if (status < 0) {
		TRACE("Error binding socket to interface");
		return false;
	}

	//struct in_addr adrs4MulitCastInterFace;
	//memset(&adrs4MulitCastInterFace, 0, sizeof(struct in_addr));
	//adrs4MulitCastInterFace.s_addr = INADDR_ANY; // use DEFAULT interface

	//setsockopt(sock, IPPROTO_IP, IP_MULTICAST_IF, (char*)&adrs4MulitCastInterFace, sizeof(struct in_addr));
	//int sock, status, socklen;

	// Set the outgoing interface to DEFAULT
	unsigned char ttl = 3;
	unsigned char one = 1;
	 char broadcast = 1;
	// Set multicast packet TTL to 3; default TTL is 1
	status = setsockopt(sock, IPPROTO_IP, IP_MULTICAST_TTL, (char*)&ttl,  sizeof(unsigned char));
 	TRACE("Setsockopt Status = %d\n", status);

	// send multicast traffic to myself too
	status = setsockopt(sock, IPPROTO_IP, IP_MULTICAST_LOOP, (char*)&one, sizeof(unsigned char));
 	TRACE("Setsockopt Status = %d\n", status);

	status = setsockopt(sock, SOL_SOCKET, SO_BROADCAST, &broadcast, sizeof(char));
	TRACE("Setsockopt Status = %d\n", status);

	// set destination multicast address
	struct sockaddr_in adrs2target;
	adrs2target.sin_family = PF_INET;
	adrs2target.sin_addr.s_addr = inet_addr(pcIpAdrs);// "226.0.0.1");
	adrs2target.sin_port = htons(nPort);

	// put some data in buffer
	char buffer[MAXBUFSIZE] = "Hello world\n";
 	int socklen = sizeof(struct sockaddr_in);
	// receive packet from socket
	status = sendto(sock, buffer, strlen(buffer), 0, (struct sockaddr *)&adrs2target, socklen);

	// shutdown socket
	shutdown(sock, 2);
	// close socket
	closesocket(sock);

	return true;
}

int CMeMulticast::multicasetServerListener(const char* pcIpAdrs, int nPort)
{
	// Initialize Windows Socket API with given VERSION.
	WSADATA wsaData;
	if (0 != WSAStartup(MAKEWORD(2, 2), &wsaData)) {
		TRACE("Failed. Error Code : %d", WSAGetLastError());
		return false;
	}

	// open a UDP socket
	SOCKET sock = socket(PF_INET, SOCK_DGRAM, IPPROTO_IP);
	if (sock < 0) {
		TRACE("Error creating socket");
		return false;// exit(0);
 	}
	// ensure that library will not hang in blocking recv/send call
	DWORD timeout = 5000;
	setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (char *)&timeout, sizeof(timeout));
	setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (char *)&timeout, sizeof(timeout));

	char yes = 1;
	if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes)) < 0) {
		TRACE("reuseaddr setsockopt");
		return false;
	}
	int opt = 0;
	if (setsockopt(sock, IPPROTO_IP, IP_MULTICAST_LOOP, (char*)&opt, sizeof(opt)) < 0) {
		TRACE("setsockopt");
		return false;
	}
	u_char ttl=3;
	if (setsockopt(sock, IPPROTO_IP, IP_MULTICAST_TTL, (char*)&ttl, sizeof(ttl)) < 0) {
		TRACE("setsockopt");
		return false;
	}
 	struct sockaddr_in mcast_group;
	memset(&mcast_group, 0, sizeof(struct sockaddr_in));
	mcast_group.sin_family = PF_INET;
	mcast_group.sin_addr.s_addr = inet_addr(pcIpAdrs); // bind socket to any interface  ;//
	mcast_group.sin_port = htons(nPort ); // listen on port 4096

 	// JOIN multicast group on default interface
	struct ip_mreq imreq;
	memset(&imreq, 0, sizeof(struct ip_mreq));
	imreq.imr_multiaddr = mcast_group.sin_addr;// inet_addr(pcIpAdrs);// "226.0.0.1");
	imreq.imr_interface.s_addr = htonl(INADDR_ANY);; // use DEFAULT interface
	int status = setsockopt(sock, IPPROTO_IP, IP_ADD_MEMBERSHIP, (const char *)&imreq, sizeof(struct ip_mreq));
	if (status < 0) {
		TRACE("add_membership setsockopt%d \n", status);
	}

	// set content of struct mcast_group and imreq to zero
	status = bind(sock, (struct sockaddr *)&mcast_group, sizeof(struct sockaddr_in));
 	if (status < 0) {
		TRACE("Error binding socket to interface:%d \n", status);
		//return false;// exit(0);
 	}

	// receive packet from socket
	int socklen = sizeof(mcast_group);
	status = sendto(sock, mWifiShieldOpenBci, strlen(mWifiShieldOpenBci), 0, (struct sockaddr *)&mcast_group, socklen);
	if (status > 0) {
		TRACE("\n\nwaiting to recv:\n");
		for (int i = 0; i < 3; i++) {
			char rcvdbuff[1000] = { 0 };
			memset(rcvdbuff, 0, sizeof(rcvdbuff));

			int nAdrSz = sizeof(struct sockaddr_in);
			int nRcv = recvfrom(sock, rcvdbuff, sizeof(rcvdbuff), 0, (struct sockaddr *)&mcast_group, &nAdrSz);
			if (nRcv > 0) {
				rcvdbuff[nRcv - 1] = '\0';
				TRACE("OpenBci Wifi Recv %d %s \n", nRcv, rcvdbuff);//safe_logger(spdlog::level::err, "Recv res {}", res);
			}
			Sleep(100);
		}
	} else {
		TRACE("CMeSocketClientUdp send res%d (%d)  to OpenBci Wifi Recv \n", status, int(strlen(mWifiShieldOpenBci)));////safe_logger(spdlog::level::err, "Sent res {}", res);
	}

	// shutdown socket
	shutdown(sock, 2);
	// close socket
	closesocket(sock);

	return true;

	//// receive packet from socket
	////struct utsname name;
	//struct sockaddr_in from;
	//int socklen = sizeof(struct sockaddr_in);
	//char buffer[MAXBUFSIZE];
	//do {
	//	status = recvfrom(sock, buffer, MAXBUFSIZE, 0, (struct sockaddr *)&from, &socklen);// mcast_group, &socklen);
	//	if (status < 0) {
	//		m_bMulticastListen = false;
	//	} else {
	//		buffer[status - 1] = '\0'; /* null-terminate string */
	//		TRACE("%s: Received message from %s, size=%d !!\n", inet_ntoa(from.sin_addr), status);
	//		TRACE("\t%s \n", buffer);
	//	}

	//} while (m_bMulticastListen);



}

int CMeMulticast::multiCasetClientSpeaker(const char* pcIpAdrs, int nPort)
{
	// Initialize Windows Socket API with given VERSION.
	WSADATA wsaData;
	if (0 != WSAStartup(MAKEWORD(2, 2), &wsaData)) {
		TRACE("Failed. Error Code : %d", WSAGetLastError());
		return false;
	}

	// open a UDP socket
	SOCKET sock = socket(PF_INET, SOCK_DGRAM, IPPROTO_UDP);
	if (sock < 0) {
		TRACE("Error creating socket");
		return false;// exit(0);

	}
	// ensure that library will not hang in blocking recv/send call
	DWORD timeout = 5000;
	setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (char *)&timeout, sizeof(timeout));
	setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (char *)&timeout, sizeof(timeout));

	char yes = 1;
	if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes)) < 0) {
		TRACE("reuseaddr setsockopt");
 	}
	int opt = 0;
	if (setsockopt(sock, IPPROTO_IP, IP_MULTICAST_LOOP, (char*)&opt, sizeof(opt)) < 0) {
		TRACE("setsockopt");
		//return false;
	}
	u_char ttl = 3;
	if (setsockopt(sock, IPPROTO_IP, IP_MULTICAST_TTL, (char*)&ttl, sizeof(ttl)) < 0) {
		TRACE("setsockopt");
		return false;
	}

	// set content of struct saddr and imreq to zero
	struct sockaddr_in adrs4bind;
	memset(&adrs4bind, 0, sizeof(struct sockaddr_in));
	adrs4bind.sin_family = PF_INET;
	adrs4bind.sin_port = htons(0); // Use the first free port
	adrs4bind.sin_addr.s_addr = htonl(INADDR_ANY); // bind socket to any interface
	int status = bind(sock, (struct sockaddr *)&adrs4bind, sizeof(struct sockaddr_in));
	if (status < 0) {
		TRACE("Error binding socket to interface");
		//return false;
	}

	struct in_addr adrs4MulitCastInterFace;
	memset(&adrs4MulitCastInterFace, 0, sizeof(struct in_addr));
  	adrs4MulitCastInterFace.s_addr = INADDR_ANY; // use DEFAULT interface

	setsockopt(sock, IPPROTO_IP, IP_MULTICAST_IF, (char*)&adrs4MulitCastInterFace, sizeof(struct in_addr));
	//int sock, status, socklen;
 
	// set destination multicast address
	struct sockaddr_in adrs2target;
	adrs2target.sin_family = PF_INET;
	adrs2target.sin_addr.s_addr = inet_addr(pcIpAdrs);// "226.0.0.1");
	adrs2target.sin_port = htons(nPort);

	// receive packet from socket
	int socklen = sizeof(adrs2target);
	status = sendto(sock, mWifiShieldOpenBci, strlen(mWifiShieldOpenBci), 0, (struct sockaddr *)&adrs2target, socklen);
	if (status > 0) {
		TRACE("\n\nwaiting to recv:\n");
		for (int i = 0; i < 3; i++) {
			char rcvdbuff[1000] = { 0 };
			memset(rcvdbuff, 0, sizeof(rcvdbuff));

			int nAdrSz = sizeof(struct sockaddr_in);
			int nRcv = recvfrom(sock, rcvdbuff, sizeof(rcvdbuff), 0, (struct sockaddr *)&adrs2target, &nAdrSz);
			if (nRcv > 0) {
				rcvdbuff[nRcv - 1] = '\0';
				TRACE("Frome %s %d %s \n", pcIpAdrs, nRcv, rcvdbuff);//safe_logger(spdlog::level::err, "Recv res {}", res);
 			}
			Sleep(100);
		}
	} else {
		TRACE("CMeSocketClientUdp send res%d (%d)  to OpenBci Wifi Recv \n", status, int(strlen(mWifiShieldOpenBci)));////safe_logger(spdlog::level::err, "Sent res {}", res);
	}

	//try other way;
	adrs2target.sin_family = PF_INET;
	adrs2target.sin_addr.s_addr = inet_addr("239.255.255.250");// "226.0.0.1");
	adrs2target.sin_port = htons(1900);
	status = sendto(sock, mWifiShieldOpenBci, strlen(mWifiShieldOpenBci), 0, (struct sockaddr *)&adrs2target, socklen);
	if (status > 0) {
		TRACE("\n\nwaiting to recv:\n");
		for (int i = 0; i < 3; i++) {
			char rcvdbuff[1000] = { 0 };
			memset(rcvdbuff, 0, sizeof(rcvdbuff));

			int nAdrSz = sizeof(struct sockaddr_in);
			int nRcv = recvfrom(sock, rcvdbuff, sizeof(rcvdbuff), 0, (struct sockaddr *)&adrs2target, &nAdrSz);
			if (nRcv > 0) {
				rcvdbuff[nRcv - 1] = '\0';
				TRACE("From 239.255.255.250: %d %s \n", nRcv, rcvdbuff);//safe_logger(spdlog::level::err, "Recv res {}", res);
			}
			Sleep(100);
		}
	} else {
		TRACE("CMeSocketClientUdp send res%d (%d)  to OpenBci Wifi Recv \n", status, int(strlen(mWifiShieldOpenBci)));////safe_logger(spdlog::level::err, "Sent res {}", res);
	}

	//try other way;
	adrs2target.sin_family = PF_INET;
	adrs2target.sin_addr.s_addr = inet_addr("192.168.4.2");// "226.0.0.1");
	adrs2target.sin_port = htons(1900);
	status = sendto(sock, mWifiShieldOpenBci, strlen(mWifiShieldOpenBci), 0, (struct sockaddr *)&adrs2target, socklen);
	if (status > 0) {
		TRACE("\n\nwaiting to recv:\n");
		for (int i = 0; i < 3; i++) {
			char rcvdbuff[1000] = { 0 };
			memset(rcvdbuff, 0, sizeof(rcvdbuff));

			int nAdrSz = sizeof(struct sockaddr_in);
			int nRcv = recvfrom(sock, rcvdbuff, sizeof(rcvdbuff), 0, (struct sockaddr *)&adrs2target, &nAdrSz);
			if (nRcv > 0) {
				rcvdbuff[nRcv - 1] = '\0';
				TRACE("From 192.168.4.2: %d %s \n", nRcv, rcvdbuff);//safe_logger(spdlog::level::err, "Recv res {}", res);
			}
			Sleep(100);
		}
	} else {
		TRACE("CMeSocketClientUdp send res%d (%d)  to OpenBci Wifi Recv \n", status, int(strlen(mWifiShieldOpenBci)));////safe_logger(spdlog::level::err, "Sent res {}", res);
	}

	//try other way;
	adrs2target.sin_family = PF_INET;
	adrs2target.sin_addr.s_addr = inet_addr("0.0.0.0");// "226.0.0.1");
	adrs2target.sin_port = htons(80);
	status = sendto(sock, mWifiShieldOpenBci, strlen(mWifiShieldOpenBci), 0, (struct sockaddr *)&adrs2target, socklen);
	if (status > 0) {
		TRACE("\n\nwaiting to recv:\n");
		for (int i = 0; i < 3; i++) {
			char rcvdbuff[1000] = { 0 };
			memset(rcvdbuff, 0, sizeof(rcvdbuff));

			int nAdrSz = sizeof(struct sockaddr_in);
			int nRcv = recvfrom(sock, rcvdbuff, sizeof(rcvdbuff), 0, (struct sockaddr *)&adrs2target, &nAdrSz);
			if (nRcv > 0) {
				rcvdbuff[nRcv - 1] = '\0';
				TRACE("From 192.168.4.2: %d %s \n", nRcv, rcvdbuff);//safe_logger(spdlog::level::err, "Recv res {}", res);
			}
			Sleep(100);
		}
	} else {
		TRACE("CMeSocketClientUdp send res%d (%d)  to OpenBci Wifi Recv \n", status, int(strlen(mWifiShieldOpenBci)));////safe_logger(spdlog::level::err, "Sent res {}", res);
	}

	//shutdown socket
	closesocket(sock);
	WSACleanup();

	return true;
	//// put some data in buffer
	//char buffer[MAXBUFSIZE] = "Hello world\n";
	//int socklen = sizeof(struct sockaddr_in);

	//// Set the outgoing interface to DEFAULT
	//unsigned char ttl = 3;
	//unsigned char one = 1;
	//char broadcast = 1;
	//// Set multicast packet TTL to 3; default TTL is 1
	//status = setsockopt(sock, IPPROTO_IP, IP_MULTICAST_TTL, (char*)&ttl, sizeof(unsigned char));
	//TRACE("Setsockopt Status = %d\n", status);

	//// send multicast traffic to myself too
	//status = setsockopt(sock, IPPROTO_IP, IP_MULTICAST_LOOP, (char*)&one, sizeof(unsigned char));
	//TRACE("Setsockopt Status = %d\n", status);

}
