// ListSerialPort4Mexj.cpp : implementation file
//

#include "stdafx.h"
#include "ListSerialPort4Mexj.h"


// CListSerialPort4Mexj

IMPLEMENT_DYNAMIC(CListSerialPort4Mexj, CListSerialPort4Me)

CListSerialPort4Mexj::CListSerialPort4Mexj()
{

}

CListSerialPort4Mexj::~CListSerialPort4Mexj()
{
}


BEGIN_MESSAGE_MAP(CListSerialPort4Mexj, CListSerialPort4Me)

END_MESSAGE_MAP()


int CListSerialPort4Mexj::updateListSrPortItem()
{
	if (!this->m_pFaceMegSerialPort) return false;
	this->removeAllSrPortItms();
	int nTS = this->m_pFaceMegSerialPort->m_paSerialPort.GetSize();
	for (int i = 0; i < nTS; i++) {
		if (!this->insertSrPortItem(i)) return false;
	}
	this->SetExtendedStyle(LVS_EX_TRACKSELECT | LVS_EX_ONECLICKACTIVATE);

	return true;
}

int CListSerialPort4Mexj::removeAllSrPortItms()
{
	if (!this->DeleteAllItems()) {
		::AfxMessageBox(_T("Clean all items error"));
		return false;
	}
	return true;
}

int CListSerialPort4Mexj::setCurrentItemIndex(const int i)
{
	if (!m_pFaceMegSerialPort) return false;
	return this->m_pFaceMegSerialPort->setCurrentSerialPort(i);
	//return true;

}

