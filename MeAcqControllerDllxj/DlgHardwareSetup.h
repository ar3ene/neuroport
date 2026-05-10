#pragma once
#include "afxwin.h"
#include "..\CommonHardwareMesDll\HardWareInfoxj.h"

#include "resource.h"

class CDlgHardwareSetup : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgHardwareSetup)

public:
	CDlgHardwareSetup(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgHardwareSetup();

// Dialog Data
	enum { IDD = IDD_DLG_SETHARDWARE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CHardWareInfo09File* m_pHardWareInfoxj;

	CComboBox m_nHardwareMode;

public:

	afx_msg void OnCbnSelchangeCmbHardwareMode();
	virtual BOOL OnInitDialog();
public:
	int initHardwareMode();
};
