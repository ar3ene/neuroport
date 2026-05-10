#include "stdafx.h"
#include "ExgDriverBciOpen02FindHdwr.h"

UINT readOpenBciSnsStat(LPVOID pParam)
{
	//
	CExgDriverBciOpen02FindHdwr *pQrs = (CExgDriverBciOpen02FindHdwr *)pParam;
	ASSERT(pQrs);
	ASSERT(pQrs->m_pDeviceBci);
	pQrs->m_bStopReadStatus = false;
	pQrs->m_nPauseReading = 0;
	pQrs->m_nWorkMode = OPENBCI_DRVWORK_READSNSSTAT;

	do {

		int nTc = pQrs->m_pDeviceBci->m_chnlGeomAry.Size();
		for (int i = 0; i < nTc; i++) {

			//pause for set commands;
			if (pQrs->m_nPauseReading > 0) {
				Sleep(pQrs->m_nPauseReading);
				continue;
			}

			//reading sensor status;
			if (!pQrs->readOpenBciStatusChnl(pQrs->m_pCom2openBci, pQrs->m_pDeviceBci->m_chnlGeomAry[i])) {
				TRACE("Read channel %d failed \n", i);
			}

		}

	} while ((OPENBCI_DRVWORK_READSNSSTAT == pQrs->m_nWorkMode) && (!pQrs->m_bStopReadStatus));

	pQrs->m_nWorkMode = OPENBCI_DRVWORK_READY2READ;
	pQrs->m_pWiThreadReadSnsStat = NULL;

	AfxEndThread(0);


	return 0;
}

CExgDriverBciOpen02FindHdwr::CExgDriverBciOpen02FindHdwr()
{
}


CExgDriverBciOpen02FindHdwr::~CExgDriverBciOpen02FindHdwr()
{
}

int CExgDriverBciOpen02FindHdwr::DetectDevices()
{
	ASSERT(m_pFaceMegSerialPort);

	//if (m_bRuning == false && m_nDetectDeviceTime == false) return;
	if (!checkInitConfig(true, true, true)) return false;
	m_pCom2openBci = NULL;
	m_aDeviceConfigDetect->m_bIsValid = false;
	m_aDeviceConfigDetect->m_bIsEnabled = false;
	m_nAcqStage = OPENBCI_ACQ_STAGE_HDWR_FINDING;

	// tells driver detection is running now
	m_bSearchDevice = true;
	int nFindOpenBci = false;

	//1. try to find by using the previous name or  UID;
	CMegSerialPortxj* pComUid = NULL;
	if (s_gOpenBciComNameLast.IsEmpty()) {
		pComUid = m_pFaceMegSerialPort->findUsbCom4VidPidI(24597, 1027);
		if (pComUid) {
			if (detectDevice4com(pComUid)) {
				m_pCom2openBci = pComUid;
				nFindOpenBci = true;
			}
		}
	} else {
		pComUid = m_pFaceMegSerialPort->openSelectName(s_gOpenBciComNameLast, true);
		if (pComUid) {
			if (detectDevice4com(pComUid)) {
				m_pCom2openBci = pComUid;
				nFindOpenBci = true;
				TRACE(_T("Previous %s->OpenBCI \n"), m_pCom2openBci->m_stCurrentPortName);
			}
		}
	}


	//2.  not find it?, look through one by one;
	if (!nFindOpenBci) {
		int nCom = m_pFaceMegSerialPort->m_paSerialPort.GetSize();
		if (nCom <= 0) {
			m_pFaceMegSerialPort->openAllPorts(true);//OpenBCI needs synchronized reading
			nCom = m_pFaceMegSerialPort->m_paSerialPort.GetSize();
			if (nCom <= 0) {
				AfxMessageBox(_T("Cannot open any Serial Port!?"));
			} else {//setup;
				for (int i = 0; i < nCom; i++) {
					CMegSerialPortxj* pCom = (CMegSerialPortxj*)m_pFaceMegSerialPort->m_paSerialPort.GetAt(i);
					if (pCom)  {//new one, try it!
						configSerialPortBsc(pCom);
					}
				}
			}
		}

		for (int i = 0; i < nCom; i++) {
			CMegSerialPortxj* pCom = (CMegSerialPortxj*)m_pFaceMegSerialPort->m_paSerialPort.GetAt(i);
			if ((pCom) && (pCom != pComUid)) {//new one, try it!
				if (detectDevice4com(pCom)) {
					m_pCom2openBci = pCom;
					nFindOpenBci = true;
					break;
				}
			}
			//for cancel;
			if (m_bBreak == true) {
				break;
			}
		}

	}

	if (!nFindOpenBci) {
		m_bSearchDevice = false;
		return false;
	}
	registDriverInfo(true);

	// check for Create Device
	assert((m_aDeviceConfigDetect->m_bIsValid) && (m_aDeviceConfigDetect->m_bIsEnabled));
	assert((m_aDeviceConfigAct->m_bIsValid) && (m_aDeviceConfigAct->m_bIsEnabled));

	// create new open bci headset
	cleanDevice();
	m_pDeviceBci = static_cast<CExgDeviceBci*>(CreateDevice(m_aDeviceConfigAct->m_nDeviceType));//mDriver->
	assert(m_pDeviceBci);
	m_pDeviceBci->m_bDriverEnable = true;
	// configure device
	m_pDeviceBci->Configure(m_aDeviceConfigAct);

	m_nAcqStage = OPENBCI_ACQ_STAGE_HDWR_FOUND;
	m_bSearchDevice = false;

	return true;
}


int CExgDriverBciOpen02FindHdwr::detectDevice4com(CMegSerialPortxj* pSp)
{
	if (!pSp) return false;
	if (!checkInitConfig(true, true, true)) return false;

	// Detect device by reading openbci boot message
	TRACE(pSp->m_stCurrentPortName + "\n");

	// try to configure and open the port
	if (!pSp->isOpen()) {
		//pSp->close();
		pSp->openRW(pSp->m_stCurrentPortName, pSp->m_bOpenSyn, false);
		bool success = configSerialPortBsc(pSp);// pSp->configure(CBR_115200, NOPARITY, 8, ONESTOPBIT);//CBR_115200=115200; PARITY_NONE, DATABITS_8=8, ONESTOPBIT =0 
		if (!success)  return false;
	}
	pSp->clearBuf();

	// send stop command first, in case the device is streaming already and was not stopped correctly
	//unsigned char stop = 's';
	if (0 == pSp->writeCmdUc1('s', OPENBCI_CMD_TIMEMAX)) {// //writeCmdC("s", 1);
		pSp->traceComErr();
		TRACE("write stop error?! \n");
	};

	// in case this is a 32 bit board: send soft reset before waiting for bootscreen
	if (0  == pSp->writeCmdUc1('v', OPENBCI_CMD_TIMEMAX) ){//|| ->wait4ReadSyn(100) == false
		m_pCom2openBci->traceComErr();
		TRACE("OpenBCIAutoDetection: reset command failed.\n", pSp->m_stCurrentPortName);
		return false;
	}

	//read device message
	assert(READBUFSZ_OPENBCI == sizeof(m_ucBuf));
	ZeroMemory(m_ucBuf, sizeof(m_ucBuf));
	CStringA sDvcMsg;
	DWORD dwRead = 0;
	int nRepeat = 0, nR = 0;
	Sleep(BOOT_TIME_OPENBCI);
	do {
		nR = pSp->readEegWait(m_ucBuf, dwRead, READBUFSZ_OPENBCI, DETECT_TIME_OPENBCI, BOOT_TIME_OPENBCI);// readEegWait(m_ucBuf, dwRead, READBUFSZ_OPENBCI);	//increase the read buffer pointer in the function
		if (nR) {
			sDvcMsg.Format(("%s"), m_ucBuf);
			dwRead += nR;
		}
		Sleep(DETECT_TIME_OPENBCI);

		nRepeat++;
	} while ((!nR) && (nRepeat < m_nDetectDeviceRepeat));

	//check and decide if go forward...
	if (!nR) return false;

	// no marker string -> device did not send the expected startup message
	if (-1 == sDvcMsg.Find("$$$")) {//no "$$$
		TRACE("OpenBCIAutoDetection: device did not send its version", pSp->m_stCurrentPortName);
		pSp->resetDevice();// Reset();
		return false;
	}
	if ((-1 == sDvcMsg.Find("OpenBCI"))
		|| (-1 == sDvcMsg.Find("ADS1299")) || (-1 == sDvcMsg.Find("0x3E"))
		|| (-1 == sDvcMsg.Find("LIS3DH ")) || (-1 == sDvcMsg.Find("0x33"))) {

		if ((-1 == sDvcMsg.Find("Failure")) || (-1 == sDvcMsg.Find("Communications timeout"))) {
			TRACE("OpenBCIAutoDetection: failed", pSp->m_stCurrentPortName);
			pSp->resetDevice();// Reset();
			return false;
		} else {
			AfxMessageBox(_T("OpenBCI USB DONGLE has been found. Is Cyton Board turned on?!"));
			TRACE("OpenBCIAutoDetection: device did not send its version", pSp->m_stCurrentPortName);
			pSp->resetDevice();// Reset();
			return false;
		}
	} else {
		TRACE("Found :%s is connected to %s \n", pSp->m_stCurrentPortName, sDvcMsg);
	}

	// detect daisy from boot message
	ASSERT(m_aDeviceConfigDetect);
	m_aDeviceConfigDetect->m_bIsValid = true;
	m_aDeviceConfigDetect->m_bIsEnabled = true;
	if (-1 == sDvcMsg.Find("Daisy")) {
		m_aDeviceConfigDetect->m_nDeviceType = HDWR_COM_OPENBCI_CYTON;// reportedDeviceType = HDWR_COM_OPENBCI_CYTON;
		m_sHdwrPortDevice.Format(_T("%s->OpenBci Cyton"), pSp->m_stCurrentPortName);
	} else { // assume its a regular 8 channel device
		m_aDeviceConfigDetect->m_nDeviceType = HDWR_COM_OPENBCI_DAISY;//reportedDeviceType = HDWR_COM_OPENBCI_DAISY;
		m_sHdwrPortDevice.Format(_T("%s->OpenBci Daisy"), pSp->m_stCurrentPortName);
	}

	//set the detected confi to active use, keep the detected copy for sanity check;
	pSp->m_sLinkDeviceType = sDvcMsg;
	pSp->m_nLinkDeviceID = m_aDeviceConfigDetect->m_nDeviceType;

	m_aDeviceConfigDetect->m_bIsValid = true;
	m_aDeviceConfigDetect->m_bIsEnabled = true;
	(*m_aDeviceConfigAct) = (*m_aDeviceConfigDetect);
	//// if daisy is reported, but configuration requested the 8 channel device, then disable the daisy module
	if (m_aDeviceConfigDetect) {
		if (m_aDeviceConfigDetect->m_nDeviceType == HDWR_COM_OPENBCI_DAISY &&
			m_aDeviceConfigUserSet->m_nDeviceType == HDWR_COM_OPENBCI_CYTON) {
			m_aDeviceConfigAct->m_nDeviceType = HDWR_COM_OPENBCI_CYTON;
			if (1 != pSp->writeCmdUc1('c', OPENBCI_CMD_TIMEMAX)) {//writeCmdC("c", 1) != 1) {
				pSp->resetDevice();

				TRACE("OpenBCIAutoDetection: disabling daisy module failed", pSp->m_stCurrentPortName);
			}
		}
	}

	// free serial port before creating serialhandler
	pSp->clearBuf();
	pSp->resetDevice();// Reset();

	amPostMessage(WMU_MEACQ_FIND_HDWR, 0,0);
	TRACE("Detect:%s-> OpenBCI success", pSp->m_stCurrentPortName);

	return true;
	//bool success = pSp->setupCom4Eeg(BAUD_115200);// configure(115200, PARITY_NONE, DATABITS_8, STOPBITS_10);

	//pSp->resetDevice();// .Reset();
	// give device time to boot
	//if (pSp->wait4ReadSyn(BOOT_TIME_OPENBCI) == false) {
	//	TRACE("OpenBCIAutoDetection: device did not answer.", pSp->m_stCurrentPortName);
	//	pSp->resetDevice();
	//}
	//	int n = pSp->getNumBytes4read();// GetNumBytesAvailable();

}


int CExgDriverBciOpen02FindHdwr::readOpenBciStatusChnl( CMegSerialPortxj* pSp,CAcqChnlGeomxj* pAcGeom)
{
	assert(pSp);
	assert(pAcGeom);
	if ((!pSp) || (!pAcGeom)) return false;

	//ZeroMemory(pOpmStat->ucBuf, READBUFSZ_QUSPIN);// sizeof(m_ucBuf));

	//read data;
	if (m_nBufPos4ReadStat >= READBUFSZ_OPENBCI) {
		m_nBufPos4ReadStat = m_nBufPos4ParseStat = 0; //nPos will automatically check and turn around;
	}
	DWORD nR = pSp->readEegWait(m_ucBuf4Stat, m_nBufPos4ReadStat, READBUFSZ_OPENBCI, OPENBCI_CMD_TIME, OPENBCI_CMD_TIMEMAX);//the buffer is enough for all the information;

	if (nR > 0) {

		CString sTmp;
		memcpy(sTmp.GetBufferSetLength(nR), m_ucBuf4Stat + m_nBufPos4ParseStat, nR); //sTmp.Format(("%s"), pZfm->ucBuf);
		sTmp.ReleaseBuffer(nR);

		m_DvcMsg += sTmp;
		m_nBufPos4ParseStat += nR;
		ASSERT(m_nBufPos4ReadStat == m_nBufPos4ParseStat); //sanity check;
	}

	parseString2SnsStatus(m_DvcMsg, pAcGeom);


	return true;
}


int CExgDriverBciOpen02FindHdwr::readOpenBciStatus()
{
	assert(m_pDeviceBci);
	assert(m_pDeviceBci->m_chnlGeomAry.Size() > 0);

	// onfigure channels
	if (!m_pDeviceBci->m_bDriverEnable) return false;
	if (m_nAcqStage < OPENBCI_ACQ_STAGE_HDWR_FOUND) {
		AfxMessageBox(_T("Please find hardware first!"));
		return false;
	}

	if ((OPENBCI_DRVWORK_READY2READ > m_nWorkMode)) {
		AfxMessageBox(_T("Please select hardware first!"));
		return false;
	}
	if ((OPENBCI_DRVWORK_READSNSSTAT == m_nWorkMode) ||
		(OPENBCI_DRVWORK_READ2STREAMDATA == m_nWorkMode)) {
		m_bStopReadStatus = true;
		m_bStopReadData = true;
		AfxMessageBox(_T("Reading in progress! Killing it..."));
		return false;
	}

	if (m_pWiThreadReadSnsStat) {
		AfxMessageBox(_T("Killing existing thread!, wait and try again!"));
		m_bStopReadStatus = true;
		Sleep(500);
		m_pWiThreadReadSnsStat = NULL;
	}

	const int nTc = m_pDeviceBci->m_chnlGeomAry.Size();
	int nOpenCom = 0;
	if (m_pCom2openBci) {
		nOpenCom = m_pCom2openBci->isOpen();
	}
	if ((nOpenCom <= 0) || (nTc <= 0)) {
		AfxMessageBox(_T("No Serial port or channel"));
		return false;
	}

	m_pWiThreadReadSnsStat = AfxBeginThread(&readOpenBciSnsStat, this);

	// start data receive thread
	assert(m_tAcqTime);
	m_tAcqTime->start();


	return true;
}
