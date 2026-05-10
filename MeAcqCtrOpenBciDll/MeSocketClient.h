#pragma once

#include <ws2tcpip.h>
#include <windows.h>
#include <wlanapi.h>
#include <objbase.h>
#include <wtypes.h>

#include  <vector>
#include <stdio.h>
#include <stdlib.h>

#include <iostream>
#include<stdlib.h>
#include<fstream>
#include<string>
#include "MeSocket.h"

class AFX_EXT_CLASS CMeSocketClient : public CMeSocket
{
public:
	CMeSocketClient();
	~CMeSocketClient();
public:
	char m_cIpDevc32[32];// ip_addr[32];
	int m_nPortDevc;
	sockaddr_in m_adrDevc;	//device is wifi-shield/Cyton 
	
	char m_cIpHost32[32];// ip_addr[32];
	int m_nPortHost;
	sockaddr_in m_adrHost;	//host is computer, phone 

	SOCKET		m_sockHostClient2Devc; // connect_socket;  Connect;

public:
	static int get_local_ip_addr(char *connect_ip, int port, char *local_ip);
	sockaddr_in* getIpAdrsLocal(char *connect_ip, int port);
	sockaddr_in* getIpAdrsLocal(sockaddr_in& sockAdrsRemote);

	int adrs2IpStrPort(sockaddr_in& adrs, char*& pcIp, int& nPort);
public:
	int setPort2Adrs(PSOCKADDR pAds, USHORT port);
	int shutdownSend();
	int isReady4Stream();
};

/*
Value	Type	Description
SO_BROADCAST	BOOL	Configures a socket for sending broadcast data.
SO_CONDITIONAL_ACCEPT	BOOL	Enables incoming connections are to be accepted or rejected by the application, not by the protocol stack.
SO_DEBUG	BOOL	Enables debug output. Microsoft providers currently do not output any debug information.
SO_DONTLINGER	BOOL	Does not block close waiting for unsent data to be sent. Setting this option is equivalent to setting SO_LINGER with l_onoff set to zero.
SO_DONTROUTE	BOOL	Sets whether outgoing data should be sent on interface the socket is bound to and not a routed on some other interface. This option is not supported on ATM sockets (results in an error).
SO_GROUP_PRIORITY	int	Reserved.
SO_KEEPALIVE	BOOL	Enables sending keep-alive packets for a socket connection. Not supported on ATM sockets (results in an error).
SO_LINGER	LINGER	Lingers on close if unsent data is present.
SO_OOBINLINE	BOOL	Indicates that out-of-bound data should be returned in-line with regular data. This option is only valid for connection-oriented protocols that support out-of-band data. For a discussion of this topic, see Protocol Independent Out-Of-band Data.
SO_RCVBUF	int	Specifies the total per-socket buffer space reserved for receives.
SO_REUSEADDR	BOOL	Allows the socket to be bound to an address that is already in use. For more information, see bind. Not applicable on ATM sockets.
SO_EXCLUSIVEADDRUSE	BOOL	Enables a socket to be bound for exclusive access. Does not require administrative privilege.
SO_RCVTIMEO	DWORD	Sets the timeout, in milliseconds, for blocking receive calls.
SO_SNDBUF	int	Specifies the total per-socket buffer space reserved for sends.
SO_SNDTIMEO	DWORD	The timeout, in milliseconds, for blocking send calls.
SO_UPDATE_ACCEPT_CONTEXT	int	Updates the accepting socket with the context of the listening socket.
PVD_CONFIG	Service Provider Dependent	This object stores the configuration information for the service provider associated with socket s. The exact format of this data structure is service provider specific.

For more complete and detailed information about socket options for level = SOL_SOCKET, see SOL_SOCKET Socket Options.

level = IPPROTO_TCP

TABLE 3
Value	Type	Description
TCP_NODELAY	BOOL	Disables the Nagle algorithm for send coalescing.This socket option is included for backward compatibility with Windows Sockets 1.1

For more complete and detailed information about socket options for level = IPPROTO_TCP, see IPPROTO_TCP Socket Options.

level = NSPROTO_IPX

TABLE 4
Value	Type	Description
IPX_PTYPE	int	Sets the IPX packet type.
IPX_FILTERPTYPE	int	Sets the receive filter packet type
IPX_STOPFILTERPTYPE	int	Stops filtering the filter type set with IPX_FILTERTYPE
IPX_DSTYPE	int	Sets the value of the data stream field in the SPX header on every packet sent.
IPX_EXTENDED_ADDRESS	BOOL	Sets whether extended addressing is enabled.
IPX_RECVHDR	BOOL	Sets whether the protocol header is sent up on all receive headers.
IPX_RECEIVE_BROADCAST	BOOL	Indicates broadcast packets are likely on the socket. Set to TRUE by default. Applications that do not use broadcasts should set this to FALSE for better system performance.
IPX_IMMEDIATESPXACK	BOOL	Directs SPX connections not to delay before sending an ACK. Applications without back-and-forth traffic should set this to TRUE to increase performance.

For more complete and detailed information about socket options for level = NSPROTO_IPX, see NSPROTO_IPX Socket Options.

BSD options not supported for setsockopt are shown in the following table.

TABLE 5
Value	Type	Description
SO_ACCEPTCONN	BOOL	Returns whether a socket is in listening mode. This option is only Valid for connection-oriented protocols. This socket option is not supported for the setting.
SO_RCVLOWAT	int	A socket option from BSD UNIX included for backward compatibility. This option sets the minimum number of bytes to process for socket input operations.
SO_SNDLOWAT	int	A socket option from BSD UNIX included for backward compatibility. This option sets the minimum number of bytes to process for socket output operations.
SO_TYPE	int	Returns the socket type for the given socket (SOCK_STREAM or SOCK_DGRAM, for example This socket option is not supported for the setting the socket type.


*/


 //	LPFN_WSARECVMSG GetWSARecvMsgFunctionPointer();
	//LPFN_WSASENDMSG GetWSASendMsgFunctionPointer();

//LPFN_WSARECVMSG CMeSocketClient::GetWSARecvMsgFunctionPointer()
	//{
	//	LPFN_WSARECVMSG     lpfnWSARecvMsg = NULL;
	//	GUID                guidWSARecvMsg = WSAID_WSARECVMSG;
	//	SOCKET              sock = INVALID_SOCKET;
	//	DWORD               dwBytes = 0;

//sock = socket(AF_INET, SOCK_DGRAM, 0);

	//	if (SOCKET_ERROR == WSAIoctl(sock,
	//		SIO_GET_EXTENSION_FUNCTION_POINTER,
	//		&guidWSARecvMsg,
	//		sizeof(guidWSARecvMsg),
	//		&lpfnWSARecvMsg,
	//		sizeof(lpfnWSARecvMsg),
	//		&dwBytes,
	//		NULL,
	//		NULL
	//		)) {
	//		TRACEERR("WSAIoctl SIO_GET_EXTENSION_FUNCTION_POINTER");
	//		return NULL;
	//	}

	//	return lpfnWSARecvMsg;
	//}


	//LPFN_WSASENDMSG CMeSocketClient::GetWSASendMsgFunctionPointer()
	//{
	//	LPFN_WSASENDMSG     lpfnWSASendMsg = NULL;
	//	GUID                guidWSASendMsg = WSAID_WSASENDMSG;
	//	SOCKET              sock = INVALID_SOCKET;
	//	DWORD               dwBytes = 0;

	//	sock = socket(AF_INET, SOCK_DGRAM, 0);

	//	if (SOCKET_ERROR == WSAIoctl(sock,
	//		SIO_GET_EXTENSION_FUNCTION_POINTER,
	//		&guidWSASendMsg,
	//		sizeof(guidWSASendMsg),
	//		&lpfnWSASendMsg,
	//		sizeof(lpfnWSASendMsg),
	//		&dwBytes,
	//		NULL,
	//		NULL
	//		)) {
	//		TRACEERR("WSAIoctl SIO_GET_EXTENSION_FUNCTION_POINTER");
	//		CLOSESOCK(sock);
	//		return NULL;
	//	}

	//	CLOSESOCK(sock);
	//	return lpfnWSASendMsg;
	//}

/*
int sendMsg(struct msghdr& msg);

int CMeSocketClient::sendMsg(struct msghdr& msg)
{
int    rc, len;
int    worker_sd, pass_sd;
char   buffer[80];
struct iovec   iov[1];
//struct msghdr  msg;
msghdr ms;
/*************************************************/
/* One of the socket descriptors that was        */
/* returned by socketpair(), is passed to this   */
/* worker job as descriptor 0.                   */
/*************************************************/
//worker_sd = 0;
//
///*************************************************/
///* Initialize message header structure           */
///*************************************************/
//memset(&msg, 0, sizeof(msg));
//memset(iov, 0, sizeof(iov));
//
///*************************************************/
///* The recvmsg() call will NOT block unless a    */
///* non-zero length data buffer is specified      */
///*************************************************/
//iov[0].iov_base = buffer;
//iov[0].iov_len = sizeof(buffer);
//msg.msg_iov = iov;
//msg.msg_iovlen = 1;
//
///*************************************************/
///* Fill in the msg_accrights fields so that we   */
///* can receive the descriptor                    */
///*************************************************/
//msg.msg_accrights = (char *)&pass_sd;
//msg.msg_accrightslen = sizeof(pass_sd);
//
///*************************************************/
///* Wait for the descriptor to arrive             */
///*************************************************/
//printf("Waiting on recvmsg\n");
//rc = recvmsg(worker_sd, &msg, 0);
//if (rc < 0) {
//	perror("recvmsg() failed");
//	close(worker_sd);
//	exit(-1);
//} else if (msg.msg_accrightslen <= 0) {
//	printf("Descriptor was not received\n");
//	close(worker_sd);
//	exit(-1);
//} else {
//	printf("Received descriptor = %d\n", pass_sd);
//}
//
///*************************************************/
///* Receive a message from the client             */
///*************************************************/
//printf("Wait for client to send us a message\n");
//rc = recv(pass_sd, buffer, sizeof(buffer), 0);
//if (rc <= 0) {
//	perror("recv() failed");
//	close(worker_sd);
//	close(pass_sd);
//	exit(-1);
//}
//printf("<%s>\n", buffer);
//
///*************************************************/
///* Echo the data back to the client              */
///*************************************************/
//printf("Echo it back\n");
//len = rc;
//rc = send(pass_sd, buffer, len, 0);
//if (rc <= 0) {
//	perror("send() failed");
//	close(worker_sd);
//	close(pass_sd);
//	exit(-1);
//}
//
///*************************************************/
///* Close down the descriptors                    */
///*************************************************/
//close(worker_sd);
//close(pass_sd);
//return false;
//}


//*/

