#include "stdafx.h"
#include "ExgDriverBciOpen07Impedance.h"


CExgDriverBciOpen07Impedance::CExgDriverBciOpen07Impedance()
{
}


CExgDriverBciOpen07Impedance::~CExgDriverBciOpen07Impedance()
{
}


CStringA CExgDriverBciOpen07Impedance::impedanceMeasureStart(int nChnl, int nImpdnChnlType, BOOL bReadRspns)
{
	// map channel index to ascii char
	char channel;
	if (nChnl < 8) { // 0-7 -> '1'-'8', for single board channel select
		//channel = char('1' + index);
		switch (nChnl) {
			case 0:  channel = '1'; break;
			case 1:  channel = '2'; break;
			case 2: channel = '3'; break;
			case 3: channel = '4'; break;
			case 4: channel = '5'; break;
			case 5: channel = '6'; break;
			case 6: channel = '7'; break;
			case 7: channel = '8'; break;
			default: ASSERT(false);
		}

	} else { // 8-15 -> Q/W/E/R/T/Y/U/I     for selecting channels on the Daisy Module

		switch (nChnl) {
			case 8:  channel = 'Q'; break;
			case 9:  channel = 'W'; break;
			case 10: channel = 'E'; break;
			case 11: channel = 'R'; break;
			case 12: channel = 'T'; break;
			case 13: channel = 'Y'; break;
			case 14: channel = 'U'; break;
			case 15: channel = 'I'; break;
			default: ASSERT(false);
		}
	}
	CStringA  command;
	
	//channel type
	switch (nImpdnChnlType) {
		case  ME_OBI_PCHNL:
			command.Format("z%c%c%cZ", channel, '1', '0'); //P == '1' (get signals)
			break;
		case  ME_OBI_NCHNL:
 			command.Format("z%c%c%cZ", channel, '0', '0'); //P == '1' (get signals)
			break;
		case  ME_OBI_BOTHPN:
  			command.Format("z%c%c%cZ", channel, '1', '1'); //P == '1' (get signals)
			break;
		default:
			ASSERT(false);
	}

	const uint32 numBytes = command.GetLength();
	const char* data = command.GetBuffer();

	m_pCom2openBci->clearBuf();// Clear();
	if (0 == m_pCom2openBci->writeCmdC(data, numBytes, OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
 		return "Send channel command failed \n"; // abort, write failed
	}

	CStringA buff;
	if ((bReadRspns) && (OPENBCI_DRVWORK_READ2STREAMDATA != m_nWorkMode)) {
 		addInfoStatus(m_pCom2openBci->m_stCurrentPortName);
		buff.Format("\n send command:%s ->chnl:%d\n", command, nChnl);

		Sleep(OPENBCI_DATA_TIMEMAX); //waiting for setup
		buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);

		addInfoStatus(CString(buff));
	}

	return buff;

	//for (uint32 i = 0; i < numBytes; ++i) {
	//	if (0 == m_pCom2openBci->writeCmdC(data + i, 1, OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
	//		return false; // abort, write failed
	//	}


	//	//LogDebug("OpenBCI: answered with '%s'", buff.AsChar());
	//}
	//Sleep(100); //wait fro response;m_pCom2openBci->wait4WriteSyn(50);m_pCom2openBci->wait4ReadSyn(50);
 //
	//uint32 numTries = 0;
	//const uint32 maxNumTries = 10; // 10*5 ms = 50 ms max time for response
	//buff = m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);
	//while ( m_pCom2openBci->getNumBytes4read() > 0 ||
	//	   numTries < maxNumTries) {//m_pCom2openBci->wait4ReadSyn(5) ||

	//	// unless we call bytesAvailable() on the serial port, readAll doesn't reply with the current data (sometimes old data, but most of the times no data at all)
	//	//ASSERT(m_pCom2openBci->GetNumBytesAvailable() != -1);
	//	buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);
	//	numTries++;
	//}
	//m_pCom2openBci->clearBuf();// Clear();
	//TRACE(buff + "\n");

	//return true;

	/*
	LeadOff Impedance Commands

	z (CHANNEL, PCHAN, NCHAN) Z
	This works similar to the Channel Settings commands. For firmware v0 and v1 care must be taken to delay between sending characters, as of v2.0.0, you may send as fast as possible in a byte stream. Impedance settings have two parameters for each ADS channel. Impedance is measurable by applying a small 31.5Hz AC signal to the given channel.

	0 = Test Signal Not Applied (default)
	1 = Test Signal Applied

	EXAMPLE

	User sends z 4 1 0 Z

	'z' enters Impedance Settings mode. Channel 4 is set up to measure impedance on the P input. The final 'Z' latches the settings to the ADS registers.

	returns

	On success:

	If streaming, no confirmation of success. Note: WiFi Shields will always get a response, even if streaming.
	If not streaming, returns Success: Lead off set for 4$$$, where 4 is the channel that was requested to be set.

	On failure:

	If not streaming, NOTE: WiFi shield always sends the following responses without $$$
	Not enough characters received, Failure: too few chars$$$ (example user sends x102000X)
	5th character is not the upper case 'X', Failure: 5th char not Z$$$ (example user sends x1020000V)
	Too many characters or some other issue, Failure: Err: too many chars$$$
	If not all commands are not received within 1 second, Timeout processing multi byte message - please send all commands at once as of v2$$$


	By connecting 3 electrodes together: channel, reference, and ground (Bias), you should see close to zero microvolts on that channel. As well as low impedance. This is a general check used with EEG for cable continuity.

	*/
}

CStringA CExgDriverBciOpen07Impedance::impedanceMeasureStop(int nChnl, BOOL bReadRspns)
{
	// map channel index to ascii char
	char channel='0';
	if (nChnl < 8) { // 0-7 -> '1'-'8', for single board channel select
		//channel = char('1' + index);
		switch (nChnl) {
			case 0:  channel = '1'; break;
			case 1:  channel = '2'; break;
			case 2: channel = '3'; break;
			case 3: channel = '4'; break;
			case 4: channel = '5'; break;
			case 5: channel = '6'; break;
			case 6: channel = '7'; break;
			case 7: channel = '8'; break;
			default: ASSERT(false);
		}

	} else { // 8-15 -> Q/W/E/R/T/Y/U/I     for selecting channels on the Daisy Module

		switch (nChnl) {
			case 8:  channel = 'Q'; break;
			case 9:  channel = 'W'; break;
			case 10: channel = 'E'; break;
			case 11: channel = 'R'; break;
			case 12: channel = 'T'; break;
			case 13: channel = 'Y'; break;
			case 14: channel = 'U'; break;
			case 15: channel = 'I'; break;
			default: ASSERT(false);
		}
	}
	CStringA  command;
	command.Format("z%c%c%cZ", channel, '0', '0'); //both P == '0' N == '0'
	const uint32 numBytes = command.GetLength();
	const char* data = command.GetBuffer();

	m_pCom2openBci->clearBuf();// Clear();
	if (0 == m_pCom2openBci->writeCmdC(data, numBytes, OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
 		return "Send channel command failed \n"; // abort, write failed
	}

	CStringA buff;
	if ((bReadRspns) && (OPENBCI_DRVWORK_READ2STREAMDATA != m_nWorkMode)) {

		addInfoStatus(m_pCom2openBci->m_stCurrentPortName);
		buff.Format("\n send command:%s ->chnl:%d\n", command, nChnl);

		Sleep(OPENBCI_DATA_TIMEMAX); //waiting for setup
		buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);

		addInfoStatus(CString(buff));
	}

	return buff;

	//CStringA  command;
	//command.Format("z%d%c%cZ", nChnl, '0', '0'); //P == '0' -> normal signals?

	//const uint32 numBytes = command.GetLength();
	//const char* data = command.GetBuffer();
	//CStringA buff;

	//for (uint32 i = 0; i < numBytes; ++i) {
	//	if (0 == m_pCom2openBci->writeCmdC(data + i, 1, OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
	//		return false; // abort, write failed
	//	}


	//	//LogDebug("OpenBCI: answered with '%s'", buff.AsChar());
	//}

	////wait for response;
	//Sleep(100);//m_pCom2openBci->wait4WriteSyn(50);m_pCom2openBci->wait4ReadSyn(50);
	//
	//

	//uint32 numTries = 0;
	//const uint32 maxNumTries = 10; // 10*5 ms = 50 ms max time for response
	//buff = m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);
	//while ( m_pCom2openBci->getNumBytes4read() > 0 ||
	//	   numTries < maxNumTries) {//m_pCom2openBci->wait4ReadSyn(5) ||

	//	// unless we call bytesAvailable() on the serial port, readAll doesn't reply with the current data (sometimes old data, but most of the times no data at all)
	//	//ASSERT(m_pCom2openBci->GetNumBytesAvailable() != -1);
	//	buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);
	//	numTries++;
	//}
	//m_pCom2openBci->clearBuf();// Clear();

	//TRACE(buff + "\n");

	//return true;

	/*
	LeadOff Impedance Commands

	z (CHANNEL, PCHAN, NCHAN) Z
	This works similar to the Channel Settings commands. For firmware v0 and v1 care must be taken to delay between sending characters, as of v2.0.0, you may send as fast as possible in a byte stream. Impedance settings have two parameters for each ADS channel. Impedance is measurable by applying a small 31.5Hz AC signal to the given channel.

	0 = Test Signal Not Applied (default)
	1 = Test Signal Applied

	EXAMPLE

	User sends z 4 1 0 Z

	'z' enters Impedance Settings mode. Channel 4 is set up to measure impedance on the P input. The final 'Z' latches the settings to the ADS registers.

	returns

	On success:

	If streaming, no confirmation of success. Note: WiFi Shields will always get a response, even if streaming.
	If not streaming, returns Success: Lead off set for 4$$$, where 4 is the channel that was requested to be set.

	On failure:

	If not streaming, NOTE: WiFi shield always sends the following responses without $$$
	Not enough characters received, Failure: too few chars$$$ (example user sends x102000X)
	5th character is not the upper case 'X', Failure: 5th char not Z$$$ (example user sends x1020000V)
	Too many characters or some other issue, Failure: Err: too many chars$$$
	If not all commands are not received within 1 second, Timeout processing multi byte message - please send all commands at once as of v2$$$


	By connecting 3 electrodes together: channel, reference, and ground (Bias), you should see close to zero microvolts on that channel. As well as low impedance. This is a general check used with EEG for cable continuity.

	*/
}

CStringA CExgDriverBciOpen07Impedance::impedanceMeasureAllChnl(int nTc, int nIntvl, int nImpdnChnlType, BOOL bReadRspns)
{
	//check 
	CStringA buff;
	if (nTc < 0) return buff;
	if (nTc > 16) return buff; //maximum for Cyton + Daisy = 16;

	if (nIntvl < IMPEDANCE_MEASURE_DURATION_MIN) nIntvl = IMPEDANCE_MEASURE_DURATION_MIN;

	CStringA  command;

	for (int c = 0; c < nTc; c++) {
		impedanceMeasureStart(c, nImpdnChnlType, bReadRspns);
		amPostMessage(WMU_IMPEDANCE_MEA_START, c,0);

		Sleep(nIntvl);

		impedanceMeasureStop(c, bReadRspns);
		amPostMessage(WMU_IMPEDANCE_MEA_STOP, c,0);
	}

	return buff;

	/*
	LeadOff Impedance Commands

	z (CHANNEL, PCHAN, NCHAN) Z
	This works similar to the Channel Settings commands. 
	For firmware v0 and v1 care must be taken to delay between sending characters, 
	as of v2.0.0, you may send as fast as possible in a byte stream. 
	Impedance settings have two parameters for each ADS channel. 
	Impedance is measurable by applying a small 31.5Hz AC signal to the given channel.

	0 = Test Signal Not Applied (default)
	1 = Test Signal Applied

	EXAMPLE

	User sends z 4 1 0 Z

	'z' enters Impedance Settings mode. Channel 4 is set up to measure impedance on the P input. 
	The final 'Z' latches the settings to the ADS registers.

	returns

	On success:

	If streaming, no confirmation of success. Note: WiFi Shields will always get a response, even if streaming.
	If not streaming, returns Success: Lead off set for 4$$$, where 4 is the channel that was requested to be set.

	On failure:

	If not streaming, NOTE: WiFi shield always sends the following responses without $$$
	Not enough characters received, Failure: too few chars$$$ (example user sends x102000X)
	5th character is not the upper case 'X', Failure: 5th char not Z$$$ (example user sends x1020000V)
	Too many characters or some other issue, Failure: Err: too many chars$$$
	If not all commands are not received within 1 second, Timeout processing multi byte message - 
	please send all commands at once as of v2$$$


	By connecting 3 electrodes together: channel, reference, and ground (Bias), 
	you should see close to zero microvolts on that channel. 
	As well as low impedance. This is a general check used with EEG for cable continuity.

	*/
}

int CExgDriverBciOpen07Impedance::impedanceCheckToggle(int nTc)
{
	OPENBCIPARAMV1* pParam = getChnlParam(nTc);
	if (!pParam) return false;
	if (pParam->bWithinBias) {	//is N pin being used...	
  		if (!pParam->bImpdnChking) {  //if not checking/drawing impedance
			pParam->nImpChnl = ME_OBI_NCHNL;// initImpWrite(nTc, 'n', '1');  // turn on the impedance check for the desired channel
			pParam->nImpdnSignalOn = true;
			TRACE("Imp[%d] is on. \n", nTc);
		} else {
			pParam->nImpChnl = ME_OBI_NCHNL;//initImpWrite(nTc, 'n', '0'); //turn off impedance check for desired channel
			pParam->nImpdnSignalOn = false;
			TRACE("Imp[%d] is off. \n", nTc);
		}
	}

	if (!pParam->bWithinBias) {     //is P pin being used
		if (!pParam->bImpdnChking) {    //is channel on
			pParam->nImpChnl = ME_OBI_PCHNL;//initImpWrite(nTc, 'p', '1');
			pParam->nImpdnSignalOn = true;
		} else {
			pParam->nImpChnl = ME_OBI_PCHNL;//initImpWrite(nTc, 'p', '0');
			pParam->nImpdnSignalOn = false;
		}
	}

 	return true;


	//if (m_ucChnlSetVs[nTc - 1][4] == '1') {     //is N pin being used...
	//	if (m_ucImpdnCkVs[nTc - 1][1] < '1') { //if not checking/drawing impedance
	//		initImpWrite(nTc, 'n', '1');  // turn on the impedance check for the desired channel
	//		TRACE("Imp[%d] is on. \n", nTc);
	//	} else {
	//		initImpWrite(nTc, 'n', '0'); //turn off impedance check for desired channel
	//		TRACE("Imp[%d] is off. \n", nTc);
	//	}
	//}

	//if (m_ucChnlSetVs[nTc - 1][4] == '0') {     //is P pin being used
	//	if (m_ucImpdnCkVs[nTc - 1][0] < '1') {    //is channel on
	//		initImpWrite(nTc, 'p', '1');
	//	} else {
	//		initImpWrite(nTc, 'p', '0');
	//	}
	//}


}
