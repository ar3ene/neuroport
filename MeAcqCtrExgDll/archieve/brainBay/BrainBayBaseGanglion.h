#pragma once
#include "BrainBayBase.h"
#include "BrainBayGlobal.h"

typedef unsigned char	Uint8;
typedef signed char	Sint8;
typedef unsigned short	Uint16;
typedef signed short	Sint16;
typedef unsigned int	Uint32;
typedef signed int	Sint32;

typedef struct IPaddress{
	Uint32 host;			/* 32-bit IPv4 host address */
	Uint16 port;			/* 16-bit protocol port */
} IPaddress;

typedef struct _TCPsocket *TCPsocket;
typedef struct _SDLNet_SocketSet *SDLNet_SocketSet;


class CBrainBayBaseGanglion : public CBrainBayBase {
public:
	CBrainBayBaseGanglion();
	CBrainBayBaseGanglion(int num);
	~CBrainBayBaseGanglion();
protected:
	DWORD dwRead, dwWritten;

public:
	char  archivefile[256];
	char  device[100];
	HANDLE filehandle;
	int  filemode;
	long filelength;

public:
	void update_channelinfo(void);
	void session_reset(void);
	void session_start(void);
	void session_stop(void);
	long session_length(void);
	void session_pos(long pos);
	void work(void);
	void make_dialog(void);
	void load(HANDLE hFile);
	void save(HANDLE hFile);

};

