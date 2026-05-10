#pragma once

#include "SerialPortxj.h"
#include "../SerialPortxjDll/Resource.h" //by jing

// CDlgProgramOptions dialog

class CDlgProgramOptions : public CDialog
{
	DECLARE_DYNAMIC(CDlgProgramOptions)

public:
	CDlgProgramOptions(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgProgramOptions();

// Dialog Data
	enum { IDD = IDD_PROGRAM_OPTIONS };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	BOOL m_bLogToFile;
	CString m_szLogFile;
	BOOL m_bDateTimeStampFile;
	BOOL m_bClearLogFile;
	BOOL m_bBeepOnError;
	BOOL m_bBeepOnWarning;
	int m_nNoErrorBeeps;
	int m_nNoWarningBeeps;
	BOOL m_bReportWhileTracking;
	afx_msg void OnBnClickedBrowse();
	int FillForm(void);
	afx_msg void OnBnClickedCancel();
	afx_msg void OnBnClickedBeepError();
	afx_msg void OnBnClickedBeepOnWarning();
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedLogToFile();
};
