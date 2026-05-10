#pragma once
#include "CDlgMeAcq03Hardware.h"

class CDlgMeAcq04Link : public CDlgMeAcq03Hardware
{
	DECLARE_DYNAMIC(CDlgMeAcq04Link)

public:
	CDlgMeAcq04Link(CWnd* pParent = nullptr);   // standard constructor
	virtual ~CDlgMeAcq04Link();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MEACQX };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
 	afx_msg void OnConnectShowwifimanager();
	afx_msg void OnConnectGetwifiinfo();
};
