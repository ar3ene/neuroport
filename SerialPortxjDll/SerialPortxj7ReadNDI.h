#pragma once
#include "serialportxj5read1ol.h"
#include "SerialPortDefinexj.h"

/*
 * NDI Serial data formats
 */
#define COMM_8N1    0x00 
#define COMM_8N2	0x01
#define COMM_8O1	0x02
#define COMM_8O2	0x03
#define COMM_8E1	0x04
#define COMM_8E2	0x05

#define COMM_7N1 	0x06   
#define COMM_7N2	0x07
#define COMM_7O1	0x08 
#define COMM_7O2	0x09
#define COMM_7E1	0x0A 
#define COMM_7E2	0x0B




class   AFX_EXT_CLASS CSerialPortxj7ReadNDI :public CSerialPortxj6ReadOL
{
public:
	CSerialPortxj7ReadNDI(void);
	~CSerialPortxj7ReadNDI(void);

public:
	int openSerialPort4NDI(int nPort, unsigned long ulBaudRate, unsigned int uFormat, bool bRtsCts, unsigned long ulSerBreakDelay);
	int setNdiFormat(unsigned int uFormat);
	int initNdiParamDefault(void);
	int setPort4NDI(unsigned long ulBaudRate, unsigned int uFormat, bool bRtsCts, unsigned long ulSerBreakDelay);
};
