#pragma once

#include "ListSerialPort4Me.h"

class CListSerialPort4Mexj : public CListSerialPort4Me
{
	DECLARE_DYNAMIC(CListSerialPort4Mexj)

public:
	CListSerialPort4Mexj();
	virtual ~CListSerialPort4Mexj();

protected:
	DECLARE_MESSAGE_MAP()

public:
	int setCurrentItemIndex(const int i);
	int removeAllSrPortItms();
	int updateListSrPortItem();

};


