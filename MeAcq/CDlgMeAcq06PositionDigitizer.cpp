// CDlgMeAcq06PositionDigitizer.cpp : implementation file
 
#include "pch.h"
#include "MeAcq.h"
#include "CDlgMeAcq06PositionDigitizer.h"
#include "afxdialogex.h"


// CDlgMeAcq06PositionDigitizer dialog
IMPLEMENT_DYNAMIC(CDlgMeAcq06PositionDigitizer, CDlgMeAcq04Link)

CDlgMeAcq06PositionDigitizer::CDlgMeAcq06PositionDigitizer(CWnd* pParent /*=nullptr*/)
	: CDlgMeAcq04Link(pParent)//IDD_MEACQX, pParent)
{

}

CDlgMeAcq06PositionDigitizer::~CDlgMeAcq06PositionDigitizer()
{
}

void CDlgMeAcq06PositionDigitizer::DoDataExchange(CDataExchange* pDX)
{
	CDlgMeAcq04Link::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlgMeAcq06PositionDigitizer, CDlgMeAcq04Link)
	ON_COMMAND(ID_POSITION_DIGITIZERSTANDARD, &CDlgMeAcq06PositionDigitizer::OnPositionDigitizerstandard)
	ON_COMMAND(ID_POSITION_DIGITIZERPROFESSION, &CDlgMeAcq06PositionDigitizer::OnPositionDigitizerProfesion)
	ON_COMMAND(ID_POSITION_OPTICAL_SCAN, &CDlgMeAcq06PositionDigitizer::OnPositionOpticalScan)
	ON_COMMAND(ID_POSITION_SHOWMANAGER, &CDlgMeAcq06PositionDigitizer::OnPositionShowmanager)
	ON_COMMAND(ID_POSITION_SHOWTRANSFORM, &CDlgMeAcq06PositionDigitizer::OnPositionShowtransform)
	ON_COMMAND(ID_POSITION_SHOWCOORDINATE, &CDlgMeAcq06PositionDigitizer::OnPositionShowcoordinate)
	ON_COMMAND(ID_POSITION_AUTOFIT, &CDlgMeAcq06PositionDigitizer::OnPositionAutofit)
	ON_COMMAND(ID_POSITION_OPTION, &CDlgMeAcq06PositionDigitizer::OnPositionOption)
END_MESSAGE_MAP()




void CDlgMeAcq06PositionDigitizer::OnPositionDigitizerProfesion()
{

	if (!m_staticAcqView.m_pDigitTrackFacexj) {
		m_staticAcqView.m_pDigitTrackFacexj = new CDigitTrackFacexj();
		if (!m_staticAcqView.m_pDigitTrackFacexj) return;
	}
	if (m_staticAcqView.m_pDigitTrackFacexj) {
		//g_p3DSurfaceMaker01 = m_staticAcqView.m_p3DSurfaceMaker;
		//g_pViewer01 = this;
		//g_pbCutMRI4IGTProbe = &m_staticAcqView.m_bCutMRI4IGTProbe;
		//double dD = m_staticAcqView.m_pGL4dxj->getViewDistance();
		//if (dD > -300){
		//	double d = -300 - dD;
		//	m_staticAcqView.m_pGL4dxj->addViewDistanceZ(d);
		//}
		//m_staticAcqView.updateTrackGuide(this);
		m_staticAcqView.m_facePolhemusAcq.showDlgAcqPolhemusPro(m_staticAcqView.m_pDigitTrackFacexj, this, m_staticAcqView.m_cbfDigitTrackCallbackFunction);

		//co-register them together?;
		//if (m_staticAcqView.m_pDigitTrackFacexj) {
		//	CDigitDataxj* pDD = m_staticAcqView.m_pDigitTrackFacexj->getCurrentDataset(-1, false);
		//	if (pDD) {
		//		//m_staticAcqView.m_p3DSurfaceMaker->setDigitData(pDD);
		//	}
		//}
		m_staticAcqView.m_bDigitizeSnsPosition = true;
	}
	//sensor
	if (!m_staticAcqView.m_pFaceMeAcqxj) {
		AfxMessageBox(_T("No CFaceMeAcq?!"));
		return;	 //only use the passed face;
	}

	if ((m_staticAcqView.m_pFaceMeAcqxj) && (m_staticAcqView.m_pDigitTrackFacexj))
	{
		CHardWareInfoxj* pHdwr = m_staticAcqView.m_pFaceMeAcqxj->getHdwrDevice();
		if (pHdwr) {
			pHdwr->setDigitizer(m_staticAcqView.m_pDigitTrackFacexj);
			pHdwr->showDlgSnsManager(&m_staticAcqView, this);
		}
	}
}


void CDlgMeAcq06PositionDigitizer::OnPositionShowmanager()
{
	if (!m_staticAcqView.m_pDigitTrackFacexj) {
		m_staticAcqView.m_pDigitTrackFacexj = new CDigitTrackFacexj();
		if (!m_staticAcqView.m_pDigitTrackFacexj) return;
	}
	if (m_staticAcqView.m_pDigitTrackFacexj) {
		m_staticAcqView.m_pDigitTrackFacexj->showDigitTrackManager(m_staticAcqView.m_cbfInvalidViewers);
	}



}


void CDlgMeAcq06PositionDigitizer::OnPositionShowtransform()
{

	//
	if (!m_staticAcqView.m_pDigitTrackFacexj) {
		m_staticAcqView.m_pDigitTrackFacexj = new CDigitTrackFacexj();
		if (!m_staticAcqView.m_pDigitTrackFacexj) return;
	}
	if (m_staticAcqView.m_pDigitTrackFacexj) {
		m_staticAcqView.m_pDigitTrackFacexj->showDigitDataTransform(m_staticAcqView.m_cbfInvalidViewers);
	}
}


void CDlgMeAcq06PositionDigitizer::OnPositionShowcoordinate()
{
	if (m_staticAcqView.m_pDigitTrackFacexj) {
		m_staticAcqView.m_pDigitTrackFacexj->showDigitCoordinateDlg(m_staticAcqView.m_cbfInvalidViewers);
	}
}


void CDlgMeAcq06PositionDigitizer::OnPositionAutofit()
{
	if (m_staticAcqView.m_pDigitTrackFacexj) {
		m_staticAcqView.m_pDigitTrackFacexj->autoFitDigitalDataIn3DScence(true, this, false);
	}
}


void CDlgMeAcq06PositionDigitizer::OnPositionOption()
{
	if (m_staticAcqView.m_pDigitTrackFacexj) {
		m_staticAcqView.m_pDigitTrackFacexj->setDisplay(m_staticAcqView.m_cbfInvalidViewers);
	}
}


void CDlgMeAcq06PositionDigitizer::OnPositionOpticalScan()
{
	AfxMessageBox(_T("Can't find Fastscan hardware?!"));

	//if (!m_staticAcqView.m_pDigitTrackFacexj) {
	//	m_staticAcqView.m_pDigitTrackFacexj = new CDigitTrackFacexj();
	//	if (!m_staticAcqView.m_pDigitTrackFacexj) return;
	//}
	//if (m_staticAcqView.m_pDigitTrackFacexj) {
	//	m_staticAcqView.m_facePolhemusAcq.showDlgDigitTrackBsc(m_staticAcqView.m_pDigitTrackFacexj, this, m_staticAcqView.m_cbfDigitTrackCallbackFunction);
 //		m_staticAcqView.m_bDigitizeSnsPosition = true;
	//}
 // 	//sensor
	//if (!m_staticAcqView.m_pFaceMeAcqxj) {
	//	AfxMessageBox(_T("No CFaceMeAcq?!"));
	//	return;	 //only use the passed face;
	//}

	//if ((m_staticAcqView.m_pFaceMeAcqxj) && (m_staticAcqView.m_pDigitTrackFacexj))
	//{
	//	CHardWareInfoxj* pHdwr = m_staticAcqView.m_pFaceMeAcqxj->getHdwrDevice();
	//	if (pHdwr) {
	//		pHdwr->setDigitizer(m_staticAcqView.m_pDigitTrackFacexj);
	//		pHdwr->showDlgSnsManager(&m_staticAcqView, this);
	//	}
	//}

	//if (!m_staticAcqView.checkInitAcgSns()) return;
	//m_staticAcqView.m_pFaceMeAcqxj->setupChnl(&m_staticAcqView, this);
}


void CDlgMeAcq06PositionDigitizer::OnPositionDigitizerstandard()
{

	if (!m_staticAcqView.m_pDigitTrackFacexj) {
		m_staticAcqView.m_pDigitTrackFacexj = new CDigitTrackFacexj();
		if (!m_staticAcqView.m_pDigitTrackFacexj) return;
	}
	if (m_staticAcqView.m_pDigitTrackFacexj) {
		m_staticAcqView.m_facePolhemusAcq.showDlgAcqPolhemusStd(m_staticAcqView.m_pDigitTrackFacexj, this, m_staticAcqView.m_cbfDigitTrackCallbackFunction);

		//co-register them together?;
		//if (m_staticAcqView.m_pDigitTrackFacexj) {
		//	CDigitDataxj* pDD = m_staticAcqView.m_pDigitTrackFacexj->getCurrentDataset(-1, false);
		//	if (pDD) {
		//		//m_staticAcqView.m_p3DSurfaceMaker->setDigitData(pDD);
		//	}
		//}
		m_staticAcqView.m_bDigitizeSnsPosition = true;
	}
	//sensor
	if (!m_staticAcqView.m_pFaceMeAcqxj) {
		AfxMessageBox(_T("No CFaceMeAcq?!"));
		return;	 //only use the passed face;
	}

	if ((m_staticAcqView.m_pFaceMeAcqxj) && (m_staticAcqView.m_pDigitTrackFacexj))
	{
		CHardWareInfoxj* pHdwr = m_staticAcqView.m_pFaceMeAcqxj->getHdwrDevice();
		if (pHdwr) {
			pHdwr->setDigitizer(m_staticAcqView.m_pDigitTrackFacexj);
			pHdwr->showDlgSnsManager(&m_staticAcqView, this);
		}
	}
}
