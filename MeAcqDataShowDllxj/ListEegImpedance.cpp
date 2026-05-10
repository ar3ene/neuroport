// ListEegImpedance.cpp : implementation file
//

#include "stdafx.h"
#include "ListEegImpedance.h"


// CListEegImpedance

IMPLEMENT_DYNAMIC(CListEegImpedance, CListBox)

CListEegImpedance::CListEegImpedance()
: m_pTrial(NULL)
{

}

CListEegImpedance::~CListEegImpedance()
{
}


BEGIN_MESSAGE_MAP(CListEegImpedance, CListBox)
END_MESSAGE_MAP()



// CListEegImpedance message handlers




double CListEegImpedance::convertImpedance2grade(double dMeaImp)
{
	//the following impedance adjustment calculations were derived using empirical values from resistors between 1,2,3,4,REF-->D_G
	float _target;

	//V1 -- more accurate for lower impedances (< 22kOhcm) -> y = 0.0034x^3 - 0.1443x^2 + 3.1324x - 10.59
	if (dMeaImp <= 22) {
		// _target = (0.0004)*(pow(dMeaImp,3)) - (0.0262)*(pow(dMeaImp,2)) + (1.8349)*(dMeaImp) - 6.6006;
		_target = (0.0034)*(pow(dMeaImp, 3)) - (0.1443)*(pow(dMeaImp, 2)) + (3.1324)*(dMeaImp)-10.59;
	}
	//V2 -- more accurate for higher impedances (> 22kOhm) -> y = 0.000009x^4 - 0.001x^3 + 0.0409x^2 + 0.6445x - 1
	else {
		_target = (0.000009)*(pow(dMeaImp, 4)) - (0.001)*pow(dMeaImp, 3) + (0.0409)*(pow(dMeaImp, 2)) + (0.6445)*(pow(dMeaImp, 1)) - 1;
	}

	return _target;
}
void CListEegImpedance::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	if ((int)lpDrawItemStruct->itemID < 0)
		return;

	CDC* pDC = CDC::FromHandle(lpDrawItemStruct->hDC);

	COLORREF crText;
	CString sText;
	COLORREF crNorm = (COLORREF)lpDrawItemStruct->itemData;		// Color information is in item data.
	COLORREF crHilite = RGB(255 - GetRValue(crNorm), 255 - GetGValue(crNorm), 255 - GetBValue(crNorm));

	// If item has been selected, draw the highlight rectangle using the item's color.
	if ((lpDrawItemStruct->itemState & ODS_SELECTED) &&
		(lpDrawItemStruct->itemAction & (ODA_SELECT | ODA_DRAWENTIRE))) {
		CBrush brush(crNorm);
		pDC->FillRect(&lpDrawItemStruct->rcItem, &brush);
	}

	// If item has been deselected, draw the rectangle using the window color.
	if (!(lpDrawItemStruct->itemState & ODS_SELECTED) && (lpDrawItemStruct->itemAction & ODA_SELECT)) {
		CBrush brush(::GetSysColor(COLOR_WINDOW));
		pDC->FillRect(&lpDrawItemStruct->rcItem, &brush);
	}

	// If item has focus, draw the focus rect.
	if ((lpDrawItemStruct->itemAction & ODA_FOCUS) && (lpDrawItemStruct->itemState & ODS_FOCUS))
		pDC->DrawFocusRect(&lpDrawItemStruct->rcItem);

	// If item does not have focus, redraw (erase) the focus rect.
	if ((lpDrawItemStruct->itemAction & ODA_FOCUS) && !(lpDrawItemStruct->itemState & ODS_FOCUS))
		pDC->DrawFocusRect(&lpDrawItemStruct->rcItem);


	// Set the background mode to TRANSPARENT to draw the text.
	int nBkMode = pDC->SetBkMode(TRANSPARENT);

	// If the item's color information is set, use the highlight color
	// gray text color, or normal color for the text.
	if (lpDrawItemStruct->itemData) {
		if (lpDrawItemStruct->itemState & ODS_SELECTED)
			crText = pDC->SetTextColor(crHilite);
		else if (lpDrawItemStruct->itemState & ODS_DISABLED)
			crText = pDC->SetTextColor(::GetSysColor(COLOR_GRAYTEXT));
		else
			crText = pDC->SetTextColor(crNorm);
	}
	// Else the item's color information is not set, so use the
	// system colors for the text.
	else {
		if (lpDrawItemStruct->itemState & ODS_SELECTED)
			crText = pDC->SetTextColor(::GetSysColor(COLOR_HIGHLIGHTTEXT));
		else if (lpDrawItemStruct->itemState & ODS_DISABLED)
			crText = pDC->SetTextColor(::GetSysColor(COLOR_GRAYTEXT));
		else
			crText = pDC->SetTextColor(::GetSysColor(COLOR_WINDOWTEXT));
	}


	// Get and display item text.
	GetText(lpDrawItemStruct->itemID, sText);
	CRect rect = lpDrawItemStruct->rcItem;

	// Setup the text format.
	UINT nFormat = DT_LEFT | DT_SINGLELINE | DT_VCENTER;
	if (GetStyle() & LBS_USETABSTOPS)
		nFormat |= DT_EXPANDTABS;

	// Calculate the rectangle size before drawing the text.
	pDC->DrawText(sText, -1, &rect, nFormat | DT_CALCRECT);
	pDC->DrawText(sText, -1, &rect, nFormat);

	pDC->SetTextColor(crText);
	pDC->SetBkMode(nBkMode);

}

void CListEegImpedance::MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct)
{

	lpMeasureItemStruct->itemHeight = ::GetSystemMetrics(SM_CYMENUCHECK);
}

int CListEegImpedance::updateTrialChnl(CMeAcqTrialxj* pTrial)
{
	if (pTrial) {
		m_pTrial = pTrial;
	}
	if (!m_pTrial) return false;

	const int atc = m_pTrial->getTotalChannel();
	if (atc <= 0) return false;
	CMeAcgChannelxj **chdt = m_pTrial->getAllChannelPt();
	if (!chdt) return false;//continue;

	CString s;
	for (int n = 0; n < atc; n++) {
		if (!chdt[n]->isEEGChannel()) continue;

		s.Format(_T("<%d> %s"), n, chdt[n]->m_sNameShow);

		int nID = this->AddString(s);
		COLORREF color = impdnc2color(chdt[n]->m_dEegImpOhm[0]);
		if (nID >= 0) {
			this->SetItemData(nID, color);
			chdt[n]->m_nEegEmpListID = nID;
		}
	}
 
	return true;
  
}


COLORREF CListEegImpedance::impdnc2color(double dImpdnc)
{


	return  RGB(255,0,0);
}
  