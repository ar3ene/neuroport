#pragma once
#include "MegSerialPort10File.h"
class   AFX_EXT_CLASS CMegSerialPortxj : public CMegSerialPort10File {
public:
	CMegSerialPortxj();
	CMegSerialPortxj(const CString sPortName);
	~CMegSerialPortxj();
public:
	int getCurrentAllSpInfo();
	int traceCurrentAllSPInfo();

};

