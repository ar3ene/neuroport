#pragma once
#include "ExgDriverBciOpen06Record.h"
class   AFX_EXT_CLASS  CExgDriverBciOpen07Impedance : public CExgDriverBciOpen06Record {
public:
	CExgDriverBciOpen07Impedance();
	~CExgDriverBciOpen07Impedance();
public:

	CStringA impedanceMeasureStart(int nChnl, int nImpdnChnlType, BOOL bReadRspns);
	CStringA impedanceMeasureAllChnl(int nTc, int nIntvl, int nImpdnChnlType, BOOL bReadRspns);
	CStringA impedanceMeasureStop(int nChnl, BOOL bReadRspns);
	int impedanceCheckToggle(int nTc);

};
//
//	int initImpWrite(int nTc, char pORn, char onORoff);
//int CExgDriverBciOpen07Impedance::initImpWrite(int nTc, char pORn, char onORoff)
//{
//	//TRACE("Writing impedance check settings (" + pORn + "," + onORoff + ") for channel " + str(_numChannel) + " to OpenBCI!");
//	if (pORn == 'p') {
//		m_ucImpdnCkVs[nTc - 1][0] = onORoff;
//	}
//	if (pORn == 'n') {
//		m_ucImpdnCkVs[nTc - 1][1] = onORoff;
//	}
//	//write channel settings;
//
//	return true;
//
//}
//
	//int changeImpedanceState(int nChnl, int activate, int nCodeP_N_Both);

//int CExgDriverBciOpen07Impedance::changeImpedanceState(int nChnl, int activate, int nCodeP_N_Both)
//{
//	if (!m_pCom2openBci) return false;
//
//	//println("OpenBCI_ADS1299: changeImpedanceState: Ichan " + Ichan + ", activate " + activate + ", code_P_N_Both " + code_P_N_Both);
//
//	//if ((Ichan >= 0) && (Ichan < command_activate_leadoffP_channel.length)) {
//	//	if (activate) {
//	//		if ((code_P_N_Both == 0) || (code_P_N_Both == 2)) {
//	//			//activate the P channel
//	//			serial_openBCI.write(command_activate_leadoffP_channel[Ichan] + "\n");
//	//		} else if ((code_P_N_Both == 1) || (code_P_N_Both == 2)) {
//	//			//activate the N channel
//	//			serial_openBCI.write(command_activate_leadoffN_channel[Ichan] + "\n");
//	//		}
//	//	} else {
//	//		if ((code_P_N_Both == 0) || (code_P_N_Both == 2)) {
//	//			//deactivate the P channel
//	//			serial_openBCI.write(command_deactivate_leadoffP_channel[Ichan] + "\n");
//	//		} else if ((code_P_N_Both == 1) || (code_P_N_Both == 2)) {
//	//			//deactivate the N channel
//	//			serial_openBCI.write(command_deactivate_leadoffN_channel[Ichan] + "\n");
//	//		}
//	//	}
//	//}
//
//
//	return true;
//
//}


//
//	int impedanceMeasure(int nChnl, int nImpedanceP, BOOL bSignalApply);

//int CExgDriverBciOpen07Impedance::impedanceMeasure(int nChnl, int nImpedanceP, BOOL bSignalApply)
//{
//	CStringA  command;
//	command.Format("z%d%c%cZ", nChnl, nImpedanceP, (bSignalApply ? '1' : '0'));
//
//	const uint32 numBytes = command.GetLength();
//	const char* data = command.GetBuffer();
//	CStringA buff;
//
//	for (uint32 i = 0; i < numBytes; ++i) {
//		if (0 == m_pCom2openBci->writeCmdC(data + i, 1, OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
//			return false; // abort, write failed
//		}
//
//		Sleep(50);// 10*5 ms = 50 ms max time for response
//		//m_pCom2openBci->wait4WriteSyn(50);
//		//m_pCom2openBci->wait4ReadSyn(50);
//
//		uint32 numTries = 0;
//		const uint32 maxNumTries = 10;
//		buff = m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);
//		while ((m_pCom2openBci->getNumBytes4read() > 0) ||
//			   (numTries < maxNumTries)) {//m_pCom2openBci->wait4ReadSyn(5) ||
//
//			// unless we call bytesAvailable() on the serial port, readAll doesn't reply with the current data (sometimes old data, but most of the times no data at all)
//			//ASSERT(m_pCom2openBci->GetNumBytesAvailable() != -1);
//			buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);
//			numTries++;
//		}
//
//		//LogDebug("OpenBCI: answered with '%s'", buff.AsChar());
//	}
//
//	m_pCom2openBci->clearBuf();// Clear();
//
//	return true;
//
//	/*
//	LeadOff Impedance Commands
//
//	z (CHANNEL, PCHAN, NCHAN) Z
//	This works similar to the Channel Settings commands. For firmware v0 and v1 care must be taken to delay between sending characters, as of v2.0.0, you may send as fast as possible in a byte stream. Impedance settings have two parameters for each ADS channel. Impedance is measurable by applying a small 31.5Hz AC signal to the given channel.
//
//	0 = Test Signal Not Applied (default)
//	1 = Test Signal Applied
//
//	EXAMPLE
//
//	User sends z 4 1 0 Z
//
//	'z' enters Impedance Settings mode. Channel 4 is set up to measure impedance on the P input. The final 'Z' latches the settings to the ADS registers.
//
//	returns
//
//	On success:
//
//	If streaming, no confirmation of success. Note: WiFi Shields will always get a response, even if streaming.
//	If not streaming, returns Success: Lead off set for 4$$$, where 4 is the channel that was requested to be set.
//
//	On failure:
//
//	If not streaming, NOTE: WiFi shield always sends the following responses without $$$
//	Not enough characters received, Failure: too few chars$$$ (example user sends x102000X)
//	5th character is not the upper case 'X', Failure: 5th char not Z$$$ (example user sends x1020000V)
//	Too many characters or some other issue, Failure: Err: too many chars$$$
//	If not all commands are not received within 1 second, Timeout processing multi byte message - please send all commands at once as of v2$$$
//
//
//	By connecting 3 electrodes together: channel, reference, and ground (Bias), you should see close to zero microvolts on that channel. As well as low impedance. This is a general check used with EEG for cable continuity.
//
//	*/
//}
