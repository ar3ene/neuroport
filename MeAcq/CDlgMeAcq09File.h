#pragma once
#include "CDlgMeAcq08Show.h"

class CDlgMeAcq09File : public CDlgMeAcq08Show
{
	DECLARE_DYNAMIC(CDlgMeAcq09File)

public:
	CDlgMeAcq09File(CWnd* pParent = nullptr);   // standard constructor
	virtual ~CDlgMeAcq09File();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MEACQX };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnViewTerminalerror();
	afx_msg void OnViewTerminalstatus();
	afx_msg void OnViewTerminaldata();
	afx_msg void OnProtocolsSetupacq();
	afx_msg void OnProtocolsOpenprotocol();
	afx_msg void OnProtocolsSaveprotocol();
};
