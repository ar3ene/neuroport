#pragma once
#include "afxwin.h"
#include "StimTrigxj.h"
#include "resource.h"
#include "ListTrigMarkxj.h"

class CDlgTrigMarkSet : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgTrigMarkSet)

public:
	CDlgTrigMarkSet(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgTrigMarkSet();

// Dialog Data
	enum { IDD = IDD_CHNL_GEOM_TRIG_DIGIT };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
//	CStimTrig09File* m_pStimTrig;
 	CListTrigMarkxj m_listTrig;

	CString m_sTrigName;
	CComboBox m_cmbTrigSrcType;
	int m_nTrigSrcType;
	UINT m_uPattern;
	UINT m_uMask;
	UINT m_uOffset;
	BOOL m_bSynchAcq;
	BOOL m_bAverageAcq;
	CString m_sAverageName;
	HICON m_hIcon;
public:
	int _data2dlg();
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedBtnAdd();
	afx_msg void OnBnClickedBtnDelete();
	afx_msg void OnBnClickedBtnApply();
	afx_msg void OnBnClickedOk();
	afx_msg void OnLvnItemchangedListTrigMark(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnEnChangeEditTrigmName();
};
