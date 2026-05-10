#pragma once

#include "SerialPortxj.h"
#include "../SerialPortxjDll/Resource.h" //by jing
#include "afxcmn.h"
#include "afxwin.h"

// CDlgROMFile dialog

class CDlgROMFile : public CDialog
{
	DECLARE_DYNAMIC(CDlgROMFile)

public:
	CDlgROMFile(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgROMFile();

// Dialog Data
	enum { IDD = IDD_ROM_FILES };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CListCtrl m_ctlROMFileList;
	CEdit m_ctlROMFile;
	CString m_szROMFile;
	CString m_szPortID;
	BOOL m_bTTCFG;
	BOOL	m_bChangesSaved;
	int m_nROMSelection;
	int m_nNoActivePorts;
	int m_nNoPassivePorts;
	int m_nNoMagneticPorts;
	int m_nTypeofSystem;

	afx_msg void OnBnClickedBrowse();
	afx_msg void OnBnClickedSave();
	afx_msg void OnBnClickedCancelChange();
	afx_msg void OnBnClickedClose();
//	afx_msg void OnLvnItemchangedPortListing(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMClickPortListing(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnKeydownPortListing(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedTtcfg();
	afx_msg void OnBnClickedEdit();
	int addItemToList(char* pszPortID, char* pszROMFileName);
	int saveItemToINI(char* pszPortID, char* pszROMFileName);
	int fillROMFileTable(void);
	virtual BOOL OnInitDialog();
};
