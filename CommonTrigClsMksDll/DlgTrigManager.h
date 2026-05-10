#pragma once

#include "MarkerManager09File.h"
#include "resource.h"
#include "afxwin.h"
#include "listtriggers.h"

class CDlgTrigManager : public CDialog
{
	DECLARE_DYNAMIC(CDlgTrigManager)

public:
	CDlgTrigManager(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgTrigManager();
public:

	enum { IDD = IDD_TRIG_MANAGER };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
 	CWnd* m_pViewer;
	CMarkerManager09File* m_pMarkerManagerFile;
	CString m_sTrigNameCrnt;
	__int64 m_nDeleteJunkTrigPtB;
	__int64 m_nDeleteJunkTrigPtE;
	CListTriggers m_listTriggers;
	CComboBox m_cbTrigGroupList;
public:
	int _data2dlg(void);
	int _dlg2data(void);
	int updateTrigGroupList(void);
public:
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnContextMenu(CWnd*  pWnd , CPoint  point );
	afx_msg void OnCbnSelchangeCbTrigGroupList();
	afx_msg void OnBnClickedBtnUpdate();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnTriggermDelete();
	afx_msg void OnLvnItemchangedListTriggers(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnTriggermTriggerparameters();
	afx_msg void OnBnClickedBtnTrigParameters();
	afx_msg void OnBnClickedBtnApplyNames();
	afx_msg void OnBnClickedBtnTriggerDelete();

};
