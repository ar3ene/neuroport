// SPReadDataSet.cpp: implementation of the CSPReadDataSet class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SPReadDataSet.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////


CSPReadDataSet::CSPReadDataSet()
{
	this->m_dwDataSize = 0;
	this->m_dwDataSizeMax = MAX_READINFUFF;

	this->m_pDataBuff = (char *)::malloc(MAX_READINFUFF);
	::memset(m_pDataBuff, 0, MAX_READINFUFF);


}

CSPReadDataSet::~CSPReadDataSet()
{

}

char* CSPReadDataSet::getDataPt()
{
	if(this->m_dwDataSize >= this->m_dwDataSizeMax){
		::AfxMessageBox(_T("Serial port read in buffer has full\n"));
		return NULL;
	}
	return &m_pDataBuff[m_dwDataSize];
}

int CSPReadDataSet::bookBuff(const DWORD p_dwToRead)
{
	if((m_dwDataSize + p_dwToRead) >= m_dwDataSizeMax){
		::AfxMessageBox(_T("Read data set buff exhausted\n"));
		return false;
	}
	return true;
}
