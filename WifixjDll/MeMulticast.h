#pragma once
#include <winsock2.h>
#include <Ws2tcpip.h>
#include <mswsock.h>
#include <string>

#define u_int32 UINT32  // Unix uses u_int32

// Need to link with Ws2_32.lib
#pragma comment (lib, "Ws2_32.lib")
#define MSGBUFSIZE 256
#define MAXBUFSIZE 65536 // Max UDP Packet size is 64 Kbyte

static char mWifiShieldOpenBci[] = "M-SEARCH * HTTP/1.1\r\n"\
"HOST: 239.255.255.250:1900\r\n"\
"MAN: ssdp:discover\r\n"\
"ST: urn:schemas-upnp-org:device:Basic:1\r\n"\
"MX: 3\r\n"\
"\r\n\r\n"; // "USER-AGENT: RTLINUX/5.0 UDAP/2.0 printer/4\r\n\r\n";

 static char WIFISHIELD_UUID[] = "38323636-4558-4dda-9188-cda0e645c92a";
 static CStringA WIFISHIELD_UUIDs = "38323636-4558-4dda-9188-cda0e645c92a";

class AFX_EXT_CLASS CMeMulticast
{
public:
	CMeMulticast();
	~CMeMulticast();
public:
	int m_bMulticastListen;
	unsigned int m_uSocketTimeOut;
	int m_nTrials;

public:
	int	 join_source_group(int sd, u_int32 grpaddr, u_int32 srcaddr, u_int32 iaddr);	 /* OUT: whatever setsockopt() returns */
	int  leave_source_group(int sd, u_int32 grpaddr, u_int32 srcaddr, u_int32 iaddr);

 	int broadcasetServerListener(const char* pcIpAdrs, int nPort = 4096);
	int broadCasetClientSpeaker(const char* pcIpAdrs = "226.0.0.1", int nPort = 4096);

	int multicastListener(const char* pcAdrsGroup="239.255.255.250", int nPort=1900);
	int multicastSender(const char* pcAdrsGroup, int nPort);
	int multicasetServerListener(const char* pcIpAdrs, int nPort = 4096);
	int multiCasetClientSpeaker(const char* pcIpAdrs = "226.0.0.1", int nPort = 4096);
};


/*
multicast traffic is handled at the transport layer with UDP, 
as TCP provides point-to-point connections, not feasibles for multicast traffic.

There are some special multicast groups, say "well known multicast groups", 
you should not use in your particular applications due the special purpose they are destined to:

224.0.0.1 is the all-hosts group. If you ping that group, all multicast capable hosts on the network should answer, as every multicast capable host must join that group at start-up on all it's multicast capable interfaces.
224.0.0.2 is the all-routers group. All multicast routers must join that group on all it's multicast capable interfaces.
224.0.0.4 is the all DVMRP routers,
224.0.0.5 the all OSPF routers, 
224.0.013 the all PIM routers, etc.

All this special multicast groups are regularly published in the "Assigned Numbers" RFC.

In any case, range 224.0.0.0 through 224.0.0.255 is reserved for local purposes
(as administrative and maintenance tasks) and datagrams destined to them are never forwarded by multicast routers.
Similarly, the range 239.0.0.0 to 239.255.255.255 has been reserved for "administrative scoping"
(see section 2.3.1 for information on administrative scoping).


A list of TTL thresholds and their associated scope follows:
TTL     Scope
----------------------------------------------------------------------
0    Restricted to the same host. Won't be output by any interface.
1    Restricted to the same subnet. Won't be forwarded by a router.
<32         Restricted to the same site, organization or department.
<64 Restricted to the same region.
<128 Restricted to the same continent.
<255 Unrestricted in scope. Global.

"pinging" 224.0.0.1 returns all hosts in the network that have multicast enabled.
01-00-5e-00-00-00 to 01-00-5e-ff-ff-ff (hex) contains data for a multicast group

https://tldp.org/HOWTO/Multicast-HOWTO.html#toc12
https://www.winsocketdotnetworkprogramming.com/winsock2programming/winsock2codedownload2.html
*/
