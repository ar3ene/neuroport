#pragma once
#include "MegSerialPort05Event.h"

class   AFX_EXT_CLASS CMegSerialPort08Eeg : public CMegSerialPort07Xevent {
public:
	CMegSerialPort08Eeg();
	~CMegSerialPort08Eeg();
public:
	int setupCom4Eeg(const DWORD nBaudrate);
	int setupCom4OpenBci();
};

