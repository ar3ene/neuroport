#pragma once
#include "resourcePhDigitalDataDll.h"
#include "listdigitaldataxj.h"
#include "DlgDigitPointEditor.h"


class AFX_EXT_CLASS CDlgDigitDataManager : public CDialog
{
	DECLARE_DYNAMIC(CDlgDigitDataManager)

public:
	CDlgDigitDataManager(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgDigitDataManager();

// Dialog Data
	enum { IDD = IDD_DIGITDATA_POINTS_MANAGER };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CString m_sWindowText;
	CListDigitalDataxj m_listDigitDataxj;
	CDlgDigitPointEditor* m_pDlgDigitPointEditor;
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnEditEdit();
	afx_msg void OnLvnItemchangedListDigitalData(NMHDR *pNMHDR, LRESULT *pResult);
};
