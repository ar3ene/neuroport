// ListAcqMagsensorxj.cpp : implementation file
//

#include "stdafx.h"
#include "ListAcqMagsensorxj.h"
#include "DlgAcqMagsensorSetup.h"

// CListAcqMagsensorxj

IMPLEMENT_DYNAMIC(CListAcqMagsensorxj, CListAcqMagsensor)

CListAcqMagsensorxj::CListAcqMagsensorxj()
{

}

CListAcqMagsensorxj::~CListAcqMagsensorxj()
{
}


BEGIN_MESSAGE_MAP(CListAcqMagsensorxj, CListAcqMagsensor)
	ON_WM_LBUTTONDBLCLK()

END_MESSAGE_MAP()



// CListAcqMagsensorxj message handlers


void CListAcqMagsensorxj::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	CDlgAcqMagsensorSetup dlgSS;
	dlgSS.m_pMEGData9File = m_pMegData;
	dlgSS.m_pMDTrial = this->m_pMDTrial;

	if (IDOK == dlgSS.DoModal()) {
		this->updateListSensor();

	}

	CListAcqMagsensor::OnLButtonDblClk(nFlags, point);
	//
}

