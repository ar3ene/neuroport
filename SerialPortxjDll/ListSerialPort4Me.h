#pragma once
#include "FaceMegSerialPort09File.h"

class CListSerialPort4Me : public CListCtrl
{
	DECLARE_DYNAMIC(CListSerialPort4Me)

public:
	CListSerialPort4Me();
	virtual ~CListSerialPort4Me();

protected:
	DECLARE_MESSAGE_MAP()

public:
	CFaceMegSerialPort09File* m_pFaceMegSerialPort;
	CImageList *m_pImageList32;
	CImageList *m_pImageList16;

public:
	int initSrPortListCtlIcon();
	int fillColumnSrPortItem();
	int findSrPortItem(const int itm);
	int insertSrPortItem(const int i);
};


