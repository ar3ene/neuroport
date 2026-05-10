#include "stdafx.h"
#include "QuSpinDriver02FindHdwr.h"

UINT readQuSpinSnsStat(LPVOID pParam)
{
	//
	CQuSpinDriver02FindHdwr *pQrs = (CQuSpinDriver02FindHdwr *)pParam;
	ASSERT(pQrs);
	pQrs->m_bStopRead = false;
	pQrs->m_nPauseReading = 0;
	pQrs->m_nWorkMode = QSPN_DRVWORK_READSNSSTAT;

	do {

		int nTc = pQrs->m_aCom2sns.Size();
		for (int i = 0; i < nTc; i++) {

			//pause for set commands;
			if (pQrs->m_nPauseReading > 0) {
				Sleep(pQrs->m_nPauseReading);
				continue;
			}

			//reading sensor status;
			if (!pQrs->readQzfmStatS(pQrs->m_aCom2sns[i]->pCom2Qzfm, pQrs->m_aCom2sns[i])) {
				TRACE("Read channel %d failed \n", i);
			}

		}

	} while ((QSPN_DRVWORK_READSNSSTAT == pQrs->m_nWorkMode) && (!pQrs->m_bStopRead));
	
	pQrs->m_nWorkMode = QSPN_DRVWORK_READY2READ;
	pQrs->m_pWiinThreadReadSnsStat = NULL;

	AfxEndThread(0);


	return 0;
}

CQuSpinDriver02FindHdwr::CQuSpinDriver02FindHdwr()
{
}


CQuSpinDriver02FindHdwr::~CQuSpinDriver02FindHdwr()
{
}


int CQuSpinDriver02FindHdwr::detectDevices()
{
	ASSERT(m_pFaceMegSerialPort);

	//if (m_bRuning == false && m_nDetectDeviceTime == false) return;
	m_aCom2sns.Clear();// = NULL;	
	if (!checkInitConfig(true, true, true)) return false;

	//different from other MEG/EEG system, we create new QuSpin MEG
 	m_aDeviceConfigDetect->m_nDeviceType = HDWR_COM_QUSPIN_MAGSNS;//We are building QuSpin System,just detect number of sensors;
	m_aDeviceConfigAct->m_nDeviceType =   HDWR_COM_QUSPIN_MAGSNS;
	if (m_pDeviceQuspin) {
		m_pDeviceQuspin->cleanSns();
	} else {
		m_pDeviceQuspin = static_cast<CQuSpinDevicexj*>(createDevice(m_aDeviceConfigAct->m_nDeviceType));//mDriver->
		assert(m_pDeviceQuspin);
	}


	m_aDeviceConfigDetect->m_bIsValid = false;
	m_aDeviceConfigDetect->m_bIsEnabled = false;
	if (!isSearchHdwrBkgrnd()) {
		setInfoErr(_T("QuSpinZFMs \n\n"));
		setInfoStatus(_T("QuSpinZFMs \n\n"));
		setSnsData(_T("QuSpinZFMs \n\n"));
	}
	// tells driver detection is running now
	m_nWorkMode = QSPN_DRVWORK_FINDHDWR;
	m_nAcqStage = QSPN_ACQ_STATE_PORT_READY;

	m_bSearchDevice = true;
	int nFindOpenBci = false;

	//1. try to find by using UID? or last settings?


	//2.  not find it?, look through one by one;
	if (!nFindOpenBci) {
		int nCom = m_pFaceMegSerialPort->m_paSerialPort.GetSize();
		if (nCom <= 0) {
			m_pFaceMegSerialPort->openAllPorts(-1);
			nCom = m_pFaceMegSerialPort->m_paSerialPort.GetSize();
			if (nCom <= 0) {
				AfxMessageBox(_T("Cannot open any Serial Port!?"));
			}
		}
 		QZFM4DTParamV1* pZfm = NULL;
		int nFoundSns = 0;
		for (int i = 0; i < nCom; i++) {
			CMegSerialPortxj* pCom = (CMegSerialPortxj*)m_pFaceMegSerialPort->m_paSerialPort.GetAt(i);
			AfxMessageBox(pCom->m_stCurrentPortName);
			if (pCom)  {
				if (!pZfm) {
					pZfm = new QZFM4DTParamV1();


					if (!pZfm) return false;
				}
				if (detectDevices4com(pCom, pZfm)) {//new one, try it!
					pZfm->pCom2Qzfm = pCom;
					m_aCom2sns.Add(pZfm);
					if (m_pDeviceQuspin) {
						m_pDeviceQuspin->addAcgSns(nFoundSns,pZfm);
						nFoundSns++;
					}
					pZfm = NULL;//derefences;
					nFindOpenBci++;
 				}
			}
			//for cancel;
			if (m_bBreak == true) {
				break;
			}
		}

	}

	if (!nFindOpenBci) {
		m_nWorkMode = QSPN_DRVWORK_UNKNOWN;
		m_nAcqStage = QSPN_ACQ_STATE_HDWR00;
		m_bSearchDevice = false;
		return false;
	}
 	m_nWorkMode = QSPN_DRVWORK_READY2READ;
	m_nAcqStage = QSPN_ACQ_STATE_HDWR_FOUND;

	// check for Create Device
	assert((m_aDeviceConfigDetect->m_bIsValid) && (m_aDeviceConfigDetect->m_bIsEnabled));
	assert((m_aDeviceConfigAct->m_bIsValid) && (m_aDeviceConfigAct->m_bIsEnabled));

	m_pDeviceQuspin->m_bDriverEnable = true;

	// configure device
	m_pDeviceQuspin->configure(m_aDeviceConfigAct);

	m_bSearchDevice = false;
	return true;
}


QZFM4DTParamV1*  CQuSpinDriver02FindHdwr::detectDevices4com(CMegSerialPortxj* pSp, QZFM4DTParamV1* pZfm)
{
	if (!pSp) return NULL;
	//QZFM4DTParamV1* pZfm = new 	QZFM4DTParamV1();  //by default, it will reset values;
	if (!pZfm) return NULL;

	if (!checkInitConfig(true, true, true)) return NULL;

	// Detect device by reading openbci boot message
	TRACE(pSp->m_stCurrentPortName + _T("\n"));

	// try to configure and open the port
	if (!configSerialPort4Device(pSp)) return false;

	pSp->clearBuf();

	// send stop command first, in case the device is streaming already and was not stopped correctly
	if (0 == pSp->writeCmdUc1('8', QUSPIN_CMD_TIME_MAX)) {// 8 	56 	Turns off the sensor digital data stream and starts updating sensor status information
		pSp->traceComErr();
		TRACE("write stop error?! \n");
	};

	// QZFM serial com port digital stream following boot up showing the startup message and the LEDs flashing to indicate a successful firmware boot up.
	if (0 == pSp->writeCmdUc1('e', QUSPIN_CMD_TIME_MAX)) {//e 	101 	boot the microprocessor and reloads the firmware
		pSp->traceComErr();
		TRACE("QuSpin: boot command failed.\n", pSp->m_stCurrentPortName);
		pSp->resetDevice();// .Reset();
	}

	// must give device time to boot
	Sleep(BOOT_TIME_QUSPINV1);

	ZeroMemory(pZfm->ucBuf, READBUFSZ_QUSPIN);// sizeof(m_ucBuf));
	pZfm->sDvcMsg.Empty(), pZfm->sTmp.Empty();
	DWORD dwRead = 0, nPos = 0;
	int nRepeat = 0, nR = 0;
	do {

		//read data;
		if (nPos >= READBUFSZ_QUSPIN) {
			dwRead = nPos = 0; //nPos will automatically check and turn around;
		}
		nR = pSp->readEegWait(pZfm->ucBuf, nPos, READBUFSZ_QUSPIN, QUSPIN_DATA_TIME, QUSPIN_DATA_TIME_MAX);//dwReadthe buffer is enough for all the information;
		if (nR > 0) {

			pZfm->sTmp.Empty();
			memcpy(pZfm->sTmp.GetBufferSetLength(nR), pZfm->ucBuf+dwRead, nR); //sTmp.Format(("%s"), pZfm->ucBuf);
			pZfm->sTmp.ReleaseBuffer(nR);

			pZfm->sDvcMsg += pZfm->sTmp;
			//ZeroMemory(pZfm->ucBuf, nR);
			dwRead += nR;	 assert(dwRead == nPos);
			addInfoStatus(CString(pZfm->sTmp));// postStatus(CString(sTmp));

			//TRACE(sDvcMsg + "\n");
		} else {
			//Sleep(DETECT_TIME_OPENBCI);
		}

		//find signatures for Quspin ZFM; parseString2SnsStatus(sDvcMsg, pZfm);
		if ((-1 != pZfm->sDvcMsg.Find("#START")) && (-1 != pZfm->sDvcMsg.Find("QuSpin"))) {
			pZfm->nBootStart = ME_SNS_STATX_YES_ON;
			//TRACE("Found QuSpin Magnetometer successfully!\n");
		}
		if( (-1 != pZfm->sDvcMsg.Find("#DSP")) && (-1 != pZfm->sDvcMsg.Find("#Init"))){// # 	Sensor status and response messages 
			pZfm->nBootDspLoad = ME_SNS_STATX_YES_ON;
		}
		if ( (-1 != pZfm->sDvcMsg.Find("|")) && (-1 != pZfm->sDvcMsg.Find("~")) ) {
			pZfm->nBootInit = ME_SNS_STATX_YES_ON;
		}	 

		nRepeat++;
	} while ((ME_SNS_STATX_YES_ON != pZfm->nBootStart) && (ME_SNS_STATX_YES_ON != pZfm->nBootDspLoad) && (nRepeat < m_nDetectDeviceRepeat));	//=1, not initialize, 0 not found 1 found, 
 
	if ((ME_SNS_STATX_YES_ON != pZfm->nBootStart) || (ME_SNS_STATX_YES_ON != pZfm->nBootDspLoad)) {
		return NULL;
	}


   	//set the detected confi to active use, keep the detected copy for sanity check;
	pSp->m_sLinkDeviceType = pZfm->sDvcMsg;
	pSp->m_nLinkDeviceID = m_aDeviceConfigDetect->m_nDeviceType;

	// detect daisy from boot message
	ASSERT(m_aDeviceConfigDetect);
	m_aDeviceConfigDetect->m_bIsValid = true;
	m_aDeviceConfigDetect->m_bIsEnabled = true;
	m_sHdwrPortDevice.Format(_T("%s->QZFM"), pSp->m_stCurrentPortName);
 
	m_aDeviceConfigDetect->m_bIsValid = true;
	m_aDeviceConfigDetect->m_bIsEnabled = true;
	(*m_aDeviceConfigAct) = (*m_aDeviceConfigDetect);
	 

	// free serial port before creating serialhandler
	pSp->clearBuf();
	pSp->resetDevice();// Reset();

	amPostMessage(WMU_MEACQ_FIND_HDWR, 0, 0);
	//TRACE("Found %s -> QuSpin Sensor!\n", pSp->m_stCurrentPortName);
	TRACE(_T("Found %s -> QuSpin Sensor!\n"),  pSp->m_stCurrentPortName);

	return pZfm;
	//bool success = pSp->setupCom4Eeg(BAUD_115200);// configure(115200, PARITY_NONE, DATABITS_8, STOPBITS_10);

}

int CQuSpinDriver02FindHdwr::readQzfmStatS(CMegSerialPortxj* pSp, QZFM4DTParamV1*  pOpmStat)
{
	assert(pSp);
	assert(pOpmStat);
	if ((!pSp) || (!pOpmStat)) return false;

	//ZeroMemory(pOpmStat->ucBuf, READBUFSZ_QUSPIN);// sizeof(m_ucBuf));
 
	//read data;
	if (pOpmStat->nStatPos >= READBUFSZ_QUSPIN) {
		pOpmStat->nStatRead = pOpmStat->nStatPos = 0; //nPos will automatically check and turn around;
	}
	DWORD nR = pSp->readEegWait(pOpmStat->ucBuf, pOpmStat->nStatPos, READBUFSZ_QUSPIN, QUSPIN_DATA_TIME, QUSPIN_DATA_TIME_MAX);//the buffer is enough for all the information;
	
	if (nR > 0) {

		pOpmStat->sTmp.Empty();
		memcpy(pOpmStat->sTmp.GetBufferSetLength(nR), pOpmStat->ucBuf + pOpmStat->nStatRead, nR); //sTmp.Format(("%s"), pZfm->ucBuf);
		pOpmStat->sTmp.ReleaseBuffer(nR);

		pOpmStat->sDvcMsg += pOpmStat->sTmp;
		pOpmStat->nStatRead += nR;  
		assert(pOpmStat->nStatRead == pOpmStat->nStatPos); //sanity check;
	}

	parseString2SnsStatus(pOpmStat->sDvcMsg, pOpmStat);


	return true;
}

int CQuSpinDriver02FindHdwr::readQzfmStatP(CMegSerialPortxj* pSp, QZFM4DTreadV1*  pOpmStat)
{
	assert(pSp);
	assert(pOpmStat);
	if ((!pSp) || (!pOpmStat)) return false;

	ZeroMemory(pOpmStat->ucBuf, READBUFSZ_QUSPIN);// sizeof(m_ucBuf));

	static std::string pending;
	std::vector<double> samp;
	DWORD dwRead = 0, nPos=0;
	int nRepeat = 0, nR = 0, nCursor=0;
	do {
		//read data;
		if (nPos >= READBUFSZ_QUSPIN) {
			dwRead = nPos = 0; //nPos will automatically check and turn around;
		}
		nR = pSp->readEegWait(pOpmStat->ucBuf, nPos, READBUFSZ_QUSPIN, QUSPIN_DATA_TIME, QUSPIN_DATA_TIME_MAX);//the buffer is enough for all the information;	dwRead
		if (nR) {
			dwRead += nR;
		}
		pending.clear();
		nCursor = 0;
		while (nCursor < nR) {
			pending += pOpmStat->ucBuf[nCursor];
			nCursor++;
		}
		bool flag = true;
		while (flag) {
			//1. not a begin of the four types of data, erase it;
			if (pending[0] != '#' && pending[0] != '~' && pending[0] != '|' && pending[0] != '!') {
  				pending.erase(pending.begin());
				continue;
 			}

			//2. assume has one;
			std::size_t found = pending.find("\r\n");
			if (found != std::string::npos) {
				switch (pending[0]) {
					case '#': 
						{
							//std::string temp;
							//temp.assign(pending.begin(), pending.begin() + found);
							pOpmStat->sBootStat  = pending.substr(1, found - 1);
							pending = pending.substr(found + 2);
							//status = temp;
							break;
						}
					case '|': 
						{
							std::string temp;
							temp.assign(pending.begin() + 1, pending.begin() + found);
							if ((int)temp[0] - '9' <= 0) {
								pOpmStat->nLedIndicator[(int)(temp[0] - '0') - 1] = (int)(temp[0] - '0') * 10 + (int)(temp[1] - '0');
							}
							pending = pending.substr(found + 2);
							break;
						}
					case '~': 
						{
							int type = pending[2] - '0';
							std::string temp;
							temp.assign(pending.begin() + 3, pending.begin() + found);
							if (type < 10) {
								if (type < 7) {
									pOpmStat->dOpmParameter[type - 4] = (stod(temp) - 8388608) / 524288;
								} else {
									pOpmStat->dOpmParameter[type - 5] = stod(temp) - 32768;
								}
							}
							pending = pending.substr(found + 2);
							break;
						}
					case '!': 
						{
							std::string temp;
							temp = pending.substr(1, found - 1);
							if (temp.find("\n") || temp.find("\r"))
								pOpmStat->dMagData.push_back((double)((stod(temp) - 8388608) / 100));
							//if (write_ptr == buf_size - 1) {
							//	write_ptr = 0;
							//}
							//else
							//	write_ptr++;
							pending = pending.substr(found + 2);
							break;
						}
				}
			} else {
				flag = false;
			}
		}


	} while ((!nR) && (nRepeat < m_nDetectDeviceRepeat));
	 
 
	return true;
}


int CQuSpinDriver02FindHdwr::readQzfmStat()
{

	assert(m_pDeviceQuspin);
 	assert(m_aCom2sns.Size() > 0);

	// onfigure channels
	if (!m_pDeviceQuspin->m_bDriverEnable) return false;
	if (m_nAcqStage < QSPN_ACQ_STATE_HDWR_FOUND) {
		AfxMessageBox(_T("Please find hardware first!"));
		return false;
	}

	if (QSPN_DRVWORK_READY2READ > m_nWorkMode) {
		AfxMessageBox(_T("Please select hardware first!"));
		return false;
	}
	if ((QSPN_DRVWORK_READSNSSTAT == m_nWorkMode) ||
		(QSPN_DRVWORK_READ2STREAMDATA == m_nWorkMode)) {
		m_bStopRead = true;
		AfxMessageBox(_T("Reading in progress! Killing it..."));
		return false;
	}

	if (m_pWiinThreadReadSnsStat) {
		AfxMessageBox(_T("Killing existing thread!, wait and try again!"));
		 m_bStopRead = true;
		Sleep(500);
		m_pWiinThreadReadSnsStat = NULL;
 	} 

 	const int nTc = m_aCom2sns.Size();
	int nOpenCom = 0;
	for (int c = 0; c < nTc; c++) {
		if (m_aCom2sns[c]->pCom2Qzfm->isOpen()) {
			nOpenCom++;
		}
	}
	if (nOpenCom <= 0) {
		AfxMessageBox(_T("No Serial port is opend?!"));
		return false;
	}

	m_pWiinThreadReadSnsStat = AfxBeginThread(&readQuSpinSnsStat, this);

	// start data receive thread
	assert(m_tAcqTime);
	m_tAcqTime->start();


	return true;
 }


int CQuSpinDriver02FindHdwr::closeAllPorts()
{
	m_nWorkMode = QSPN_DRVWORK_UNKNOWN;
	m_nAcqStage = QSPN_ACQ_STATE_HDWR00;

	if (m_pFaceMegSerialPort) {
		return m_pFaceMegSerialPort->closeAllPorts();
	}
 	return 0;
}
