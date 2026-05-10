#include "stdafx.h"
#include "QuSpinDriver03Setup.h"


CQuSpinDriver03Setup::CQuSpinDriver03Setup()
{
}


CQuSpinDriver03Setup::~CQuSpinDriver03Setup()
{
}


CStringA CQuSpinDriver03Setup::autoStart(int nChnl, BOOL bAll, BOOL bReadRspns)
{
	CStringA buff;// ("No QuSpin!");
	m_nAcqStage = QSPN_ACQ_STATE_FIELDZEROING;
	if (bAll) {
		CStringA tmp;
		int nTc = m_aCom2sns.Size();
		for (int c = 0; c < nTc; c++) {
			CMegSerialPortxj*  pCom2quspin = getCom4Sns(c);
			if (!pCom2quspin) continue;
			if (0 == pCom2quspin->writeCmdUc1('>', QUSPIN_CMD_TIME_MAX)) {//> 62 	Initiate the automated sensor startup routines;
				TRACE(_T("Send autostart failed:%d %s \n"), c, pCom2quspin->m_stCurrentPortName);
			}

			if (bReadRspns) {
				addInfoStatus(pCom2quspin->m_stCurrentPortName);
				tmp.Format("\n Auto Start: %d \n", 1 + c);

				Sleep(QUSPIN_CMD_TIME_MAX); //waiting for setup
 				tmp += pCom2quspin->readWaitAll2StrA(QUSPIN_DATA_TIME, QUSPIN_DATA_TIME_MAX);

				buff += tmp;
				addInfoStatus(CString(tmp));

			}
		}
	} else {
		CMegSerialPortxj*  pCom2quspin = getCom4Sns(nChnl);
		if (!pCom2quspin) return buff;
 
		if (0 == pCom2quspin->writeCmdUc1('>', QUSPIN_CMD_TIME_MAX)) {//> 62 	Initiate the automated sensor startup routines;
			TRACE(_T("Send autostart failed:%d %s \n"), m_nCom2SnsCrnt, pCom2quspin->m_stCurrentPortName);
		}

		if (bReadRspns) {
			addInfoStatus(pCom2quspin->m_stCurrentPortName);
			buff.Format("\n Auto Start: %d \n", 1 + m_nCom2SnsCrnt);

			Sleep(QUSPIN_CMD_TIME_MAX); //waiting for setup
			buff += pCom2quspin->readWaitAll2StrA(QUSPIN_DATA_TIME, QUSPIN_DATA_TIME_MAX);

			addInfoStatus(CString(buff));
		}
	}
	m_nAcqStage = QSPN_ACQ_STATE_AUTOSTARTED;

	return buff;
}


CStringA CQuSpinDriver03Setup::FieldZeroON(int nChnl, int bAll, int bReadMsg)
{

	CStringA buff;// ("No QuSpin!");
	m_nAcqStage = QSPN_ACQ_STATE_FIELDZEROING;
	if (bAll) {
		CStringA tmp;
		int nTc = m_aCom2sns.Size();
		for (int c = 0; c < nTc; c++) {
			CMegSerialPortxj*  pCom2quspin = getCom4Sns(c);
			if (!pCom2quspin) continue;
			pCom2quspin->clearBuf();

			if (0 == pCom2quspin->writeCmdUc1('D', QUSPIN_CMD_TIME_MAX)) {//q = 113  -> master
				TRACE(_T("Send querySerialNumber failed:%d %s \n"), c, pCom2quspin->m_stCurrentPortName);
			}

			if (bReadMsg) {
				addInfoStatus(pCom2quspin->m_stCurrentPortName);
				tmp.Format("\n Field Zeroing: %d \n", 1 + c);

				Sleep(QUSPIN_CMD_TIME_MAX); //waiting for setup
				tmp += pCom2quspin->readWaitAll2StrA(QUSPIN_CMD_TIME_MIN, QUSPIN_CMD_TIME_MAX);

				buff += tmp;
				addInfoStatus(CString(tmp));
				//TRACE(tmp); too big to trace// _T("%s-> \n %s \n"), pCom2quspin->m_stCurrentPortName, tmp);
			}
		}
	} else {
		CMegSerialPortxj*  pCom2quspin = getCom4Sns(nChnl);
		if (!pCom2quspin) return buff;
		pCom2quspin->clearBuf();

		if (0 == pCom2quspin->writeCmdUc1('D', QUSPIN_CMD_TIME_MAX)) {//q = 113  -> master
			TRACE(_T("Send Field Zeroing failed:%d %s \n"), 1 + m_nCom2SnsCrnt, pCom2quspin->m_stCurrentPortName);
		}

		if (bReadMsg) {
			addInfoStatus(pCom2quspin->m_stCurrentPortName);
			buff.Format("\n Field Zeroing: %d \n", 1 + m_nCom2SnsCrnt);

			Sleep(QUSPIN_CMD_TIME_MAX);//waiting for message from the command;
			buff += pCom2quspin->readWaitAll2StrA(QUSPIN_CMD_TIME_MIN, QUSPIN_CMD_TIME_MAX);

			addInfoStatus(CString(buff));
		}
	}
	m_nAcqStage = QSPN_ACQ_STATE_FIELDZEROING;

	return buff;
}


CStringA CQuSpinDriver03Setup::FieldZeroOff(int nChnl, int bAll, int bReadMsg)
{

	CStringA buff;// ("No QuSpin!");
	m_nAcqStage = QSPN_ACQ_STATE_FIELDZEROING;
	if (bAll) {
		CStringA tmp;
		int nTc = m_aCom2sns.Size();
		for (int c = 0; c < nTc; c++) {
			CMegSerialPortxj*  pCom2quspin = getCom4Sns(c);
			if (!pCom2quspin) continue;
			pCom2quspin->clearBuf();

			if (0 == pCom2quspin->writeCmdUc1('E', QUSPIN_CMD_TIME_MAX)) {//q = 113  -> master
				TRACE(_T("Send Field Zeroing off failed:%d %s \n"), 1 +c, pCom2quspin->m_stCurrentPortName);
			}

			if (bReadMsg) {
				addInfoStatus(pCom2quspin->m_stCurrentPortName);
				tmp.Format("\n Field Zeroing off : %d \n", 1 + c);

				Sleep(QUSPIN_CMD_TIME_MAX); //waiting for setup
				tmp += pCom2quspin->readWaitAll2StrA(QUSPIN_CMD_TIME_MIN, QUSPIN_CMD_TIME_MAX);

				buff += tmp;
				addInfoStatus(CString(tmp));
				//TRACE(tmp); too big to trace// _T("%s-> \n %s \n"), pCom2quspin->m_stCurrentPortName, tmp);
			}
		}
	} else {
		CMegSerialPortxj*  pCom2quspin = getCom4Sns(nChnl);
		if (!pCom2quspin) return buff;
		pCom2quspin->clearBuf();

		if (0 == pCom2quspin->writeCmdUc1('E', QUSPIN_CMD_TIME_MAX)) {//q = 113  -> master
			TRACE(_T("Send Field Zeroing off failed:%d %s \n"), 1 + m_nCom2SnsCrnt, pCom2quspin->m_stCurrentPortName);
		}

		if (bReadMsg) {
			addInfoStatus(pCom2quspin->m_stCurrentPortName);
			buff.Format("\n Field Zeroing off: %d \n", 1 + m_nCom2SnsCrnt);

			Sleep(QUSPIN_CMD_TIME_MAX);//waiting for message from the command;
			buff += pCom2quspin->readWaitAll2StrA(QUSPIN_CMD_TIME_MIN, QUSPIN_CMD_TIME_MAX);

			addInfoStatus(CString(buff));
		}
	}
	m_nAcqStage = QSPN_ACQ_STATE_FIELDZEROED;

	return buff;
}


CStringA CQuSpinDriver03Setup::fieldZeroXYZaxes(int nChnl, int bAll, int bReadMsg)
{

	CStringA buff;// ("No QuSpin!");
	if (bAll) {
		CStringA tmp;
		int nTc = m_aCom2sns.Size();
		for (int c = 0; c < nTc; c++) {
			CMegSerialPortxj*  pCom2quspin = getCom4Sns(c);
			if (!pCom2quspin) continue;
			pCom2quspin->clearBuf();

			if (0 == pCom2quspin->writeCmdUc1('i', QUSPIN_CMD_TIME_MAX)) {//q = 113  -> master
				TRACE(_T("Send XYZ Field Zeroing failed:%d %s \n"), c, pCom2quspin->m_stCurrentPortName);
			}


			if (bReadMsg) {
				addInfoStatus(pCom2quspin->m_stCurrentPortName);
				tmp.Format("\n XYZ Field Zeroing: %d \n", 1 + c);

				Sleep(QUSPIN_CMD_TIME_MAX); //waiting for setup
				tmp += pCom2quspin->readWaitAll2StrA(QUSPIN_CMD_TIME_MIN, QUSPIN_CMD_TIME_MAX);

				buff += tmp;
				addInfoStatus(CString(tmp));
				//TRACE(tmp); too big to trace// _T("%s-> \n %s \n"), pCom2quspin->m_stCurrentPortName, tmp);
			}
		}
	} else {
		CMegSerialPortxj*  pCom2quspin = getCom4Sns(nChnl);
		if (!pCom2quspin) return buff;
		pCom2quspin->clearBuf();

		if (0 == pCom2quspin->writeCmdUc1('i', QUSPIN_CMD_TIME_MAX)) {//q = 113  -> master
			TRACE(_T("Send XYZ Field Zeroing failed:%d %s \n"), nChnl, pCom2quspin->m_stCurrentPortName);
		}

		if (bReadMsg) {
			addInfoStatus(pCom2quspin->m_stCurrentPortName);
			buff.Format("\n XYZ Field Zeroing: %d \n", 1 + m_nCom2SnsCrnt);

			Sleep(QUSPIN_CMD_TIME_MAX);//waiting for message from the command;
			buff += pCom2quspin->readWaitAll2StrA(QUSPIN_CMD_TIME_MIN, QUSPIN_CMD_TIME_MAX);

			addInfoStatus(CString(buff));
		}
	}
	return buff;
}


CStringA CQuSpinDriver03Setup::fieldZeroYZaxes(int nChnl, int bAll, int bReadMsg)
{
 
	CStringA buff;// ("No QuSpin!");
	if (bAll) {
		CStringA tmp;
		int nTc = m_aCom2sns.Size();
		for (int c = 0; c < nTc; c++) {
			CMegSerialPortxj*  pCom2quspin = getCom4Sns(c);
			if (!pCom2quspin) continue;
			pCom2quspin->clearBuf();

			if (0 == pCom2quspin->writeCmdUc1('h', QUSPIN_CMD_TIME_MAX)) {//q = 113  -> master
				TRACE(_T("Send YZ Field Zeroing failed:%d %s \n"), c, pCom2quspin->m_stCurrentPortName);
			}


			if (bReadMsg) {
				addInfoStatus(pCom2quspin->m_stCurrentPortName);
				tmp.Format("\n YZ Field Zeroing: %d \n", 1 + c);

				Sleep(QUSPIN_CMD_TIME_MAX); //waiting for setup
				tmp += pCom2quspin->readWaitAll2StrA(QUSPIN_CMD_TIME_MIN, QUSPIN_CMD_TIME_MAX);

				buff += tmp;
				addInfoStatus(CString(tmp));
				//TRACE(tmp); too big to trace// _T("%s-> \n %s \n"), pCom2quspin->m_stCurrentPortName, tmp);
			}
		}
	} else {
		CMegSerialPortxj*  pCom2quspin = getCom4Sns(nChnl);
		if (!pCom2quspin) return buff;
		pCom2quspin->clearBuf();

		if (0 == pCom2quspin->writeCmdUc1('h', QUSPIN_CMD_TIME_MAX)) {//q = 113  -> master
			TRACE(_T("Send YZ Field Zeroing failed:%d %s \n"), nChnl, pCom2quspin->m_stCurrentPortName);
		}

		if (bReadMsg) {
			addInfoStatus(pCom2quspin->m_stCurrentPortName);
			buff.Format("\n YZ Field Zeroing: %d \n", 1 + m_nCom2SnsCrnt);

			Sleep(QUSPIN_CMD_TIME_MAX);//waiting for message from the command;
			buff += pCom2quspin->readWaitAll2StrA(QUSPIN_CMD_TIME_MIN, QUSPIN_CMD_TIME_MAX);

			addInfoStatus(CString(buff));
		}
	}
	return buff;
}


CStringA CQuSpinDriver03Setup::fieldReset(int nChnl, int bAll, int bReadMsg)
{
 
	CStringA buff;// ("No QuSpin!");
	if (bAll) {
		CStringA tmp;
		int nTc = m_aCom2sns.Size();
		for (int c = 0; c < nTc; c++) {
			CMegSerialPortxj*  pCom2quspin = getCom4Sns(c);
			if (!pCom2quspin) continue;
			pCom2quspin->clearBuf();

			if (0 == pCom2quspin->writeCmdUc1('V', QUSPIN_CMD_TIME_MAX)) {//q = 113  -> master
				TRACE(_T("Send Field Reset failed:%d %s \n"), c, pCom2quspin->m_stCurrentPortName);
			}


			if (bReadMsg) {
				addInfoStatus(pCom2quspin->m_stCurrentPortName);
				tmp.Format("\n Field Reset : %d \n", 1 + c);

				Sleep(QUSPIN_CMD_TIME_MAX); //waiting for setup
				tmp += pCom2quspin->readWaitAll2StrA(QUSPIN_CMD_TIME_MIN, QUSPIN_CMD_TIME_MAX);

				buff += tmp;
				addInfoStatus(CString(tmp));
				//TRACE(tmp); too big to trace// _T("%s-> \n %s \n"), pCom2quspin->m_stCurrentPortName, tmp);
			}
		}
	} else {
		CMegSerialPortxj*  pCom2quspin = getCom4Sns(nChnl);
		if (!pCom2quspin) return buff;
		pCom2quspin->clearBuf();

		if (0 == pCom2quspin->writeCmdUc1('V', QUSPIN_CMD_TIME_MAX)) {//q = 113  -> master
			TRACE(_T("Send Field Reset  failed:%d %s \n"), nChnl, pCom2quspin->m_stCurrentPortName);
		}

		if (bReadMsg) {
			addInfoStatus(pCom2quspin->m_stCurrentPortName);
			buff.Format("\n Field Reset: %d \n", 1 + m_nCom2SnsCrnt);

			Sleep(QUSPIN_CMD_TIME_MAX);//waiting for message from the command;
			buff += pCom2quspin->readWaitAll2StrA(QUSPIN_CMD_TIME_MIN, QUSPIN_CMD_TIME_MAX);

			addInfoStatus(CString(buff));
		}
	}
	return buff;
}


CStringA  CQuSpinDriver03Setup::calibrate(int nChnl, int bAll, int bReadMsg)
{

	CStringA buff;// ("No QuSpin!");
	m_nAcqStage = QSPN_ACQ_STATE_CALIBRATING;
	if (bAll) {
		CStringA tmp;
		int nTc = m_aCom2sns.Size();
		for (int c = 0; c < nTc; c++) {
			CMegSerialPortxj*  pCom2quspin = getCom4Sns(c);
			if (!pCom2quspin) continue;
			pCom2quspin->clearBuf();

			if (0 == pCom2quspin->writeCmdUc1('9', QUSPIN_CMD_TIME_MAX)) 
			{//q = 113  -> master
				TRACE(_T("Send querySerialNumber failed:%d %s \n"), c, pCom2quspin->m_stCurrentPortName);
			}
			

			if (bReadMsg) {
				addInfoStatus(pCom2quspin->m_stCurrentPortName);
				tmp.Format("\n Calibrate: %d \n", 1 + c);

				Sleep(QUSPIN_CMD_TIME_MAX); //waiting for setup
				tmp += pCom2quspin->readWaitAll2StrA(QUSPIN_CMD_TIME_MIN, QUSPIN_CMD_TIME_MAX);

				buff += tmp;
				addInfoStatus(CString(tmp));
				//TRACE(tmp); too big to trace// _T("%s-> \n %s \n"), pCom2quspin->m_stCurrentPortName, tmp);
			}
		}
	} else {
		CMegSerialPortxj*  pCom2quspin = getCom4Sns(nChnl);
		if (!pCom2quspin) return buff;
		pCom2quspin->clearBuf();
 
		if (0 == pCom2quspin->writeCmdUc1('9', QUSPIN_CMD_TIME_MAX)) {//q = 113  -> master
			TRACE(_T("Send querySerialNumber failed:%d %s \n"), nChnl, pCom2quspin->m_stCurrentPortName);
		}
 
		if (bReadMsg) {
			addInfoStatus(pCom2quspin->m_stCurrentPortName);
			buff.Format("\n Calibrate: %d \n", 1 + m_nCom2SnsCrnt);

			Sleep(QUSPIN_CMD_TIME_MAX);//waiting for message from the command;
			buff += pCom2quspin->readWaitAll2StrA(QUSPIN_CMD_TIME_MIN, QUSPIN_CMD_TIME_MAX);

			addInfoStatus(CString(buff));
		}
	}

	m_nAcqStage = QSPN_ACQ_STATE_CALIBRATED;

	return buff;
}


CStringA CQuSpinDriver03Setup::sensitiveAxisZ(int nChnl, int bAll, int bReadMsg)
{

	CStringA buff;// ("No QuSpin!");
	m_nAcqStage = QSPN_ACQ_STATE_SENSAXISING;
	if (bAll) {
		CStringA tmp;
		int nTc = m_aCom2sns.Size();
		for (int c = 0; c < nTc; c++) {
			CMegSerialPortxj*  pCom2quspin = getCom4Sns(c);
			if (!pCom2quspin) continue;
			pCom2quspin->clearBuf();

			if (0 == pCom2quspin->writeCmdUc1('C', QUSPIN_CMD_TIME_MAX)) {//q = 113  -> master
				TRACE(_T("Send Mode Z failed:%d %s \n"), c, pCom2quspin->m_stCurrentPortName);
			}


			if (bReadMsg) {
				addInfoStatus(pCom2quspin->m_stCurrentPortName);
				tmp.Format("\n Mode Z : %d \n", 1 + c);

				Sleep(QUSPIN_CMD_TIME_MAX); //waiting for setup
				tmp += pCom2quspin->readWaitAll2StrA(QUSPIN_CMD_TIME_MIN, QUSPIN_CMD_TIME_MAX);

				buff += tmp;
				addInfoStatus(CString(tmp));
				//TRACE(tmp); too big to trace// _T("%s-> \n %s \n"), pCom2quspin->m_stCurrentPortName, tmp);
			}
		}
	} else {
		CMegSerialPortxj*  pCom2quspin = getCom4Sns(nChnl);
		if (!pCom2quspin) return buff;
		pCom2quspin->clearBuf();

		if (0 == pCom2quspin->writeCmdUc1('C', QUSPIN_CMD_TIME_MAX)) {//q = 113  -> master
			TRACE(_T("Send Mode Z failed:%d %s \n"), nChnl, pCom2quspin->m_stCurrentPortName);
		}

		if (bReadMsg) {
			addInfoStatus(pCom2quspin->m_stCurrentPortName);
			buff.Format("\n Mode Z: %d \n", 1 + m_nCom2SnsCrnt);

			Sleep(QUSPIN_CMD_TIME_MAX);//waiting for message from the command;
			buff += pCom2quspin->readWaitAll2StrA(QUSPIN_CMD_TIME_MIN, QUSPIN_CMD_TIME_MAX);

			addInfoStatus(CString(buff));
		}
	}
	m_nAcqStage = QSPN_ACQ_STATE_SENSAXISED;

	return buff;
}


CStringA CQuSpinDriver03Setup::sensitiveAxisY(int nChnl, int bAll, int bReadMsg)
{

	CStringA buff;// ("No QuSpin!");
	m_nAcqStage = QSPN_ACQ_STATE_SENSAXISING;

	if (bAll) {
		CStringA tmp;
		int nTc = m_aCom2sns.Size();
		for (int c = 0; c < nTc; c++) {
			CMegSerialPortxj*  pCom2quspin = getCom4Sns(c);
			if (!pCom2quspin) continue;
			pCom2quspin->clearBuf();

			if (0 == pCom2quspin->writeCmdUc1('F', QUSPIN_CMD_TIME_MAX)) {//q = 113  -> master
				TRACE(_T("Send Mode Z failed:%d %s \n"), c, pCom2quspin->m_stCurrentPortName);
			}


			if (bReadMsg) {
				addInfoStatus(pCom2quspin->m_stCurrentPortName);
				tmp.Format("\n Mode Y : %d \n", 1 + c);

				Sleep(QUSPIN_CMD_TIME_MAX); //waiting for setup
				tmp += pCom2quspin->readWaitAll2StrA(QUSPIN_CMD_TIME_MIN, QUSPIN_CMD_TIME_MAX);

				buff += tmp;
				addInfoStatus(CString(tmp));
				//TRACE(tmp); too big to trace// _T("%s-> \n %s \n"), pCom2quspin->m_stCurrentPortName, tmp);
			}
		}
	} else {
		CMegSerialPortxj*  pCom2quspin = getCom4Sns(nChnl);
		if (!pCom2quspin) return buff;
		pCom2quspin->clearBuf();

		if (0 == pCom2quspin->writeCmdUc1('F', QUSPIN_CMD_TIME_MAX)) {//q = 113  -> master
			TRACE(_T("Send Mode Y failed:%d %s \n"), nChnl, pCom2quspin->m_stCurrentPortName);
		}

		if (bReadMsg) {
			addInfoStatus(pCom2quspin->m_stCurrentPortName);
			buff.Format("\n Mode Y: %d \n", 1 + m_nCom2SnsCrnt);

			Sleep(QUSPIN_CMD_TIME_MAX);//waiting for message from the command;
			buff += pCom2quspin->readWaitAll2StrA(QUSPIN_CMD_TIME_MIN, QUSPIN_CMD_TIME_MAX);

			addInfoStatus(CString(buff));
		}
	}
	m_nAcqStage = QSPN_ACQ_STATE_SENSAXISED;

	return buff;
}


CStringA CQuSpinDriver03Setup::sensitiveAxisYZ(int nChnl, int bAll, int bReadMsg)
{

	CStringA buff;// ("No QuSpin!");
	m_nAcqStage = QSPN_ACQ_STATE_SENSAXISING;

	if (bAll) {
		CStringA tmp;
		int nTc = m_aCom2sns.Size();
		for (int c = 0; c < nTc; c++) {
			CMegSerialPortxj*  pCom2quspin = getCom4Sns(c);
			if (!pCom2quspin) continue;
			pCom2quspin->clearBuf();

			if (0 == pCom2quspin->writeCmdUc1('B', QUSPIN_CMD_TIME_MAX)) {//q = 113  -> master
				TRACE(_T("Send Dual YZ failed:%d %s \n"), c, pCom2quspin->m_stCurrentPortName);
			}


			if (bReadMsg) {
				addInfoStatus(pCom2quspin->m_stCurrentPortName);
				tmp.Format("\n Dual YZ : %d \n", 1 + c);

				Sleep(QUSPIN_CMD_TIME_MAX); //waiting for setup
				tmp += pCom2quspin->readWaitAll2StrA(QUSPIN_CMD_TIME_MIN, QUSPIN_CMD_TIME_MAX);

				buff += tmp;
				addInfoStatus(CString(tmp));
				//TRACE(tmp); too big to trace// _T("%s-> \n %s \n"), pCom2quspin->m_stCurrentPortName, tmp);
			}
		}
	} else {
		CMegSerialPortxj*  pCom2quspin = getCom4Sns(nChnl);
		if (!pCom2quspin) return buff;
		pCom2quspin->clearBuf();

		if (0 == pCom2quspin->writeCmdUc1('B', QUSPIN_CMD_TIME_MAX)) {//q = 113  -> master
			TRACE(_T("Send Dual YZ failed:%d %s \n"), nChnl, pCom2quspin->m_stCurrentPortName);
		}

		if (bReadMsg) {
			addInfoStatus(pCom2quspin->m_stCurrentPortName);
			buff.Format("\n Dual YZ: %d \n", 1 + m_nCom2SnsCrnt);

			Sleep(QUSPIN_CMD_TIME_MAX);//waiting for message from the command;
			buff += pCom2quspin->readWaitAll2StrA(QUSPIN_CMD_TIME_MIN, QUSPIN_CMD_TIME_MAX);

			addInfoStatus(CString(buff));
		}
	}

	m_nAcqStage = QSPN_ACQ_STATE_SENSAXISED;

	return buff;
}


CStringA CQuSpinDriver03Setup::setAnalogOutGain(int nGainType, int nChnl, int bAll, int bReadMsg)
{
	CStringA buff;// ("No QuSpin!");
	if (bAll) {
		CStringA tmp;
		int nTc = m_aCom2sns.Size();
		for (int c = 0; c < nTc; c++) {
			CMegSerialPortxj*  pCom2quspin = getCom4Sns(c);
			if (!pCom2quspin) continue;
			pCom2quspin->clearBuf();

			switch (nGainType) {
				case QspAnaOutGain033:
					if (0 == pCom2quspin->writeCmdUc1('a', QUSPIN_CMD_TIME_MAX)) {//a 	97 	Set the analog output gain to 0.33 times default (0.9 V/nT)
						TRACE(_T("Send gain to 0.33 failed:%d %s \n"), nChnl, pCom2quspin->m_stCurrentPortName);
					}
					break;
				case QspAnaOutGain1:
					if (0 == pCom2quspin->writeCmdUc1('`', QUSPIN_CMD_TIME_MAX)) {// 	` 	96 	Set the analog output gain to 1 (2.7 V/nT)
						TRACE(_T("Send gain to 1 failed:%d %s \n"), nChnl, pCom2quspin->m_stCurrentPortName);
					}
					break;
				case QspAnaOutGain3:
					if (0 == pCom2quspin->writeCmdUc1('b', QUSPIN_CMD_TIME_MAX)) {//b 	98 	Set the analog output gain to 3 times default (8.1 V/nT)
						TRACE(_T("Send gain to 3 failed:%d %s \n"), nChnl, pCom2quspin->m_stCurrentPortName);
					}
					break;
				default:
					assert(false);
			}


			if (bReadMsg) {
				addInfoStatus(pCom2quspin->m_stCurrentPortName);
				tmp.Format("\n set gain : %d \n", 1 + c);

				Sleep(QUSPIN_CMD_TIME_MAX); //waiting for setup
				tmp += pCom2quspin->readWaitAll2StrA(QUSPIN_CMD_TIME_MIN, QUSPIN_CMD_TIME_MAX);

				buff += tmp;
				addInfoStatus(CString(tmp));
				//TRACE(tmp); too big to trace// _T("%s-> \n %s \n"), pCom2quspin->m_stCurrentPortName, tmp);
			}
		}
	} else {
		CMegSerialPortxj*  pCom2quspin = getCom4Sns(nChnl);
		if (!pCom2quspin) return buff;
		pCom2quspin->clearBuf();

		switch (nGainType) {
			case QspAnaOutGain033:
				if (0 == pCom2quspin->writeCmdUc1('a', QUSPIN_CMD_TIME_MAX)) {//a 	97 	Set the analog output gain to 0.33 times default (0.9 V/nT)
					TRACE(_T("Send gain to 0.33 failed:%d %s \n"), nChnl, pCom2quspin->m_stCurrentPortName);
 				}
				break;
			case QspAnaOutGain1:
				if (0 == pCom2quspin->writeCmdUc1('`', QUSPIN_CMD_TIME_MAX)) {// 	` 	96 	Set the analog output gain to default (2.7 V/nT)
					TRACE(_T("Send gain to 1 failed:%d %s \n"), nChnl, pCom2quspin->m_stCurrentPortName);
				}
				break;
			case QspAnaOutGain3:
				if (0 == pCom2quspin->writeCmdUc1('b', QUSPIN_CMD_TIME_MAX)) {//b 	98 	Set the analog output gain to 3 times default (8.1 V/nT)
					TRACE(_T("Send gain to 3 failed:%d %s \n"), nChnl, pCom2quspin->m_stCurrentPortName);
				}
				break;
			default:
				assert(false);
		}

		if (bReadMsg) {
			addInfoStatus(pCom2quspin->m_stCurrentPortName);
			buff.Format("\n Set Gain: %d \n", 1 + m_nCom2SnsCrnt);

			Sleep(QUSPIN_CMD_TIME_MAX);//waiting for message from the command;
			buff += pCom2quspin->readWaitAll2StrA(QUSPIN_CMD_TIME_MIN, QUSPIN_CMD_TIME_MAX);

			addInfoStatus(CString(buff));
		}
	}
	return buff;
}


CStringA CQuSpinDriver03Setup::reboot(int nChnl, int bAll, int bReadMsg)
{
 
	CStringA buff;// ("No QuSpin!");
	if (bAll) {
		CStringA tmp;
		int nTc = m_aCom2sns.Size();
		for (int c = 0; c < nTc; c++) {
			CMegSerialPortxj*  pCom2quspin = getCom4Sns(c);
			if (!pCom2quspin) continue;
			pCom2quspin->clearBuf();

			if (0 == pCom2quspin->writeCmdUc1('e', QUSPIN_CMD_TIME_MAX)) {//q = 113  -> master
				TRACE(_T("Send BootCommand failed:%d %s \n"), c, pCom2quspin->m_stCurrentPortName);
			}

			if (bReadMsg) {
				addInfoStatus(pCom2quspin->m_stCurrentPortName);
				tmp.Format("\n BootCommand: %d \n", 1 + c);

				Sleep(QUSPIN_CMD_TIME_MAX); //waiting for setup
				tmp += pCom2quspin->readWaitAll2StrA(QUSPIN_CMD_TIME_MIN, QUSPIN_CMD_TIME_MAX);

				buff += tmp;
				addInfoStatus(CString(tmp));
				//TRACE(tmp); too big to trace// _T("%s-> \n %s \n"), pCom2quspin->m_stCurrentPortName, tmp);
			}
		}
	} else {
		CMegSerialPortxj*  pCom2quspin = getCom4Sns(nChnl);
		if (!pCom2quspin) return buff;
		pCom2quspin->clearBuf();

		if (0 == pCom2quspin->writeCmdUc1('e', QUSPIN_CMD_TIME_MAX)) {//q = 113  -> master
			TRACE(_T("Send BootCommand failed:%d %s \n"), nChnl, pCom2quspin->m_stCurrentPortName);
		}

		if (bReadMsg) {
			addInfoStatus(pCom2quspin->m_stCurrentPortName);
			buff.Format("\n BootCommand: %d \n", 1 + m_nCom2SnsCrnt);

			Sleep(QUSPIN_CMD_TIME_MAX);//waiting for message from the command;
			buff += pCom2quspin->readWaitAll2StrA(QUSPIN_CMD_TIME_MIN, QUSPIN_CMD_TIME_MAX);

			addInfoStatus(CString(buff));
		}
	}

	return buff;
}


CStringA CQuSpinDriver03Setup::streamStart(int nChnl, int bAll, int bReadMsg)
{
	CStringA buff;// ("No QuSpin!");
	if (bAll) {
		CStringA tmp;
		int nTc = m_aCom2sns.Size();
		for (int c = 0; c < nTc; c++) {
			CMegSerialPortxj*  pCom2quspin = getCom4Sns(c);
			if (!pCom2quspin) continue;
			pCom2quspin->clearBuf();

			if (0 == pCom2quspin->writeCmdUc1('7', QUSPIN_CMD_TIME_MAX)) {//q = 113  -> master
				TRACE(_T("Send Start-Stream failed:%d %s \n"), c, pCom2quspin->m_stCurrentPortName);
			}

			if (bReadMsg) {
				addInfoStatus(pCom2quspin->m_stCurrentPortName);
				tmp.Format("\n Start-Stream  : %d \n", 1 + c);

				Sleep(QUSPIN_CMD_TIME_MAX); //waiting for setup
				tmp += pCom2quspin->readWaitAll2StrA(QUSPIN_CMD_TIME_MIN, QUSPIN_CMD_TIME_MAX);

				buff += tmp;
				addInfoStatus(CString(tmp));
				//TRACE(tmp); too big to trace// _T("%s-> \n %s \n"), pCom2quspin->m_stCurrentPortName, tmp);
			}
		}
	} else {
		CMegSerialPortxj*  pCom2quspin = getCom4Sns(nChnl);
		if (!pCom2quspin) return buff;
		pCom2quspin->clearBuf();

		if (0 == pCom2quspin->writeCmdUc1('7', QUSPIN_CMD_TIME_MAX)) {//q = 113  -> master
			TRACE(_T("SendStart-Stream failed:%d %s \n"), nChnl, pCom2quspin->m_stCurrentPortName);
		}

		if (bReadMsg) {
			addInfoStatus(pCom2quspin->m_stCurrentPortName);
			buff.Format("\n Start-Stream : %d \n", 1 + m_nCom2SnsCrnt);

			Sleep(QUSPIN_CMD_TIME_MAX);//waiting for message from the command;
			buff += pCom2quspin->readWaitAll2StrA(QUSPIN_CMD_TIME_MIN, QUSPIN_CMD_TIME_MAX);

			addInfoStatus(CString(buff));
		}
	}
	return buff;
}


CStringA CQuSpinDriver03Setup::streamStop(int nChnl, int bAll, int bReadMsg)
{
 
	CStringA buff;// ("No QuSpin!");
	if (bAll) {
		CStringA tmp;
		int nTc = m_aCom2sns.Size();
		for (int c = 0; c < nTc; c++) {
			CMegSerialPortxj*  pCom2quspin = getCom4Sns(c);
			if (!pCom2quspin) continue;
			pCom2quspin->clearBuf();

			if (0 == pCom2quspin->writeCmdUc1('8', QUSPIN_CMD_TIME_MAX)) {//q = 113  -> master
				TRACE(_T("Send Start-Stream failed:%d %s \n"), c, pCom2quspin->m_stCurrentPortName);
			}

			if (bReadMsg) {
				addInfoStatus(pCom2quspin->m_stCurrentPortName);
				tmp.Format("\n Start-Stream  : %d \n", 1 + c);

				Sleep(QUSPIN_CMD_TIME_MAX); //waiting for setup
				tmp += pCom2quspin->readWaitAll2StrA(QUSPIN_CMD_TIME_MIN, QUSPIN_CMD_TIME_MAX);

				buff += tmp;
				addInfoStatus(CString(tmp));
				//TRACE(tmp); too big to trace// _T("%s-> \n %s \n"), pCom2quspin->m_stCurrentPortName, tmp);
			}
		}
	} else {
		CMegSerialPortxj*  pCom2quspin = getCom4Sns(nChnl);
		if (!pCom2quspin) return buff;
		pCom2quspin->clearBuf();

		if (0 == pCom2quspin->writeCmdUc1('8', QUSPIN_CMD_TIME_MAX)) {//q = 113  -> master
			TRACE(_T("SendStart-Stream failed:%d %s \n"), nChnl, pCom2quspin->m_stCurrentPortName);
		}

		if (bReadMsg) {
			addInfoStatus(pCom2quspin->m_stCurrentPortName);
			buff.Format("\n Start-Stream : %d \n", 1 + m_nCom2SnsCrnt);

			Sleep(QUSPIN_CMD_TIME_MAX);//waiting for message from the command;
			buff += pCom2quspin->readWaitAll2StrA(QUSPIN_CMD_TIME_MIN, QUSPIN_CMD_TIME_MAX);

			addInfoStatus(CString(buff));
		}
	}
	return buff;
}


CStringA CQuSpinDriver03Setup::getFirwareVersion(int nChnl, int bAll, int bReadMsg)
{
 	CStringA buff;// ("No QuSpin!");
	if (bAll) {
		CStringA tmp;
		int nTc = m_aCom2sns.Size();
		for (int c = 0; c < nTc; c++) {
			CMegSerialPortxj*  pCom2quspin = getCom4Sns(c);
			if (!pCom2quspin) continue;
			pCom2quspin->clearBuf();

			if (0 == pCom2quspin->writeCmdUc1('#', QUSPIN_CMD_TIME_MAX)) {//q = 113  -> master
				TRACE(_T("Send query Firmware info failed:%d %s \n"), c, pCom2quspin->m_stCurrentPortName);
			}

			if (bReadMsg) {
				addInfoStatus(pCom2quspin->m_stCurrentPortName);
				tmp.Format("\n query Firmware info: %d \n", 1 + c);

				Sleep(QUSPIN_CMD_TIME_MAX); //waiting for setup
				tmp += pCom2quspin->readWaitAll2StrA(QUSPIN_CMD_TIME_MIN, QUSPIN_CMD_TIME_MAX);

				buff += tmp;
				addInfoStatus(CString(tmp));
				//TRACE(tmp); too big to trace// _T("%s-> \n %s \n"), pCom2quspin->m_stCurrentPortName, tmp);
			}
		}
	} else {
		CMegSerialPortxj*  pCom2quspin = getCom4Sns(nChnl);
		if (!pCom2quspin) return buff;
		pCom2quspin->clearBuf();

		if (0 == pCom2quspin->writeCmdUc1('#', QUSPIN_CMD_TIME_MAX)) {//q = 113  -> master
			TRACE(_T("Send query Firmware info failed:%d %s \n"), nChnl, pCom2quspin->m_stCurrentPortName);
		}

		if (bReadMsg) {
			addInfoStatus(pCom2quspin->m_stCurrentPortName);
			buff.Format("\n query Firmware info: %d \n", 1 + m_nCom2SnsCrnt);

			Sleep(QUSPIN_CMD_TIME_MAX);//waiting for message from the command;
			buff += pCom2quspin->readWaitAll2StrA(QUSPIN_CMD_TIME_MIN, QUSPIN_CMD_TIME_MAX);

			addInfoStatus(CString(buff));
		}
	}

	return buff;
	/*
	 	char cFv = 35;
	TRACE("get firmware version:%c \n", cFv);

	*/
}


CStringA CQuSpinDriver03Setup::querySerialNumber(BOOL bAll, BOOL bReadRspns)
{
	CStringA buff;// ("No QuSpin!");
	if (bAll) {
		CStringA tmp;
		int nTc = m_aCom2sns.Size();
		for (int c = 0; c < nTc; c++) {
			CMegSerialPortxj*  pCom2quspin = getCom4Sns(c);
			if (!pCom2quspin) continue;
			pCom2quspin->clearBuf();
			//if (0 == pCom2quspin->writeCmdUc1('q', QUSPIN_CMD_TIME_MAX)) {//q = 113  -> master
			//	TRACE(_T("Send querySerialNumber failed:%d %s \n"), c, pCom2quspin->m_stCurrentPortName);
			//}
			if (0 == pCom2quspin->writeCmdUc1('r', QUSPIN_CMD_TIME_MAX)) {//r = 114 	 = slave
				TRACE(_T("Send querySerialNumber failed:%d %s \n"), c, pCom2quspin->m_stCurrentPortName);
			}
			if (bReadRspns) {
				addInfoStatus(pCom2quspin->m_stCurrentPortName);
				tmp.Format("\n %d \n", 1 + c);

				Sleep(QUSPIN_DATA_TIME_MAX);//pCom2quspin->wait4WriteSyn(50);pCom2quspin->wait4ReadSyn(50);
				tmp += pCom2quspin->readWaitAll2StrA(QUSPIN_DATA_TIME, QUSPIN_DATA_TIME_MAX);

				buff += tmp;
				addInfoStatus(CString(tmp));
				//TRACE(tmp); too big to trace// _T("%s-> \n %s \n"), pCom2quspin->m_stCurrentPortName, tmp);
			}
		}
	} else {
		CMegSerialPortxj*  pCom2quspin = getCom4Sns(m_nCom2SnsCrnt);
		if (!pCom2quspin) return buff;

		if (0 == pCom2quspin->writeCmdUc1('>', QUSPIN_CMD_TIME_MAX)) {//> 62 	Initiate the automated sensor startup routines;
			return buff;
		}

		if (bReadRspns) {
			addInfoStatus(pCom2quspin->m_stCurrentPortName);
			buff.Format("\n %d \n", 1 + m_nCom2SnsCrnt);

			buff += pCom2quspin->readWaitAll2StrA(QUSPIN_DATA_TIME, QUSPIN_DATA_TIME_MAX);

			addInfoStatus(CString(buff));
		}
	}
	return buff;
}


CStringA CQuSpinDriver03Setup::configMasterSlave(int bMaster, int nChnl, int bAll, int bReadMsg)
{
	CStringA buff;// ("No QuSpin!");
	if (bAll) {
		CStringA tmp;
		int nTc = m_aCom2sns.Size();
		for (int c = 0; c < nTc; c++) {
			CMegSerialPortxj*  pCom2quspin = getCom4Sns(c);
			if (!pCom2quspin) continue;
			pCom2quspin->clearBuf();

			if (!bMaster) {
				if (0 == pCom2quspin->writeCmdUc1('r', QUSPIN_CMD_TIME_MAX)) {//r = 114 	 = slave
					TRACE(_T("Send querySerialNumber failed:%d %s \n"), c, pCom2quspin->m_stCurrentPortName);
				}
			} else {
				if (0 == pCom2quspin->writeCmdUc1('q', QUSPIN_CMD_TIME_MAX)) {//q = 113  -> master
					TRACE(_T("Send querySerialNumber failed:%d %s \n"), c, pCom2quspin->m_stCurrentPortName);
				}
			}

			if (bReadMsg) {
				addInfoStatus(pCom2quspin->m_stCurrentPortName);
				if (bMaster) {
					tmp.Format("\n Configure Master: %d \n", 1 + c);
				} else {
					tmp.Format("\n Configure Slave: %d \n", 1 + c);
				}

				Sleep(QUSPIN_DATA_TIME_MAX);//pCom2quspin->wait4WriteSyn(50);pCom2quspin->wait4ReadSyn(50);
 				tmp += pCom2quspin->readWaitAll2StrA(QUSPIN_DATA_TIME, QUSPIN_DATA_TIME_MAX);
 
				buff += tmp;
				addInfoStatus(CString(tmp));
 				//TRACE(tmp); too big to trace// _T("%s-> \n %s \n"), pCom2quspin->m_stCurrentPortName, tmp);
			}
		}
	} else {
		CMegSerialPortxj*  pCom2quspin = getCom4Sns(nChnl);
		if (!pCom2quspin) return buff;
		pCom2quspin->clearBuf();
 
		if (!bMaster) {
			if (0 == pCom2quspin->writeCmdUc1('r', QUSPIN_CMD_TIME_MAX)) {//r = 114 	 = slave
				TRACE(_T("Send querySerialNumber failed:%d %s \n"), 1 + m_nCom2SnsCrnt, pCom2quspin->m_stCurrentPortName);
			}
		} else {
			if (0 == pCom2quspin->writeCmdUc1('q', QUSPIN_CMD_TIME_MAX)) {//q = 113  -> master
				TRACE(_T("Send querySerialNumber failed:%d %s \n"), 1 + m_nCom2SnsCrnt, pCom2quspin->m_stCurrentPortName);
			}
		}

		if (bReadMsg) {
			addInfoStatus(pCom2quspin->m_stCurrentPortName);
			if (bMaster) {
				buff.Format("\n Configure Master: %d \n", 1 + m_nCom2SnsCrnt);
			} else {
				buff.Format("\n Configure Slave: %d \n", 1 + m_nCom2SnsCrnt);
			}

			Sleep(QUSPIN_DATA_TIME_MAX);//pCom2quspin->wait4WriteSyn(50);pCom2quspin->wait4ReadSyn(50);
 			buff += pCom2quspin->readWaitAll2StrA(QUSPIN_DATA_TIME, QUSPIN_DATA_TIME_MAX);
 
			addInfoStatus(CString(buff));
 		}
	}
	return buff;
}
