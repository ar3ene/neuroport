// MegMarkerListxj.cpp: implementation of the CMarkerManagerxj class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "MarkerManagerxj.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

#include "DlgTrigManager.h"
#include "DlgTrigSetup.h"

CMarkerManagerxj::CMarkerManagerxj()
{
	this->m_nCurntMarkxj = -1;
	this->m_pDlgTrigManager = NULL;
}

CMarkerManagerxj::~CMarkerManagerxj()
{
	if(this->m_pDlgTrigManager){
		delete this->m_pDlgTrigManager;
		this->m_pDlgTrigManager = NULL;
	}

}

CMarkerManagerxj& CMarkerManagerxj::operator=(const CMarkerManagerxj& tm)
{
	this->cleanMarks();

	this->m_sName = tm.m_sName;
	this->m_trgScnParam = tm.m_trgScnParam;

	this->m_nCurntMarkxj = tm.m_nCurntMarkxj;
	int nTotal = tm.m_paTrigMarkxj.GetSize();
	for(int i = 0; i < nTotal; i++){
		CMarkerDataxj* pMM = (CMarkerDataxj* )tm.m_paTrigMarkxj.GetAt(i);
		if(pMM){
			CMarkerDataxj* pNew = new CMarkerDataxj();
			if(	pNew){
				*pNew = *pMM;
				this->m_paTrigMarkxj.Add(pNew);
			}
		}
	}
	return *this;

}

int CMarkerManagerxj::showTrigManager(CWnd* pView)
{

 	CDlgTrigManager *pSsd = NULL;
	if(!this->m_pDlgTrigManager){
		pSsd= new CDlgTrigManager();
		ASSERT(pSsd);
		pSsd->Create(IDD_TRIG_MANAGER);
		this->m_pDlgTrigManager = pSsd;
	}else{
		pSsd = (CDlgTrigManager *)this->m_pDlgTrigManager;
		ASSERT(pSsd);
	}
	if(pView){
		pSsd->m_pViewer = pView;
	}
	pSsd->m_pMarkerManagerFile = this;
	pSsd->ShowWindow(SW_SHOW);
	pSsd->_data2dlg();

	return true;
}


int CMarkerManagerxj::setupTrgClsMks(CMarkerDataxj& trigB, TrigScanParam* pTrgSP)
{
	CDlgTrigSetup dlgScanParam;
	dlgScanParam.m_pTrigparmxj = &trigB;//new CMarkerDataxj();
	dlgScanParam.m_pTrigSP = pTrgSP;//new CMarkerDataxj();
	if (IDOK == dlgScanParam.DoModal()) {

	} else {
		return false;
	}
	return true;
}

int CMarkerManagerxj::setupTrgClsMks1(CMarkerDataxj* pNewTrgclsMks)
{
	CDlgTrigSetup dlgScanParam;
	dlgScanParam.m_pTrigparmxj = pNewTrgclsMks;
	//dlgScanParam.m_pTrigSP = pTrgSP;//new CMarkerDataxj();
	if (IDOK == dlgScanParam.DoModal()) {

	} else {
		return false;
	}
	return true;
}
