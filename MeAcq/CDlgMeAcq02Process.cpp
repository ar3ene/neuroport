// CDlgMeAcq02Process.cpp : implementation file
//

#include "pch.h"
#include "MeAcq.h"
#include "CDlgMeAcq02Process.h"
#include "afxdialogex.h"


// CDlgMeAcq02Process dialog

IMPLEMENT_DYNAMIC(CDlgMeAcq02Process, CDlgMeAcq)

CDlgMeAcq02Process::CDlgMeAcq02Process(CWnd* pParent /*=nullptr*/)
	: CDlgMeAcq(pParent) // IDD_MEACQX, 
{

}

CDlgMeAcq02Process::~CDlgMeAcq02Process()
{
}

void CDlgMeAcq02Process::DoDataExchange(CDataExchange* pDX)
{
	CDlgMeAcq::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlgMeAcq02Process, CDlgMeAcq)
#ifdef ACQ_ONLINE_PROCESS
	ON_COMMAND(ID_PROCESS_FILTERAND, &CDlgMeAcq02Process::OnProcessFilterand)
	ON_COMMAND(ID_PROCESS_FILTERWITHBIQUAD, &CDlgMeAcq02Process::OnProcessFilterwithbiquad)
#endif // ACQ_ONLINE_PROCESS

END_MESSAGE_MAP()



#ifdef ACQ_ONLINE_PROCESS
void CDlgMeAcq02Process::OnProcessFilterand()
{
	//OnProcessFilterwithbiquad();
	//check condition;
	if ((!m_staticAcqView.m_pMegData) || (!m_staticAcqView.m_pTrialAcq)) {
		AfxMessageBox(_T("Initialize Hardware and dataset information (e.g. number of channels) first!"));
		return;
	}
	int nTc = m_staticAcqView.m_pTrialAcq->getTotalChannel();
	__int64 nSz = m_staticAcqView.m_pTrialAcq->getTotalSample();
	if ((nTc <= 0) || (nSz <= 0)) {
		AfxMessageBox(_T("Initialize Hardware and dataset information (e.g. number of channels) first!"));
		return;
	}
	//assumed it has been setup
	if (!m_staticAcqView.m_pTrialAcq) {
		if (!m_staticAcqView.checkInitAcgSns()) {
			AfxMessageBox(_T("Creating sensor geometry error!?"));
			return;
		}
		if (!m_staticAcqView.checkInitDataTmp4Acq(false)) {
			AfxMessageBox(_T("Allocating MEG/EEG data error!?"));
			return;
		}
	}

	ASSERT(m_staticAcqView.m_pTrialAcq);
	ASSERT(m_staticAcqView.m_pTrialAcq->getTotalChannel() >= 1);
	ASSERT(m_staticAcqView.m_pTrialAcq->getTotalSample() >= 1);

	m_staticAcqView.m_faceAcqDataPrcs.showDlgFltButterworth(m_staticAcqView.m_pMegData, m_staticAcqView.m_pTrialAcq, &m_staticAcqView);
}

void CDlgMeAcq02Process::OnProcessFilterwithbiquad()
{
	//check condition;
	if ((!m_staticAcqView.m_pMegData) || (!m_staticAcqView.m_pTrialAcq)) {
		AfxMessageBox(_T("Initialize Hardware and dataset information (e.g. number of channels) first!"));
		return;
	}
	int nTc = m_staticAcqView.m_pTrialAcq->getTotalChannel();
	__int64 nSz = m_staticAcqView.m_pTrialAcq->getTotalSample();
	if ((nTc <= 0) || (nSz <= 0)) {
		AfxMessageBox(_T("Initialize Hardware and dataset information (e.g. number of channels) first!"));
		return;
	}
	//assumed it has been setup
	if (!m_staticAcqView.m_pTrialAcq) {
		if (!m_staticAcqView.checkInitAcgSns()) {
			AfxMessageBox(_T("Creating sensor geometry error!?"));
			return;
		}
		if (!m_staticAcqView.checkInitDataTmp4Acq(false)) {
			AfxMessageBox(_T("Allocating MEG/EEG data error!?"));
			return;
		}
	}

	ASSERT(m_staticAcqView.m_pTrialAcq);
	ASSERT(m_staticAcqView.m_pTrialAcq->getTotalChannel() >= 1);
	ASSERT(m_staticAcqView.m_pTrialAcq->getTotalSample() >= 1);
	m_staticAcqView.m_faceAcqDataPrcs.showDlgFltBiquad(m_staticAcqView.m_pMegData, m_staticAcqView.m_pTrialAcq, &m_staticAcqView);
}
#endif // ACQ_ONLINE_PROCESS

int CDlgMeAcq02Process::launchApp(CString csCmdLine)
{
	BOOL				bRes;
	STARTUPINFO			cStartupInfo;
	PROCESS_INFORMATION cProcInfo;

	memset(&cStartupInfo, 0, sizeof(cStartupInfo));
	cStartupInfo.cb = sizeof(cStartupInfo);

	bRes = ::CreateProcess(NULL,				// app name
		(LPTSTR)(LPCTSTR)csCmdLine,		// cmd line
		NULL,					// proc attrs
		NULL,					// thread attrs
		FALSE,					// bInheritHandles
		NORMAL_PRIORITY_CLASS,	// dwCreationFlags
		NULL,					// lpEnvironment
		NULL,					// lpCurrentDir
		&cStartupInfo,
		&cProcInfo
	);

	if (!bRes)
	{
		DWORD dwError = ::GetLastError();

		PVOID pstrError;
		DWORD dwResult;

		dwResult = FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER |
			FORMAT_MESSAGE_FROM_SYSTEM,
			NULL,
			dwError,
			LANG_NEUTRAL,
			(LPTSTR)&pstrError, 0, NULL);

		if (dwResult == 0)
		{
			pstrError = _T("FormatMessage() failed!");
		}

		CString str;
		str.Format(_T("Failed!  %s\n(Code is %d)"), pstrError, dwError);

		if (dwResult != 0)
		{
			::LocalFree(pstrError);
		}
		AfxMessageBox(str);
	}

	return true;
}
