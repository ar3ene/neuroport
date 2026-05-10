#pragma once

#include "DigitTrackFace9File.h"
#include "listdigittrackxj.h"
#include "resourcePhDigitalDataDll.h"

class AFX_EXT_CLASS CDlgDigitTrackManager : public CDialog
{
	DECLARE_DYNAMIC(CDlgDigitTrackManager)

public:
	CDlgDigitTrackManager(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgDigitTrackManager();

// Dialog Data
	enum { IDD = IDD_DIGITTRACK_DATASET_MANAGER };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()

public:
	int (* m_cbfUpdateViewers)(bool bErase);
	BOOL m_bDynamicShowSelected;
	CDigitTrackFace9File* m_pDigitTrackFace9File;
	CListDigitTrackxj m_listDigitTrackxj;
public:
	int data2dlg(void);
	int dlg2data(void);
	int updateViewers(void);
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnFileExit();
	afx_msg void OnBnClickedDigitaldataShowAll();
	afx_msg void OnBnClickedDigitaldataHideAll();
	afx_msg void OnBnClickedCkUpdateViewers();
};
	//CDlgDigitDataAcquirePolhemus* m_pDlgDigitDataAcquirePohemus;
