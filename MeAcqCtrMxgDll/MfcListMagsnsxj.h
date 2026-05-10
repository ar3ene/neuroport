#pragma once

#include "MfcListMagsns.h"

class CMfcListMagsnsxj : public CMfcListMagsns
{
	DECLARE_DYNAMIC(CMfcListMagsnsxj)

public:
	CMfcListMagsnsxj();
	virtual ~CMfcListMagsnsxj();

protected:
	DECLARE_MESSAGE_MAP()

public:
	int setCurrentItemIndex(const int i);
	int removeAllSrPortItms();
	int updateListSrPortItem();
	int updateListData();

};

//
//ON_WM_CTLCOLOR()
//ON_WM_DRAWITEM()

	//afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	//afx_msg void OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct);


// CMfcListMagsnsxj message handlers
//
//
//
//
//HBRUSH CMfcListMagsnsxj::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
//{
//	HBRUSH hbr = CMfcListMagsns::OnCtlColor(pDC, pWnd, nCtlColor);
//
//	// TODO:  Change any attributes of the DC here
//
//	// TODO:  Return a different brush if the default is not desired
//	return hbr;
//}
//
//
//void CMfcListMagsnsxj::OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct)
//{
//	// TODO: Add your message handler code here and/or call default
//
//	CMfcListMagsns::OnDrawItem(nIDCtl, lpDrawItemStruct);
//}
