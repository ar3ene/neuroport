#pragma once
#include "MeMulticast.h"
class  AFX_EXT_CLASS CMeMulticast02Operation : public CMeMulticast {
public:
	CMeMulticast02Operation();
	~CMeMulticast02Operation();
public:

public:
	int              PrintAddress(SOCKADDR *sa, int salen);
	int              FormatAddress(SOCKADDR *sa, int salen, char *addrbuf, int addrbuflen);
	struct addrinfo *ResolveAddress(char *addr, char *port, int af, int type, int proto);

public:
	int usage(char *progname);
	void ValidateArgs(int argc, char **argv);
	int SetSendInterface(SOCKET s, struct addrinfo *iface);
	int AddReceiveInterface(SOCKET s, struct addrinfo *iface);
	int SetMulticastTtl(SOCKET s, int af, int ttl);
	int SetFecParameters(SOCKET s, int blocksize, int groupsize, int ondemand, int proactive);
	int SetWindowSize(SOCKET s, int windowsize, int windowtime, int windowrate);
	int SetLateJoin(SOCKET s, int latejoin);
public:
	int testMulticast(int argc, char **argv);


};

