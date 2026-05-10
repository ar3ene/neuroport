#pragma once
#include "FaceMegSerialPort09File.h"

class  AFX_EXT_CLASS   CFaceMegSerialPortxj : public CFaceMegSerialPort09File {
public:
	CFaceMegSerialPortxj();
	~CFaceMegSerialPortxj();
public:
	CMegSerialPortxj* showDlgSerialPortManagerMC(CDialog* pDlgParent);
	CDialog* showDlgSerialPortManagerS(CDialog* pDlgParent);
};

