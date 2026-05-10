#pragma once


// CDlgAboutAcq

class CDlgAboutAcq : public CDialogEx
{

public:
	CDlgAboutAcq();
	virtual ~CDlgAboutAcq();
	// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX};
#endif
	DECLARE_MESSAGE_MAP()
protected:
	HICON m_hIcon;


protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//// Generated message map functions
	//virtual BOOL OnInitDialog();
	//afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	//afx_msg void OnPaint();
	//afx_msg HCURSOR OnQueryDragIcon();


public:
	afx_msg void OnBnClickedOk();
};


