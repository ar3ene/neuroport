#include "stdafx.h"
#include "QuSpinDriver.h"


CQuSpinDriver::CQuSpinDriver()
	:m_nWorkMode(QSPN_DRVWORK_UNKNOWN)
	, m_nAcqStage(QSPN_ACQ_STATE_NOTBGN)
	, m_dGain(0.33)
	, m_nCom2SnsCrnt(0)
	, m_pWiinThreadReadSnsStat(NULL)
	, m_nPauseReading(0)
{
	m_sHdwrPortDevice = "Com?->OpenBci?";
	m_bStopRead = false;

	m_pFaceMegSerialPort = NULL;
	//m_pCom2quspin = NULL;
	m_pDeviceQuspin = NULL;


	m_dSampleRate = 200;// mDevice->m_dSamplingRate;// GetSampleRate();

	m_nConnect2Device = false;

	this->m_pMegData = NULL;
	this->m_pMDTrial = NULL;
	m_pStimTrigxj = NULL;

}

CQuSpinDriver::~CQuSpinDriver()
{
	m_pFaceMegSerialPort = NULL;
	cleanDevice();
}

int CQuSpinDriver::cleanDevice()
{
	if (m_pDeviceQuspin) {
		delete m_pDeviceQuspin;
		m_pDeviceQuspin = NULL;
	}
	return true;
}

void* CQuSpinDriver::createDevice(uint32 deviceType)
{
	// check if its the correct device
	//ASSERT(IsDeviceSupported(deviceType));

	switch (deviceType) {
		case HDWR_COM_QUSPIN_MAGSNS:
			m_dSampleRate = 200;
			//setAcqIntvlTimer();
			return new CQuSpinDevicexj();
 		default:  /* shall not happen*/
			ASSERT(FALSE);
			return NULL;
	}

	return NULL;
}


QZFM4DTParamV1* CQuSpinDriver::getMagsnsParam(int nId)
{
	if (-1 == nId) {
		nId = m_nCom2SnsCrnt;
	}
	int nTc = m_aCom2sns.Size();
	if (nTc <= 0) return NULL;
 	if (nId < 0) return NULL;
	if (nId >= nTc) return NULL;
	m_nCom2SnsCrnt = nId;

	return m_aCom2sns[nId];

/*

	if (!m_pDeviceQuspin) return NULL;
	int nTc = m_pDeviceQuspin->m_chnlGeomAry.Size();
	if (nId < 0) return NULL;
	if (nId >= nTc) return NULL;

	return (QZFM4DTParamV1* )m_pDeviceQuspin->m_chnlGeomAry[nId]->pExData;
	*/
}


int CQuSpinDriver::getMagsnsTotal()
{
	int nTc = m_aCom2sns.Size();
 	return nTc;

	//if (!m_pDeviceQuspin) return 0;
	//return m_pDeviceQuspin->m_chnlGeomAry.Size();
}


CMegSerialPortxj* CQuSpinDriver::getCom4Sns(int nId)
{
	QZFM4DTParamV1* pOpm = getMagsnsParam(nId);
	if (!pOpm) return NULL;

	return pOpm->pCom2Qzfm;
}


int CQuSpinDriver::configSerialPort4Device(CMegSerialPortxj* pSp)
{
	if (!pSp) return false;
	//pSp->close();
	if (!pSp->isOpen()) {
	 	if(!pSp->openRW(pSp->m_stCurrentPortName, pSp->m_bOpenSyn, false)) return false;
 	}

	DCB* pDcb = pSp->getDCB();
	if ((!pDcb) || (sizeof(DCB) != pDcb->DCBlength)) {
		return NULL;
	}
	//8-n-1
	pDcb->BaudRate = CBR_115200;
	pDcb->ByteSize = 8;
	pDcb->Parity = NOPARITY;
	pDcb->StopBits = ONESTOPBIT;

	//no software flow control;
	pDcb->fOutX = false;
	pDcb->fInX = false;

	//no hardware flow control;
	pDcb->fOutxCtsFlow = false;
	pDcb->fOutxDsrFlow = false;
	pDcb->fDsrSensitivity = false;
	pDcb->fRtsControl = RTS_CONTROL_DISABLE;
	pDcb->fDtrControl = DTR_CONTROL_DISABLE;

	bool success = pSp->setDCB();
	if (!success)  return false;

	return success;
}


int CQuSpinDriver::parseString2SnsStatus(CStringA& sDvcMsg, QZFM4DTParamV1* pZfm)
{
	if (sDvcMsg.GetLength() <= 0) return false; //SNS_SIZE4INTEGRATE/We need this because a portion of the data may be read;

	pZfm->sRead4show = sDvcMsg;

	CStringA   sTmp;
	BOOL bNeedMoreData = false;
	while ((sDvcMsg.GetLength() > 0) && (!bNeedMoreData)) {
		//if the first one is not a data type, delete it;
		if ((0 != sDvcMsg.Find("#")) &&
			(0 != sDvcMsg.Find("|")) &&
			(0 != sDvcMsg.Find("~")) &&
			(0 != sDvcMsg.Find("!"))) {
			//TRACE("header delete:%s\n", sDvcMsg.Mid(0, 1));
			sDvcMsg.Delete(0, 1);
			continue;
		}

		//if the footer cannot find, wait for more data;
		int nEnd = sDvcMsg.Find("\n", 0);
		if (nEnd <= 0) {
			break;
			//bNeedMoreData = true;
			//continue;
		}

			// The digital stream from the sensor electronics is classified into four data types, identified by the first character as described below
		if (-1 != sDvcMsg.Find("#")) {

			//1. boot information;
			if ((-1 != sDvcMsg.Find("#START")) && (-1 != sDvcMsg.Find("QuSpin"))) {
				pZfm->nBootStart = ME_SNS_STATX_YES_ON;
				//TRACE("Found QuSpin Magnetometer successfully!\n");
			}

			if (-1 != pZfm->sDvcMsg.Find("#DSP")) {// # 	Sensor status and response messages 
				pZfm->nBootDspLoad = ME_SNS_STATX_YES_ON;
			}

			if ((-1 != pZfm->sDvcMsg.Find("#Init"))) {//from entered commands (as printed in the "Sensor Status" bar of the QuSpin sensor UI). 
				pZfm->nBootInit = ME_SNS_STATX_YES_ON;
			}

			//2. autostart information;
   			if ((-1 != pZfm->sDvcMsg.Find("#Cell and Laser Heater On"))) {//from entered commands (as printed in the "Sensor Status" bar of the QuSpin sensor UI). 
				pZfm->nAutoStarting = ME_SNS_STATX_YES_ON;
			}
 
   			if ((0 == pZfm->sDvcMsg.Find("# Heating"))) {//from entered commands (as printed in the "Sensor Status" bar of the QuSpin sensor UI). 
 				CStringA sH("# Heating");
				int nSz = sH.GetLength();  assert(nSz > 0);
				int nEnd = sDvcMsg.Find("\n", 0);
				if (nEnd > nSz) {
					pZfm->sHeatTemperature = sDvcMsg.Mid(nSz, nEnd-nSz+1);
 				}  
				pZfm->nCellHeating = ME_SNS_STATX_YES_ON;
			}

     		if ((-1 != pZfm->sDvcMsg.Find("#Locks Engaged")) ||
				(-1 != pZfm->sDvcMsg.Find("#Locks Turned On"))) {//from entered commands (as printed in the "Sensor Status" bar of the QuSpin sensor UI). 
				pZfm->nAutoStarted = ME_SNS_STATX_YES_ON;
			}


			//3. Field Zeroing information;
 			if ((0 == pZfm->sDvcMsg.Find("#All fields zero"))) {//from entered commands (as printed in the "Sensor Status" bar of the QuSpin sensor UI). 
				pZfm->nLedZeroFieldOffOn = ME_SNS_STATX_YES_ON;
			}

 			if ((0 == pZfm->sDvcMsg.Find("#Starting field zero"))) {//from entered commands (as printed in the "Sensor Status" bar of the QuSpin sensor UI). 
				pZfm->nLedFieldZeroing = ME_SNS_STATX_YES_ON;
			}

 			if ((-1 != pZfm->sDvcMsg.Find("#Field zeroing activated")) &&
				(-1 != pZfm->sDvcMsg.Find("all X, Y & Z"))) {//from entered commands (as printed in the "Sensor Status" bar of the QuSpin sensor UI). 
				pZfm->nFieldZeroXYZ = ME_SNS_STATX_YES_ON;
			}

			//4. calibrate


			//6. select sensitive axis
  			if ((-1 != pZfm->sDvcMsg.Find("#Sensitive")) &&
				(-1 != pZfm->sDvcMsg.Find("Both Y and Z"))) {//from entered commands (as printed in the "Sensor Status" bar of the QuSpin sensor UI). 
				pZfm->nSensitiveAxis = QuSpinSensitiveAxisYZ;
				m_nAcqStage = QSPN_ACQ_STATE_FIELDZERO00;
			}
  			if ((-1 != pZfm->sDvcMsg.Find("#Sensitive")) &&
				(-1 != pZfm->sDvcMsg.Find("Z alone"))) {//from entered commands (as printed in the "Sensor Status" bar of the QuSpin sensor UI). 
				pZfm->nSensitiveAxis = QuSpinSensitiveAxisZ;
				m_nAcqStage = QSPN_ACQ_STATE_FIELDZERO00;
			}
  			if ((-1 != pZfm->sDvcMsg.Find("#Sensitive")) &&
				(-1 != pZfm->sDvcMsg.Find("Y alone"))) {//from entered commands (as printed in the "Sensor Status" bar of the QuSpin sensor UI). 
				pZfm->nSensitiveAxis = QuSpinSensitiveAxisY;
				m_nAcqStage = QSPN_ACQ_STATE_FIELDZERO00;
			}

			//10, remove commands that parsed;
			int nB = sDvcMsg.Find("#");
			int nEnd = sDvcMsg.Find("\n", nB);
			if (nEnd > nB) {//if (nEnd < nB) nEnd = nB;
				int nSz = nEnd - nB + 1;
				if (nSz > 0) {
					pZfm->sStatus = sDvcMsg.Mid(nB, nSz);
					sDvcMsg.Delete(nB, nSz);
				}
				if (nB > 0) {
					sDvcMsg.Delete(0, nB);
				}
			} else {
				//no ending? need more data;
				bNeedMoreData = true;
			}
			//TRACE("boot begin:%d->%d (%d) \n", nB, nEnd, nSz);
			//TRACE(sDvcMsg + "\n");
		}
		
		if (0 == sDvcMsg.Find("|")) {//LED indicators

			if (-1 != sDvcMsg.Find("|10")) {// | 10 is Laser Off,
				pZfm->nLedLaserOffOn = ME_SNS_STATX_NO_OFF;
			} else if (-1 != sDvcMsg.Find("|11")) {// | 11 is Laser On, 
				pZfm->nLedLaserOffOn = ME_SNS_STATX_YES_ON;
			}

			if (-1 != sDvcMsg.Find("|20")) {// | 20 / | 21 is Cell Temperature Lock Off / On, 
				pZfm->nLedCellTempLockOffOn = ME_SNS_STATX_NO_OFF;
			} else if (-1 != sDvcMsg.Find("|21")) {
				pZfm->nLedCellTempLockOffOn = ME_SNS_STATX_YES_ON;
			}

			if (-1 != sDvcMsg.Find("|30")) {// //| 30 / | 31 is Laser Lock Off / On, 
				pZfm->nLedLaserLockOffOn = ME_SNS_STATX_NO_OFF;
			} else if (-1 != sDvcMsg.Find("|31")) {
				pZfm->nLedLaserLockOffOn = ME_SNS_STATX_YES_ON;
			}

			if (-1 != sDvcMsg.Find("|40")) {//| 40 / | 41 is Field Zero Off / On, 
				pZfm->nLedZeroFieldOffOn = ME_SNS_STATX_NO_OFF;
			} else if (-1 != sDvcMsg.Find("|41")) {
				pZfm->nLedZeroFieldOffOn = ME_SNS_STATX_YES_ON;
			}

			if (-1 != sDvcMsg.Find("|50")) {//| 50 / | 51 indicates Master / Slave sensor).
				pZfm->nLedMasterSlaveSns = ME_SNS_STATX_NO_OFF;	 //Master
			} else if (-1 != sDvcMsg.Find("|51")) {
				pZfm->nLedMasterSlaveSns = ME_SNS_STATX_YES_ON;	 //slave
			}

			int nB = sDvcMsg.Find("|");
			int nEnd = sDvcMsg.Find("\n", nB);
			if (nEnd > nB) {//if (nEnd < nB) nEnd = nB;
				int nSz = nEnd - nB + 1;
				if (nSz > 0)  sDvcMsg.Delete(nB, nSz);
				if (nB > 0) {
					sDvcMsg.Delete(0, nB);
				}
			} else {
				bNeedMoreData = true;
			}
			//TRACE("Led:%d->%d (%d) \n", nB, nEnd, nSz);
		}
		
		if (0 == sDvcMsg.Find("~")) {//Sensor parameter readout
			//To convert the raw field values, subtract 32768 from the 7 - digit number following the two digit identifier
			if (0 == sDvcMsg.Find("~04")) {//(~04 is cell temp error,
				int nB = sDvcMsg.Find("~04"); //should be 0;
				int nHeader = nB + 2; //2 digit;
				int nValue = nHeader + 7;
				sTmp = sDvcMsg.Mid(nHeader+1, nValue);
				pZfm->dCellTempError = atof(sTmp)-32768;
				pZfm->nOpmCellTempError = ME_SNS_STATX_YES_ON;
			}

			if (0 == sDvcMsg.Find("~05")) {//~05 is cell temp control voltage, 
  				int nB = sDvcMsg.Find("~05"); //should be 0;
				int nHeader = nB + 2; //2 digit;
				int nValue = nHeader + 7;
				sTmp = sDvcMsg.Mid(nHeader+1, nValue);
				pZfm->dCellTempCtlVtg = atof(sTmp)-32768;
 				pZfm->nOpmCellTempCtlVtg = ME_SNS_STATX_YES_ON;
			}

			if (0 == sDvcMsg.Find("~07")) {//~07 is Bz field, 
 				int nB = sDvcMsg.Find("~07");
				int nHeader = nB + 2; //2 digit;
				int nValue = nHeader + 7;
				sTmp = sDvcMsg.Mid(nHeader + 1, nValue);
				pZfm->dOpmFieldBz = atof(sTmp) - 32768;
 				 pZfm->nOpmFieldBz = ME_SNS_STATX_YES_ON;
			}

			if (-1 != sDvcMsg.Find("~08")) {///~08 is By field, 
				int nB = sDvcMsg.Find("~08");
				int nHeader = nB + 2; //2 digit;
				int nValue = nHeader + 7;
				sTmp = sDvcMsg.Mid(nHeader + 1, nValue);
				pZfm->dOpmFieldBy = atof(sTmp) - 32768;
				pZfm->nOpmFieldBy = ME_SNS_STATX_YES_ON;

			}

			if (-1 != sDvcMsg.Find("~09")) {//~09 is B0 field).To convert the raw field values, subtract 32768 from the 7 - digit number following the two digit identifier.For example, ~0733582.50 = (33582.50 ?32768) = 814.5 pT applied Bz field.
				int nB = sDvcMsg.Find("~09");
				int nHeader = nB + 2; //2 digit;
				int nValue = nHeader + 7;
				sTmp = sDvcMsg.Mid(nHeader + 1, nValue);
				pZfm->dOpmFieldB0 = atof(sTmp) - 32768;
 				pZfm->nOpmFieldB0 = ME_SNS_STATX_YES_ON;
			}

			int nB = sDvcMsg.Find("~");
			int nEnd = sDvcMsg.Find("\n", nB);
			if (nEnd > nB) {//if (nEnd < nB) nEnd = nB;
				int nSz = nEnd - nB + 1;
				if (nSz > 0)  sDvcMsg.Delete(nB, nSz);
				if (nB > 0) {
					sDvcMsg.Delete(0, nB);
				}
			} else {
				bNeedMoreData = true;
			}
			//TRACE("Field:%d->%d (%d) \n", nB, nEnd, nSz);

		}
		
		if (0 == sDvcMsg.Find("!")) { //Magnetometer digital data output
			//(24 - bit numbers shown in Figure 6).
			//To convert the raw output to pT, subtract 8388608 and then multiply by 0.01.
			//For example, !8400953 = (8400953 ?8388608) x 0.01 = 123.45 pT.
			int nB = sDvcMsg.Find("!");
 			//int nValue = 1 + 7;
			sTmp = sDvcMsg.Mid(1, 7);
			pZfm->dMagSignal = (atof(sTmp) - 8388608)*0.01;
			pZfm->nMagSignalStream = ME_SNS_STATX_YES_ON;

			int nEnd = sDvcMsg.Find("\n", nB);
			if (nEnd > nB) {//if (nEnd < nB) nEnd = nB;
				int nSz = nEnd - nB + 1;
				if (nSz > 0)  sDvcMsg.Delete(nB, nSz);
				if (nB > 0) {
					sDvcMsg.Delete(0, nB);
				}
			} else {
				bNeedMoreData = true;
			}
			//TRACE("data:%d->%d (%d) \n", nB, nEnd, nSz);
			//break;
		}
		//else {
		//	int nEnd = sDvcMsg.Find("\n", 0);
		//	//TRACE("delete:%s\n", sDvcMsg.Mid(0, (nEnd + 1)));
		//	sDvcMsg.Delete(0, (nEnd + 1));
		//}
	}

	return true;
}


int CQuSpinDriver::isQzfmAutoStartComplete()
{
	int nT  = m_aCom2sns.Size(); 
	for (int c = 0; c < nT; c++) {
		if (!m_aCom2sns[c]->nLedLaserOffOn) return false;
		if (!m_aCom2sns[c]->nLedCellTempLockOffOn) return false;
		if (!m_aCom2sns[c]->nLedLaserLockOffOn) return false;
 	}

	return true;
}


int CQuSpinDriver::isQzfmFieldZeroComplete()
{
	int nT = m_aCom2sns.Size();
	for (int c = 0; c < nT; c++) {
		if (!m_aCom2sns[c]->nLedZeroFieldOffOn) return false;
		if (!m_aCom2sns[c]->nLedFieldZeroing) return false;
	}

	return true;
}


int CQuSpinDriver::isQzfmCalibrateComplete()
{

	return true;
}
