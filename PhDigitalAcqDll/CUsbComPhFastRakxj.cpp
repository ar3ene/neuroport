// CUsbComPhFastRakxj.cpp : implementation file
//

#include "pch.h"
#include "CUsbComPhFastRakxj.h"


// CUsbComPhFastRakxj

CUsbComPhFastRakxj::CUsbComPhFastRakxj()
{
}

CUsbComPhFastRakxj::~CUsbComPhFastRakxj()
{
}

int CUsbComPhFastRakxj::set4ClickRead()
{
	//this->m_pDlgParent = NULL; //disreference;
	this->Connect();
	this->StopCapture();
	this->StopCaptureTimer();
	this->StopCont();
	this->StopStyPno();
	return m_bCnxReady;

}


int CUsbComPhFastRakxj::set4StylusSend(CDialog* pDlgParent)
{
	m_pDlgParent = pDlgParent;
	this->Connect();
	this->StopCapture();
	this->StopCaptureTimer();
	this->StopCont();

	this->StartStyPno();

	return m_bCnxReady;
}


int CUsbComPhFastRakxj::set4ContinueReceive(CDialog* pDlgParent)
{
	m_pDlgParent = pDlgParent;
	this->Connect();
	this->StopCapture();
	this->StopCaptureTimer();
	this->StopStyPno();
 
	this->StartCont();

	return m_bCnxReady;

}


int CUsbComPhFastRakxj::onOneRead()
{
	CString msg;
	if (m_dwStationMap == 0)
	{
		UpdateStationMap();
	}

	//m_pDev->ReadSinglePno( m_hWnd );
	PBYTE pBuf = 0;
	DWORD dwSize = 0;
	if (m_pDev->ReadSinglePnoBuf(pBuf, dwSize))
	{
		startParsePnoBuf(pBuf, dwSize, true);
	}
	AddResultMsg(_T("Read Single Polhemus dataset \n"));

	return 0;
}


int CUsbComPhFastRakxj::OnToggleContinuousRead()
{
	ToggleCont();

	updateData(FALSE);

	return 0;
}


int CUsbComPhFastRakxj::onToggleStylusSend()
{
	ToggleStyPno();

	updateData(FALSE);
	return 0;
}


int CUsbComPhFastRakxj::onToggleCapture()
{
	updateData(TRUE);
	ToggleCapture();
	return 0;
}


int CUsbComPhFastRakxj::onGetLastData()
{
	PBYTE pBuf;
	DWORD dwSize;

	if (!(m_pDev->LastPnoPtr(pBuf, dwSize)))
	{
		AddResultMsg(CString(_T("Get Last dataset: none \n")));
	} else if (pBuf != m_pLastBuf)
	{
		startParsePnoBuf(pBuf, dwSize, true);
		m_pLastBuf = pBuf;
		AddResultMsg(CString(_T("Get and parse last data..\n")));
	}

	//EnableButtons();
	updateData(false);
	return 0;
}
