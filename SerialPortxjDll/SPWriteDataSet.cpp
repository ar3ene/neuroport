// SPWriteDataSet.cpp: implementation of the CSPWriteDataSet class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SPWriteDataSet.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSPWriteDataSet::CSPWriteDataSet()
{
	this->m_dwWriteSize = 0;
	this->m_dwWriteSizeMax = MAX_WRITEBUFF;

	this->m_pWriteBuff =(char *)::malloc(MAX_WRITEBUFF);
	::memset(m_pWriteBuff,0, MAX_WRITEBUFF);

}

CSPWriteDataSet::~CSPWriteDataSet()
{

}
