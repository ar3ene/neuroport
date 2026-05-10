#pragma once

#include "SerialPortxj.h"
#include "../SerialPortxjDll/Resource.h" //by jing

// CDlgIlluminatorFiringRate dialog

class CDlgIlluminatorFiringRate : public CDialog
{
	DECLARE_DYNAMIC(CDlgIlluminatorFiringRate)

public:
	CDlgIlluminatorFiringRate(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgIlluminatorFiringRate();

// Dialog Data
	enum { IDD = IDD_ILL_FIRING_RATE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	int m_nFiringRate;
	afx_msg void OnBnClickedOk();
	virtual BOOL OnInitDialog();
	int m_nTypeOfSystem;
};
