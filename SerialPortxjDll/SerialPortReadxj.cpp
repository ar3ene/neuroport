// SerialPortReadxj.cpp: implementation of the CSerialPortReadxj class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SerialPortReadxj.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSerialPortReadxj::CSerialPortReadxj()
{
	this->m_pSPdefault = NULL;
	this->m_bIsReading = false;
	this->m_dwReadSizeCurnt = 0;
	this->m_dwReadSizeTotal = 0;
}

CSerialPortReadxj::~CSerialPortReadxj()
{

}

int CSerialPortReadxj::getReadInQueSize()
{
	if(m_pSPdefault == NULL) return false;

	this->m_pSPdefault->getComStat();
   // only try to read number of bytes in queue
   this->m_dwReadSizeTotal = m_pSPdefault->m_comStat.cbInQue ;
   //TRACE(_T("Read in queue:%d\n"), m_dwReadSizeTotal);
	return true;
}
