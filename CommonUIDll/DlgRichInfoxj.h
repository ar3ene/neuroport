#pragma once

#define WMU_RICHINFOR_ADD_DATA				(WM_APP+600)
#define WMU_RICHINFOR_SET_DATA_TITLE        (WM_APP+620)


class AFX_EXT_CLASS CDlgRichInfoxj : public CDialog
{
	// Construction
public:
	CDlgRichInfoxj(CWnd* pParent = NULL);   // standard constructor
	//enum { IDD = IDD_RICH_INFO_DIAL };

protected:
	DECLARE_MESSAGE_MAP()
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
public:
	CRichEditCtrl	m_ctlRichInfo;
	CString m_wndTitle;
	CString	m_sRichInfo;
	
public:
	int addResults(CString sResults);
	int update(void);
	int setInfo(CString sInfo);

public:
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnBtnReset();
	afx_msg void OnBtnSave();
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	afx_msg void OnReditCut();
	afx_msg void OnReditCopy();
	afx_msg void OnBtnUpdate();
	virtual BOOL OnWndMsg(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult);
};
 