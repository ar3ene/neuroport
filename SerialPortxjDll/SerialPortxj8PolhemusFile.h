#pragma once
#include "serialportxj5read1ol1ph.h"

class   AFX_EXT_CLASS CSerialPortxj9File :public CSerialPortxj7ReadOLPolhemus
	
{
public:
	CSerialPortxj9File(void);
	~CSerialPortxj9File(void);
public:
	int serialize(CArchive &ar);
	int openDigiTrackSetting();
	int saveDigiTrackSetting();
private:
	int _01basicSerializeDcb(CArchive& ar);
	int _02basicSerializeComtime(CArchive& ar);
	int serialize20050808(CArchive& ar);
public:
};
