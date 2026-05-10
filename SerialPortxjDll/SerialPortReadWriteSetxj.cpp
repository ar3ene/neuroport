// SerialPortReadWriteSetxj.cpp: implementation of the CSerialPortReadWriteSetxj class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SerialPortReadWriteSetxj.h"

#include "DlgSPcomstate.h" //by jing
#include "DlgSPset.h" //by jing
#include "DlgSPevtMask.h" //by jing
#include "DlgSPwaitEvtLog.h" //by jing
#include "DlgSPtimeoutSet.h" //by jing

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSerialPortReadWriteSetxj::CSerialPortReadWriteSetxj()
{

}

CSerialPortReadWriteSetxj::~CSerialPortReadWriteSetxj()
{

}

int CSerialPortReadWriteSetxj::openCom()
{
	return this->m_serialPortxj4Default.openComDefORW();

}

int CSerialPortReadWriteSetxj::flushSPbuff()
{
	return this->m_serialPortWritexj1OL.flushSPbuff();
}

int CSerialPortReadWriteSetxj::showSPcomstatInfoDlg()
{
	CDlgSPcomstate dlgComst;
	dlgComst.m_pSerialPortxj4Default = &this->m_serialPortxj4Default;

	if(dlgComst.DoModal() == IDOK){
		return true;
	}
	return false;
}

int CSerialPortReadWriteSetxj::showSPdcbSetDlg()
{
	CDlgSerialPortSetup dlgSPSet;
	dlgSPSet.m_pSerialPortxj4Default = &this->m_serialPortxj4Default;


	if(dlgSPSet.DoModal() == IDOK){
		return true;
	}
	return false;
}

int CSerialPortReadWriteSetxj::showSPevtmaskDlg()
{
	CDlgSPevtMask dlgEvtMask;
	dlgEvtMask.m_pSerialPortxj4Default = &this->m_serialPortxj4Default;
	if(IDOK == dlgEvtMask.DoModal()){
		return true;
	}
	return false;
}

int CSerialPortReadWriteSetxj::showSPevtwaitDlg()
{
	CDlgSPwaitEvtLog we;
	we.m_pSerialPortxj4Default = &this->m_serialPortxj4Default;

	if(IDOK == we.DoModal()){
		return true;
	}
	return false;
}

int CSerialPortReadWriteSetxj::showSPtimeSetDlg()
{
	CDlgSPtimeoutSet ts;
	ts.m_pSerialPortxj4Default = &this->m_serialPortxj4Default;

	if(IDOK == ts.DoModal()){
		return true;
	}
	return false;
}
