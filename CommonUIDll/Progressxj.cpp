// Progressxj.cpp: implementation of the CProgressxj class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Progressxj.h"
#include "DlgProgressxj.h"	// Added by ClassView
//
//#ifdef _DEBUG
//#undef THIS_FILE
//static char THIS_FILE[]=__FILE__;
//#define new DEBUG_NEW
//#endif
//
////////////////////////////////////////////////////////////////////////
//// Construction/Destruction
////////////////////////////////////////////////////////////////////////

CProgressxj::CProgressxj()
: m_nCancel(false)
{
	this->m_pDlgProgressxj = NULL;
}

CProgressxj::~CProgressxj()
{
	if(this->m_pDlgProgressxj){
		this->m_pDlgProgressxj->ShowWindow(SW_HIDE);
		delete this->m_pDlgProgressxj;
		this->m_pDlgProgressxj = NULL;
	}
}

int CProgressxj::showProgress(CString sTitle)
{
	CDlgProgressxj* pDP = NULL;
	if(!this->m_pDlgProgressxj){
		pDP = new CDlgProgressxj();
		pDP->Create(IDD_PROGRESSXJ);
		this->m_pDlgProgressxj = pDP;
	}else{
		pDP = (CDlgProgressxj* )this->m_pDlgProgressxj;
	}
	if(!pDP) return false;

	this->m_nCancel = false;
	//pDP->m_pnCancel = &this->m_nCancel;
	pDP->SetWindowText(sTitle);

	return pDP->ShowWindow(SW_SHOW);

}

int CProgressxj::setRange(int lower, int high)
{
	if(this->m_pDlgProgressxj){
		CDlgProgressxj* pDP = (CDlgProgressxj* )this->m_pDlgProgressxj;
		if(pDP){
			 pDP->setRange(lower, high);
		}
		m_pDlgProgressxj->PostMessage(WMU_PROGRESSXJ_RNG);
		//pDP->SendMessage(WMU_PROGRESSXJ_RNG);
	}
	return false;
}

int CProgressxj::setPosition(int pos)
{
	if(this->m_pDlgProgressxj){
		if(this->m_pDlgProgressxj->IsWindowVisible()){
			CDlgProgressxj* pDP = (CDlgProgressxj* )this->m_pDlgProgressxj;
			if(pDP){
				pDP->setPosition(pos);//m_nPositCrnt = pos;
			}
			m_pDlgProgressxj->PostMessage(WMU_PROGRESSXJ_CRNT);
			//m_pDlgProgressxj->SendMessage(WMU_PROGRESSXJ_CRNT);
		}
	}
	return false;
	//if(this->m_pDlgProgressxj){
	//	CDlgProgressxj* pDP = (CDlgProgressxj* )this->m_pDlgProgressxj;
	//	if(pDP){
	//		return pDP->setPosition(pos);
	//	}
	//}
	//return false;
	/*
	if(this->m_pDlgProgressxj){
		this->m_pDlgProgressxj->setPosition(pos);
	}*/
}
