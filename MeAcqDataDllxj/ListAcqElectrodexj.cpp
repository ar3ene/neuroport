// ListAcqElectrodexj.cpp : implementation file
//

#include "stdafx.h"
#include "ListAcqElectrodexj.h"
#include "DlgAcqEegManager.h"

IMPLEMENT_DYNAMIC(CListAcqElectrodexj, CListAcqElectrode)

CListAcqElectrodexj::CListAcqElectrodexj()
{

}

CListAcqElectrodexj::~CListAcqElectrodexj()
{
}


BEGIN_MESSAGE_MAP(CListAcqElectrodexj, CListAcqElectrode)
	ON_WM_LBUTTONDBLCLK()
END_MESSAGE_MAP()


void CListAcqElectrodexj::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	if (!m_pDlgEegManager) return;
	CDlgAcqEegManager* pDlgSeM = (CDlgAcqEegManager*)m_pDlgEegManager;
	if (pDlgSeM) {
		pDlgSeM->OnMedSensorEdit();
	}
	CListAcqElectrode::OnLButtonDblClk(nFlags, point);

	//CDlgEegElectrodeSetup dlgSS;
	//dlgSS.m_pMEGData9File = this->m_pMegData;
	//dlgSS.m_pMDTrial = this->m_pMDTrial;
	//if (IDOK == dlgSS.DoModal()){
	//	this->updateListElectrode();
	//}

}

