#pragma once
#include "CDlgMeAcq.h"

class CDlgMeAcq02Process : public CDlgMeAcq
{
	DECLARE_DYNAMIC(CDlgMeAcq02Process)

public:
	CDlgMeAcq02Process(CWnd* pParent = nullptr);   // standard constructor
	virtual ~CDlgMeAcq02Process();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MEACQX};
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	int launchApp(CString csCmdLine);

public:
#ifdef ACQ_ONLINE_PROCESS
	afx_msg void OnProcessFilterand();
	afx_msg void OnProcessFilterwithbiquad();
 #endif // ACQ_ONLINE_PROCESS


};
