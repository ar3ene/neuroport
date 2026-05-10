// CDlgMeAcq07Data.cpp : implementation file
//

#include "pch.h"
#include "MeAcq.h"
#include "CDlgMeAcq07Data.h"
#include "afxdialogex.h"


// CDlgMeAcq07Data dialog

IMPLEMENT_DYNAMIC(CDlgMeAcq07Data, CDlgMeAcq06PositionDigitizer)

CDlgMeAcq07Data::CDlgMeAcq07Data(CWnd* pParent /*=nullptr*/)
	: CDlgMeAcq06PositionDigitizer(pParent)
{

}

CDlgMeAcq07Data::~CDlgMeAcq07Data()
{
}

void CDlgMeAcq07Data::DoDataExchange(CDataExchange* pDX)
{
	CDlgMeAcq06PositionDigitizer::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlgMeAcq07Data, CDlgMeAcq06PositionDigitizer)
	ON_COMMAND(ID_DATA_EEGMANAGEMENT, &CDlgMeAcq07Data::OnDataEegmanagement)
	ON_COMMAND(ID_DATA_EEGELECTRODESETUP, &CDlgMeAcq07Data::OnDataEegelectrodesetup)
	ON_COMMAND(ID_DATA_MEGMANAGEMENT, &CDlgMeAcq07Data::OnDataMegmanagement)
	ON_COMMAND(ID_DATA_MEGSENSORSETUP, &CDlgMeAcq07Data::OnDataMegsensorsetup)

END_MESSAGE_MAP()


void CDlgMeAcq07Data::OnDataEegmanagement()
{
	if (m_staticAcqView.m_pMegData) {
		m_staticAcqView.m_pMegData->showEEGChannelManagers(&m_staticAcqView, NULL);
	}
}


void CDlgMeAcq07Data::OnDataEegelectrodesetup()
{
	if (m_staticAcqView.m_pMegData) {
		m_staticAcqView.m_pMegData->showEEGSensorSetupDlg(&m_staticAcqView);
	}
}


void CDlgMeAcq07Data::OnDataMegmanagement()
{
	if (m_staticAcqView.m_pMegData) {
		m_staticAcqView.m_pMegData->showMEGChannelManagers(&m_staticAcqView, NULL);
	}
}


void CDlgMeAcq07Data::OnDataMegsensorsetup()
{
	if (m_staticAcqView.m_pMegData) {
		m_staticAcqView.m_pMegData->showMEGSensorSetupDlg(&m_staticAcqView);
	}
}
