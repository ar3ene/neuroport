 #pragma once
#include "CDlgMeAcq09File.h"

class CDlgMeAcqxj : public CDlgMeAcq09File
{
// Construction
public:
	CDlgMeAcqxj(CWnd* pParent = nullptr);	// standard constructor

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MEACQX};
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	DECLARE_MESSAGE_MAP()


// Implementation
public:
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
protected:
 	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
public:
	afx_msg void OnSize(UINT nType, int cx, int cy);
	virtual BOOL OnWndMsg(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnInitMenu(CMenu* pMenu);
	afx_msg void OnDestroy();

	afx_msg void OnBnClickedBtnSetupAcq();
	afx_msg void OnClickedBtnMedataAcqMonit();
	afx_msg void OnBnClickedBtnMedataAcqRecord();
	afx_msg void OnClickedBtnMedataAcqStop();
	afx_msg void OnClose();

};
