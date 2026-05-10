#pragma once
#include "SerialPortxj5trigger.h"
class AFX_EXT_CLASS CSerialPortxj6TrigFile : public CSerialPortxj5trigger
{
public:
	CSerialPortxj6TrigFile();
	~CSerialPortxj6TrigFile();
public:
	int serializeTrig(CArchive &ar);

private:
	int serializeTrig20140821(CArchive &ar);
};

