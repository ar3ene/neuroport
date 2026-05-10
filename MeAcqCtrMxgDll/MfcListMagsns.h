#pragma once

#include "QuSpinDriver09Acq.h"
#include "resource.h"

class CMfcListMagsns : public CMFCListCtrl
{
	DECLARE_DYNAMIC(CMfcListMagsns)

public:
	CMfcListMagsns();
	virtual ~CMfcListMagsns();

protected:
	DECLARE_MESSAGE_MAP()
public:
public:
	CQuSpinDriver09Acq* m_pQspnDriver;
	CImageList *m_pImageList32;
	CImageList *m_pImageList16;

public:
	int initSrPortListCtlIcon();
	int fillColumnSrPortItem();
	int findSrPortItem(const int itm);
	int insertSrPortItem(const int i);
	int updateItemData(const int i);

public:
	virtual COLORREF OnGetCellBkColor(int nRow, int nColumn);
	virtual COLORREF OnGetCellTextColor(int nRow, int nColumn);
};


//
//
//ON_WM_CTLCOLOR_REFLECT()
//ON_WM_CTLCOLOR()
//
	//virtual void DrawItem(LPDRAWITEMSTRUCT /*lpDrawItemStruct*/);

	//afx_msg HBRUSH CtlColor(CDC* /*pDC*/, UINT /*nCtlColor*/);
	//afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);


//
//
//void CMfcListMagsns::DrawItem(LPDRAWITEMSTRUCT /*lpDrawItemStruct*/)
//{
//
//	// TODO:  Add your code to draw the specified item
//}
//
//
//HBRUSH CMfcListMagsns::CtlColor(CDC* /*pDC*/, UINT /*nCtlColor*/)
//{
//	// TODO:  Change any attributes of the DC here
//
//	// TODO:  Return a non-NULL brush if the parent's handler should not be called
//	return NULL;
//}
//
//
//HBRUSH CMfcListMagsns::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
//{
//	HBRUSH hbr = CMFCListCtrl::OnCtlColor(pDC, pWnd, nCtlColor);
//
//	// TODO:  Change any attributes of the DC here
//
//	// TODO:  Return a different brush if the default is not desired
//	return hbr;
//}
//
