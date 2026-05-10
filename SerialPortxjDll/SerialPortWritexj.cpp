// SerialPortWritexj.cpp: implementation of the CSerialPortWritexj class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SerialPortWritexj.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSerialPortWritexj::CSerialPortWritexj()
{
	this->m_pSPdefault = NULL;
	m_olWrite.hEvent = NULL;
	m_olWrite.Internal = 0;
	m_olWrite.InternalHigh = 0;
	m_olWrite.Offset = 0;
	m_olWrite.OffsetHigh = 0;

}

CSerialPortWritexj::~CSerialPortWritexj()
{

}
