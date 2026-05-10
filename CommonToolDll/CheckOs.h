#pragma once
class   AFX_EXT_CLASS CCheckOs {
public:
	CCheckOs();
	~CCheckOs();
public:

	int check();
	int isXpNew();
	int traceOs();
	int process();
	int PrintModules(DWORD processID);
};

