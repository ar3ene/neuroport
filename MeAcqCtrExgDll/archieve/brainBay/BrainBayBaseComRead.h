#pragma once
#include "BrainBayBase.h"
#define COMREADERBUFLEN 4096

class CBrainBayBaseComRead : public CBrainBayBase {
public:
	CBrainBayBaseComRead();
	CBrainBayBaseComRead(int num);
	~CBrainBayBaseComRead();
public:
	float input1;
	int mintime;
	int cnt;
	unsigned char act_value;
	HANDLE comdev;
	unsigned int baudrate, comport, connected;
	unsigned int inpos, outpos, received, processed, sent;
	unsigned char buffer[COMREADERBUFLEN];

	DWORD dwRead;

public:
	BOOL CBrainBayBaseComRead::SetupComPort(int port);
	BOOL CBrainBayBaseComRead::ReadComPort(HANDLE device, unsigned char * buffer, unsigned int pos, unsigned int maxlen);
	BOOL CBrainBayBaseComRead::WriteComPort(HANDLE device, unsigned char * data, unsigned int len);
	BOOL CBrainBayBaseComRead::BreakDownComPort(void);

	void make_dialog(void);

	void load(HANDLE hFile);

	void save(HANDLE hFile);

	void incoming_data(int port, float value);

	void work(void);


};

