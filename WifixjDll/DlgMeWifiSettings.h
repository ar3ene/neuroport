#pragma once

#include "WifiUtility02Help.h"
#include "resource.h"
#include "afxwin.h"

class CDlgMeWifiSettings : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgMeWifiSettings)

public:
	CDlgMeWifiSettings(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgMeWifiSettings();

// Dialog Data
	enum { IDD = IDD_MEWIFI_SETTINGS };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
protected:

public:
	CWifiUtility02Help* m_pWuHelp;
	CMeWifiSettings* m_pMeWifiSet;
public:
	int data2dlg();
	CListBox m_listBxWifi;
	afx_msg void OnBnClickedBtnGetInfo();
};
