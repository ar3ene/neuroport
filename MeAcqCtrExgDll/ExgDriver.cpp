#include "stdafx.h"
#include "ExgDriver.h"


CString CExgDriver::s_gOpenBciComNameLast;


CExgDriver::CExgDriver()
	: m_bUseOpenBciEegScaleDefault(true)
	, m_dAccFwd4FillEmpty(0)
	, m_dAccLft4FillEmpty(0)
	, m_dAccUp4FillEmpty(0)
	, m_bFirstSample4Record(FALSE)
	, m_nReadStreamMode(READSTREAM3PROF)
	, m_nWorkMode(OPENBCI_DRVWORK_UNKNOWN)
	, m_nAcqStage(OPENBCI_ACQ_STAGE_NOTBGN)
	, m_nPauseReading(0)
	, m_bStopReadStatus(0)
	, m_pWiThreadReadSnsStat(NULL)
{
	 m_sHdwrPortDevice = "Com?->OpenBci?";
	 m_bStopReadData = false;

	 m_pFaceMegSerialPort = NULL;
	 m_pCom2openBci = NULL;
	 m_pDeviceBci = NULL;

	 // default gain values
	 m_uaElectrodeGain.Resize(16);
	 for (uint32 i = 0; i < 16; ++i) {
		 m_uaElectrodeGain[i] = 24;		// openbci default
	 }

	 m_uLastPacketIndex = 0;
//	 m_uNumPackets = 0;
	 m_dSampleRate = 250;// mDevice->m_dSamplingRate;// GetSampleRate();

	 //mTimer = new CNeuromoreTimerx();// QTimer();
	 //mTimer->inter = 2 * 1000 / m_dSampleRate;// setInterval(2 * 1000 / m_dSampleRate);

	 m_nConnect2Device = false;

	 //mAccValueLeft = 0.0;
	 //mAccValueUp = 0.0;
	 //mAccValueForward = 0.0;

	 this->m_pMegData = NULL;
	 this->m_pMDTrial = NULL;
	 m_pStimTrigxj = NULL;

	 m_pWnThOpenBciMonit = NULL;

	 setAcqIntvlTimer();
	registDriverInfo(false);
}


CExgDriver::~CExgDriver()
{
	registDriverInfo(true);

	m_pFaceMegSerialPort = NULL;
	cleanDevice();
}

int CExgDriver::cleanDevice()
{
	if (m_pDeviceBci) {
		delete m_pDeviceBci;
		m_pDeviceBci = NULL;
	}
	return true;
}

int CExgDriver::setAcqIntvlTimer()
{
	if (!m_tAcqTime) {
 		m_tAcqTime = new CNeuromoreTimerx();// QTimer();
		if (!m_tAcqTime) return false;
		if (m_dSampleRate > 0) {
 			m_tAcqTime->inter = 2 * 1000 / m_dSampleRate;// setInterval(2 * 1000 / m_dSampleRate);
		}
	}

	return true;
}

int CExgDriver::loadDefaultChnlSet()
{
	for (int i = 0; i < MAX_EEG_CHNL_OPENBCI; i++) {
		m_ucChnlSetVs[i][0] = '0';
		m_ucChnlSetVs[i][1] = '6';
		m_ucChnlSetVs[i][2] = '0';
		m_ucChnlSetVs[i][3] = '1';
		m_ucChnlSetVs[i][4] = '1';
		m_ucChnlSetVs[i][5] = '0';

		for (int k = 0; k < 2; k++) { //impedance setting values
			m_ucImpdnCkVs[i][k] = '0';
		}
	}

	//update();
	return true;
}


OPENBCIPARAMV1* CExgDriver::getChnlParam(int nC)
{
	if (!m_pDeviceBci) return NULL;
	int nTc = m_pDeviceBci->m_chnlGeomAry.Size();
	if (nTc <= 0) return NULL;
	if (nC < 0) return NULL;
	if (nC >= nTc) return NULL;
	OPENBCIPARAMV1	* pParam = (OPENBCIPARAMV1*)m_pDeviceBci->m_chnlGeomAry[nC]->pExData;
	if (!pParam) return NULL;
	if (ACQ_DRIVER_OPENBCICOM != m_pDeviceBci->m_chnlGeomAry[nC]->nExType) {
		TRACE("OPENBCIPARAMV1 sanity check error \n");
	}

	return pParam;
}


int CExgDriver::registDriverInfo(int nSet)
{
	CWinApp* pApp = AfxGetApp();
	if (!pApp) {
		AfxMessageBox(_T("Get App error!?"));
		return false;
	}

	CString sSectionName = _T("OPENBCI_DRIVER");
	CString sEntryCom = _T("OD_COM_NAME");
 
	if (nSet) {
 		//com name;
		if (m_pCom2openBci) {
			pApp->WriteProfileString(sSectionName, sEntryCom, m_pCom2openBci->m_stCurrentPortName);
			s_gOpenBciComNameLast = m_pCom2openBci->m_stCurrentPortName;
		}

	} else {

 		//com name;
		s_gOpenBciComNameLast = pApp->GetProfileString(sSectionName, sEntryCom, CString());


	}
	return true;
}
