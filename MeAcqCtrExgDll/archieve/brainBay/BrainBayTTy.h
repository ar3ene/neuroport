#pragma once

#include "BrainBayDefs.h"

int    write_to_comport(unsigned char byte);
int    write_to_comport(unsigned char * buf, int len);
void   write_CString_to_comport(char * s);
BOOL   SetupCommPort(int);
BOOL   BreakDownCommPort(void);
DWORD  WINAPI ReaderProc(LPVOID);
DWORD  WINAPI WriterProc(LPVOID);


class CBrainBayTTy {
public:
	CBrainBayTTy();
	~CBrainBayTTy();
};

