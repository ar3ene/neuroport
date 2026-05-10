#pragma once
#include "QuSpinDriver.h"
class   AFX_EXT_CLASS CQuSpinDriver02FindHdwr : public CQuSpinDriver {
public:
	CQuSpinDriver02FindHdwr();
	~CQuSpinDriver02FindHdwr();
public:
	QZFM4DTParamV1*  detectDevices4com(CMegSerialPortxj* pSp, QZFM4DTParamV1* pZfm);

	int readQzfmStatS(CMegSerialPortxj* pSp, QZFM4DTParamV1*  pOpmStat);
	int readQzfmStatP(CMegSerialPortxj* pSp, QZFM4DTreadV1*  pOpmStat);

public:
	int detectDevices();
	int readQzfmStat();
	int closeAllPorts();
};



//if (-1 != pOpmStat->sDvcMsg.Find("#")) {
//	if ((-1 != pOpmStat->sDvcMsg.Find("#START")) && (-1 != pOpmStat->sDvcMsg.Find("QuSpin"))) {
//		pOpmStat->nBootStart = true;
//		TRACE("Found QuSpin Magnetometer successfully!\n");
//	}
//	if (-1 != pOpmStat->sDvcMsg.Find("#DSP")) {// # 	Sensor status and response messages 
//		pOpmStat->nBootDspLoad = true;
//	}

//	// The digital stream from the sensor electronics is classified into four data types, identified by the first character as described below
//	if (0 == pOpmStat->sDvcMsg.Find("#")) {// # 	Sensor status and response messages 
//		//from entered commands (as printed in the "Sensor Status" bar of the QuSpin sensor UI). 
//		//Figure 1 shows the sensor stream during firmware boot up.
//		pOpmStat->nBootInit = true;

//	}
//}

//if (0 == pOpmStat->sDvcMsg.Find("|")) {//LED indicators
//	if (-1 != pOpmStat->sDvcMsg.Find("|10")) {// | 10 is Laser Off,
//		pOpmStat->nLedLaserOffOn = 0;
//	} else if (-1 != pOpmStat->sDvcMsg.Find("|11")) {// | 11 is Laser On, 
//		pOpmStat->nLedLaserOffOn = 1;
//	}

//	if (-1 != pOpmStat->sDvcMsg.Find("|20")) {// | 20 / | 21 is Cell Temperature Lock Off / On, 
//		pOpmStat->nLedCellTempLockOffOn = 0;
//	} else if (-1 != pOpmStat->sDvcMsg.Find("|21")) {
//		pOpmStat->nLedCellTempLockOffOn = 1;
//	}

//	if (-1 != pOpmStat->sDvcMsg.Find("|30")) {// //| 30 / | 31 is Laser Lock Off / On, 
//		pOpmStat->nLedLaserLockOffOn = 0;
//	} else if (-1 != pOpmStat->sDvcMsg.Find("|31")) {
//		pOpmStat->nLedLaserLockOffOn = 1;
//	}

//	if (-1 != pOpmStat->sDvcMsg.Find("|40")) {//| 40 / | 41 is Field Zero Off / On, 
//		pOpmStat->nLedZeroFieldOffOn = 0;
//	} else if (-1 != pOpmStat->sDvcMsg.Find("|41")) {
//		pOpmStat->nLedZeroFieldOffOn = 1;
//	}

//	if (-1 != pOpmStat->sDvcMsg.Find("|50")) {//| 50 / | 51 indicates Master / Slave sensor).
//		pOpmStat->nMagSignalStream = 0;
//	} else if (-1 != pOpmStat->sDvcMsg.Find("|51")) {
//		pOpmStat->nMagSignalStream = 1;
//	}
//}

//if (0 == pOpmStat->sDvcMsg.Find("~")) {//Sensor parameter readout
//	if (-1 != pOpmStat->sDvcMsg.Find("~04")) {//(~04 is cell temp error,
//		pOpmStat->nOpmCellTempError = true;
//	}
//	if (-1 != pOpmStat->sDvcMsg.Find("~05")) {//~05 is cell temp control voltage, 
//		pOpmStat->nOpmCellTempCtlVtg = true;
//	}
//	if (-1 != pOpmStat->sDvcMsg.Find("~07")) {//~07 is Bz field, 
//		pOpmStat->nOpmFieldBz = true;

//		int nB = pOpmStat->sDvcMsg.Find("~07");
//		int nE1 = pOpmStat->sDvcMsg.Find("\n", nB);
//		int nE2 = pOpmStat->sDvcMsg.Find("\r", nB);
//		pOpmStat->sTmp = pOpmStat->sDvcMsg.Mid(nB, nE1 - nE2 + 1);
//		sscanf_s(pOpmStat->sTmp, "%f", &pOpmStat->dOpmFieldBz);
//		pOpmStat->dOpmFieldBz -= 32768;

//		//_stscanf(sTmp, "%f", )
//		//double d = atof(sTmp).
//	}
//	if (-1 != pOpmStat->sDvcMsg.Find("~08")) {///~08 is By field, 
//		pOpmStat->nOpmFieldBy = true;
//		int nB = pOpmStat->sDvcMsg.Find("~07");
//		int nE1 = pOpmStat->sDvcMsg.Find("\n", nB);
//		int nE2 = pOpmStat->sDvcMsg.Find("\r", nB);
//		pOpmStat->sTmp = pOpmStat->sDvcMsg.Mid(nB, nE1 - nE2 + 1);
//		sscanf_s(pOpmStat->sTmp, "%f", &pOpmStat->dOpmFieldBy);
//		pOpmStat->dOpmFieldBy -= 32768;

//	}
//	if (-1 != pOpmStat->sDvcMsg.Find("~09")) {//~09 is B0 field).To convert the raw field values, subtract 32768 from the 7 - digit number following the two digit identifier.For example, ~0733582.50 = (33582.50 – 32768) = 814.5 pT applied Bz field.
//		pOpmStat->nOpmFieldB0 = true;
//		int nB = pOpmStat->sDvcMsg.Find("~07");
//		int nE1 = pOpmStat->sDvcMsg.Find("\n", nB);
//		int nE2 = pOpmStat->sDvcMsg.Find("\r", nB);
//		pOpmStat->sTmp = pOpmStat->sDvcMsg.Mid(nB, nE1 - nE2 + 1);
//		sscanf_s(pOpmStat->sTmp, "%f", &pOpmStat->dOpmFieldB0);
//		pOpmStat->dOpmFieldB0 -= 32768;
//	}
//}

//if (0 == pOpmStat->sDvcMsg.Find("!")) { //Magnetometer digital data output
//	//(24 - bit numbers shown in Figure 6).
//	//To convert the raw output to pT, subtract 8388608 and then multiply by 0.01.
//	//For example, !8400953 = (8400953 – 8388608) x 0.01 = 123.45 pT.
//	pOpmStat->nMagSignalStream = true;
//	break;

//}
