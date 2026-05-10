// CDlgMeAcq09File.cpp : implementation file
//

#include "pch.h"
#include "MeAcq.h"
#include "CDlgMeAcq09File.h"
#include "afxdialogex.h"


// CDlgMeAcq09File dialog

IMPLEMENT_DYNAMIC(CDlgMeAcq09File, CDlgMeAcq08Show)

CDlgMeAcq09File::CDlgMeAcq09File(CWnd* pParent /*=nullptr*/)
	: CDlgMeAcq08Show(pParent)
{

}

CDlgMeAcq09File::~CDlgMeAcq09File()
{
}

void CDlgMeAcq09File::DoDataExchange(CDataExchange* pDX)
{
	CDlgMeAcq08Show::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlgMeAcq09File, CDlgMeAcq08Show)
	ON_COMMAND(ID_VIEW_TERMINALERROR, &CDlgMeAcq09File::OnViewTerminalerror)
	ON_COMMAND(ID_VIEW_TERMINALSTATUS, &CDlgMeAcq09File::OnViewTerminalstatus)
	ON_COMMAND(ID_VIEW_TERMINALDATA, &CDlgMeAcq09File::OnViewTerminaldata)
	ON_COMMAND(ID_PROTOCOLS_SETUPACQ, &CDlgMeAcq09File::OnProtocolsSetupacq)
	ON_COMMAND(ID_PROTOCOLS_OPENPROTOCOL, &CDlgMeAcq09File::OnProtocolsOpenprotocol)
	ON_COMMAND(ID_PROTOCOLS_SAVEPROTOCOL, &CDlgMeAcq09File::OnProtocolsSaveprotocol)

END_MESSAGE_MAP()




void CDlgMeAcq09File::OnViewTerminalerror()
{
	CAcqDriverxj::showError();
}


void CDlgMeAcq09File::OnViewTerminalstatus()
{
	CAcqDriverxj::showStatus();
}


void CDlgMeAcq09File::OnViewTerminaldata()
{
	CAcqDriverxj::showData();
}


void CDlgMeAcq09File::OnProtocolsSetupacq()
{
	if (m_staticAcqView.setupAcq()) {
		ASSERT(m_staticAcqView.m_pMegData);// m_staticAcqView.checkInitMegDataset();
		ASSERT(m_staticAcqView.m_pTrialAcq);// m_staticAcqView.checkInitMegDataset();
		ASSERT(m_staticAcqView.m_pTrialAcq->getTotalChannel() >= 1);
		ASSERT(m_staticAcqView.m_pTrialAcq->getTotalSample() >= 1);
		OnCbnSelchangeCmbMegShowType();
		OnCbnSelchangeCmbMegShowSubtype();
		m_staticAcqView.Invalidate(true);
	} else {
		AfxMessageBox(_T("Setup Acquisition parameter failed !?"));
	}
}


void CDlgMeAcq09File::OnProtocolsOpenprotocol()
{
	// TODO: Add your command handler code here
}


void CDlgMeAcq09File::OnProtocolsSaveprotocol()
{
	// TODO: Add your command handler code here
}
