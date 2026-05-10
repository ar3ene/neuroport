#pragma once
#include "CDlgMeAcq06PositionDigitizer.h"

class CDlgMeAcq07Data : public CDlgMeAcq06PositionDigitizer
{
	DECLARE_DYNAMIC(CDlgMeAcq07Data)

public:
	CDlgMeAcq07Data(CWnd* pParent = nullptr);   // standard constructor
	virtual ~CDlgMeAcq07Data();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MEACQX };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnDataEegmanagement();
	afx_msg void OnDataEegelectrodesetup();
	afx_msg void OnDataMegmanagement();
	afx_msg void OnDataMegsensorsetup();
};
