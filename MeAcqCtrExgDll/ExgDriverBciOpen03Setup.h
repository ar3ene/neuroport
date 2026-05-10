#pragma once
#include "ExgDriverBciOpen02FindHdwr.h"
class   AFX_EXT_CLASS CExgDriverBciOpen03Setup : public CExgDriverBciOpen02FindHdwr {
public:
	CExgDriverBciOpen03Setup();
	~CExgDriverBciOpen03Setup();
protected:

public:
	// serial commands
	CStringA resetBoard(BOOL bReadRspns);
	CStringA startStream(BOOL bReadRspns);
	CStringA stopStream(BOOL bReadRspns);

	CStringA queryDeviceSettings(BOOL bReadRspns);

	CStringA configureChannels(CNeuromoreArray<CAcqChnlGeomxj*>	&pConfigChnl, BOOL bReadRspns);//CHdwrConfigxj* pHwConfig
	CStringA sendChannelCommands(uint32 index, BOOL bPowerDown, uint32 gain, uint32 inputType, bool bias, bool srb2, bool srb1, BOOL bReadRspns);
	
	CStringA  turnOnOffChnl(uint32 index, BOOL bTurnOn, BOOL bReadRspns);
	CStringA getAllChnlSetReport(BOOL bReadRspns);

	CStringA testSignalCtrlCmd(int nIndex, BOOL bReadRspns);
	CStringA resetAllChnl2default(BOOL bReadRspns);
	CStringA getDefault4AllChnl(BOOL bReadRspns);

	CStringA startSDcardRecord(unsigned char ucCmd, BOOL bReadRspns);
	CStringA stopSDcardRecord(BOOL bReadRspns);

	CStringA  daisyModuleRemove(BOOL bReadRspns);
	CStringA daisyModuleAttach(BOOL bReadRspns);

	CStringA getRFDuinoDevice2Dongle(BOOL bReadRspns);
	CStringA turnTimeStamp(int bOn, BOOL bReadRspns);

	CStringA getRadioChnnelNumber(BOOL bReadRspns);
	CStringA setRadioSystemChnlNumber(unsigned char nChnl, BOOL bReadRspns);
	CStringA setHostRadioChnlOverride(unsigned char nChnl, BOOL bReadRspns);
	CStringA getRadioPulltime(BOOL bReadRspns);
	CStringA setRadioPulltime(unsigned char nRadioPollTime, BOOL bReadRspns);
	CStringA setRadioHost2DriverBaudRateDefault(BOOL bReadRspns);
	CStringA setRadioHost2DriverBaudRateHighSpeed(BOOL bReadRspns);
	CStringA setRadioHost2DriverBaudRateHyperSpeed(BOOL bReadRspns);

	CStringA setSampleRate(unsigned char nSr, BOOL bReadRspns);
	CStringA getSampleRate(BOOL bReadRspns);
	CStringA setBoardMode4AuxByte(unsigned char nMode, BOOL bReadRspns);
	CStringA getBoardMode4AuxByte(BOOL bReadRspns);
	CStringA wifiShieldAttach(BOOL bReadRspns);
	CStringA wifiShieldRemove(BOOL bReadRspns);
	CStringA getOpenBciFirmwareVersion(BOOL bReadRspns);
	int setBaudHigh();
	int setBaudDefault();
	int getSystemStatus();
	int autoconnect();
	int confirOpenBci();
	int confirmOpenBciDraw();
	int scanChannels();
};


//	CStringA acqReset(BOOL bReadRspns);

//CStringA CExgDriverBciOpen03Setup::acqReset(BOOL bReadRspns)
//{
//	CStringA buff;
//	if (!m_pCom2openBci) return buff;
//	if (!m_pCom2openBci->isOpen()) return buff;
//
//	// clear serial port buffers first
//	m_pCom2openBci->clearBuf();
//	if (0 == m_pCom2openBci->writeCmdUc1('v', OPENBCI_CMD_TIMEMAX)) {// if (1 != m_pCom2openBci->writeCmdC("b", 1)) //writeCmdC("b", 1);
//		TRACE(_T("Send Reset failed: %s \n"), m_pCom2openBci->m_stCurrentPortName);
//		return "Send Reset failed!"; // abort, write failed
//	}
//
//	if (bReadRspns) {
//		addInfoStatus(m_pCom2openBci->m_stCurrentPortName);
//		buff.Format("\n Reset \n");
//
//		Sleep(OPENBCI_DATA_TIMEMAX); //waiting for setup
//		buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);
//
//		addInfoStatus(CString(buff));
//	}
//
//
//	return buff;
//}
//


//	CStringA getDeviceSettings(BOOL bReadRspns);

//CStringA CExgDriverBciOpen03Setup::getDeviceSettings(BOOL bReadRspns)
//{
//	CStringA buff;
//
//	if (!m_pCom2openBci) return buff;
//	if (!m_pCom2openBci->isOpen()) return buff;
//
//	// clear serial port buffers first
//	m_pCom2openBci->clearBuf();
//
//	if (0 == m_pCom2openBci->writeCmdUc1('?', OPENBCI_CMD_TIMEMAX)) {
//		TRACE(_T("Send QueryDeviceSettings failed: %s \n"), m_pCom2openBci->m_stCurrentPortName);
//		return "Send query failed!"; // abort, write failed
//	}
//
//	if (bReadRspns) {
//		addInfoStatus(m_pCom2openBci->m_stCurrentPortName);
//		buff.Format("\n QueryDeviceSettings\n");
//
//		Sleep(OPENBCI_DATA_TIMEMAX); //waiting for setup
//		buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);
//
//		addInfoStatus(CString(buff));
//	}
//
//
//	return buff;
//	// send the read-config command and append the answer to the string
//
//	//// write the command
//	//if (!m_pCom2openBci->writeCmdC("?", 1, OPENBCI_CMD_TIME)) {//writeCmdC("?", 1) != 1)
//	//	return false;
//	//}
//
//	//Sleep(200);
//
//	//CStringA sR = m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMAX, OPENBCI_DATA_TIMEMAX * 2);
//	//if (!sR.IsEmpty()) {
//	//	outConfig += CString(sR);
//	//	return true;
//	//} else {
//	//	return false;
//	//}
//
//	//// read very slowly...
//	//char buff[1];
//	//DWORD read = 0;
//	//int readTime = 0;
//	//do{
//	//	memset(buff, 0, 1);
//	//	//const uint32 numBytes = m_pCom2openBci->GetNumBytesAvailable();
//	//	//buff.Resize(numBytes);
//	//	if (FALSE == m_pCom2openBci->readSynChar(buff, 1, read, true))
//	//		continue; // ??
//	//	if (read >= 1) {
//	//		outConfig += CString(buff);
//	//	}
//
//	//	Sleep(50);
//	//	readTime++;
//	//} while (readTime < m_nDetectDeviceRepeat);// m_pCom2openBci->wait4Read(200) == true);
//
//	//return true;
//
//}
//
//
//
//bool Connect();
//
//bool CExgDriverBciOpen03Setup::Connect()
//{
//	//assuming it is 
//	assert(m_pCom2openBci); //must have been setup!
//
//
//	// initialize qt serial component
//	m_pCom2openBci->openRW(m_pCom2openBci->m_stCurrentPortName, m_pCom2openBci->m_bOpenSyn, false);
//
//	//LogDetailedInfo("OpenBCI: configuring serial port");
//	//
//	// 1) try to configure and open the port
//	BOOL bR = m_pCom2openBci->configure(115200, PARITY_NONE, 8, 1);
//	// configure/open failed
//	if (bR == false) {
//		//LogError("OpenBCI: failed opening serial port");
//		m_pCom2openBci->traceComErr();
//		Disconnect();
//		return false;
//	}
//	//
//	//	// wait a little before sending the first command
//	Sleep(5000);
//	//
//	//	// clear buffers before sending / receiving the very first command
//	m_pCom2openBci->clearBufRead();// clear();
//	m_pCom2openBci->clearBufWrite();// clear();	//
//
//	//	// configure channels
//	if (m_pDeviceBci->IsConfigured() == true) {
//		; //LogDetailedInfo("OpenBCI: configuring channels");
//	}
//
//	if (ConfigureChannels() == false) {
//		//LogError("OpenBCI: channels not configured correctly");m_pDeviceBci->GetConfig()
//
//	}
//	//
//	//	// clear buffers (device answers channel config commands)
//	if (m_pCom2openBci->purgeAll() == false) {
//		;//LogWarning("OpenBCI: serialport clear() failed");
//	}
//	//
//	//	//LogDetailedInfo("OpenBCI: starting raw stream");
//	//
//	//	// send the start-raw-stream command
//	if (0 == m_pCom2openBci->writeCmdUc1('b', OPENBCI_CMD_TIME)) {// if (1 != m_pCom2openBci->writeCmdC("b", 1)) //writeCmdC("b", 1);
//		m_pCom2openBci->traceComErr();
//		return false;
//	}
//	//	m_pCom2openBci->traceComErr();// PrintError();
//	//	//LogError("OpenBCI:Error sending start command");
//	//	Disconnect();
//	//	return false;
//	//}
//
//
//	// start data receive thread
//	if (!m_tAcqTime) {
//		m_tAcqTime = new CNeuromoreTimerx();
//		if (!m_tDetectTime) return true;
//	}
//	m_tAcqTime->start();
//
//	return true;
//}
