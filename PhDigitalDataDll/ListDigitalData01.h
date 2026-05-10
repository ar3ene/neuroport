#pragma once
#include "../CommonDIDllxj/LxyzRxyz.h" //Added by jing
#include "DigitPtxj.h"

// CListDigitalData01

class AFX_EXT_CLASS CListDigitalData01 : public CListCtrl
{
	DECLARE_DYNAMIC(CListDigitalData01)

public:
	CListDigitalData01();
	virtual ~CListDigitalData01();

protected:
	DECLARE_MESSAGE_MAP()

protected:
	CImageList *m_pImageList32;
	CImageList *m_pImageList16;

public:
	int m_nSelectPt;
	CString m_sListPtName;
	int* m_pnTotalPts;
	CDigitPtxj* m_pDigitPtxj;
	CDialog* m_pDlgDigitDataManager;
	CDialog* m_pDlgDigitPointEditor;

public:
	int insertListDigitDataItem(const int i);

public:
	int initListIcons(unsigned int uIconShow, unsigned int uIconHide);
	int fillColumnVolumeItem(void);
	int upDateAllDigitPts(void);
public:
	afx_msg void OnContextMenu(CWnd* /*pWnd*/, CPoint /*point*/);
};


