#pragma once
#include "..\CommonUIDll\RichInfoxj.h"
#include "FaceMegSerialPort09File.h"
#include "ListSerialPort4Mexj.h"

#include "resource.h"
#include "afxcmn.h"
#include "afxwin.h"

#define COMS_MANAGER_TITLE _T("Serial Port Manager")

class CDlgSerialPortManag4Me : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgSerialPortManag4Me)

public:
	CDlgSerialPortManag4Me(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgSerialPortManag4Me();

// Dialog Data
	enum { IDD = IDD_SERIALPORT_MANAGER4ME };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CFaceMegSerialPort09File* m_pFaceMegSerialPort;
	CListSerialPort4Mexj m_listCom4me;

	CButton m_btnOkConnect;
	int m_bSelectConnect;
	CString m_sDlgTitle;
	CRichInfoxj m_richInfo;
	BOOL m_bSynchronizeRW;
	CMegSerialPortxj* m_pComAct;
public:
	int data2dlg();
	int dlg2data();

public:
 	afx_msg void OnLvnItemchangedListSrPortItem(NMHDR *pNMHDR, LRESULT *pResult);

	virtual BOOL OnInitDialog();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnPortsGetserialportinfo();
	afx_msg void OnPortsOpenAllPorts();
	afx_msg void OnPortsGetallportinfo();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedBtnCancel();
	afx_msg void OnBnClickedBtnUpdatePorts();
	CString m_sComActName;
	afx_msg void OnPortsOpenselectedsync();
	afx_msg void OnPortsOpenselectedoverlapped();
};
