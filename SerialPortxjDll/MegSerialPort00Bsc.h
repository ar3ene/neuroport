#pragma once
#include "MegSerialPort.h"
class   AFX_EXT_CLASS  CMegSerialPort00open : public CMegSerialPort {
public:
	CMegSerialPort00open();
	~CMegSerialPort00open();
public:
	int open4settings(); //build in settings;
	int openSync();
	int openOlp(); //Asynchronic
	int openSynRW(ATL::CAtlString sPort, BOOL bSilent);
	int openOlpRW(CString portName, BOOL bSilent);
	int openRW(CString portName, BOOL bSynWR, BOOL bSilent);

	int isOpen();
	int isOpenSyn();
	int isOpenOlp();


	int closeComDefORW();
	int closeComRead();
	int close();


	int breadDownCom();
};