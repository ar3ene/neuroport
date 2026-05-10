#pragma once
#include "CDlgMeAcq04Link.h"

class CDlgMeAcq06PositionDigitizer : public CDlgMeAcq04Link
{
	DECLARE_DYNAMIC(CDlgMeAcq06PositionDigitizer)

public:
	CDlgMeAcq06PositionDigitizer(CWnd* pParent = nullptr);   // standard constructor
	virtual ~CDlgMeAcq06PositionDigitizer();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MEACQX };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnPositionDigitizerProfesion();
	afx_msg void OnPositionDigitizerstandard();
	afx_msg void OnPositionOpticalScan();
	afx_msg void OnPositionShowmanager();
	afx_msg void OnPositionShowtransform();
	afx_msg void OnPositionShowcoordinate();
	afx_msg void OnPositionAutofit();
	afx_msg void OnPositionOption();
};
