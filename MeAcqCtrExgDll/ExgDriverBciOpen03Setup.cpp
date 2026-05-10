#include "stdafx.h"
#include "ExgDriverBciOpen03Setup.h"
/**** Helper function to read from the serial easily ****/
void print_bytes()
{
	//byte input = byte(board.read());
	//StringBuilder sb = new StringBuilder();

	//while (input != -1) {
	//	print(char(input));
	//	if (char(input) != '$') sb.append(char(input));
	//	input = byte(board.read());
	//}
	//print_onscreen(sb.toString());

	//print("\n");
}
/**** Helper function to throw away all bytes coming in from board ****/
void trash_bytes()
{
	//byte input = byte(board.read());

	//while (input != -1) {
	//	input = byte(board.read());
	//}
}
CExgDriverBciOpen03Setup::CExgDriverBciOpen03Setup()
{
}


CExgDriverBciOpen03Setup::~CExgDriverBciOpen03Setup()
{
}

CStringA CExgDriverBciOpen03Setup::resetBoard(BOOL bReadRspns)
{
	CStringA buff;

	if (!m_pCom2openBci) return buff;
	if (!m_pCom2openBci->isOpen()) return buff;

	// clear serial port buffers first
	m_pCom2openBci->clearBuf();

	if (0 == m_pCom2openBci->writeCmdUc1(OPENBCI_RESET_BOARD, OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
		return "Reset OpenBci board failed!"; // abort, write failed
	}

	if (bReadRspns) {
		addInfoStatus(m_pCom2openBci->m_stCurrentPortName);
		buff.Format("\n Reset OpenBci board message\n");

		Sleep(BOOT_TIME_OPENBCI);//waiting for boot up
		buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);

		addInfoStatus(CString(buff));
	}


	return buff;


	/*
	v

	Soft reset for the Board peripherals
	The 8bit board gets a reset signal from the Dongle any time an application opens the serial port, just like a arduino. The Cyton board doesn't have this feature. So, if you want to soft-reset the Cyton board (v1 or v2.0.0), send it a v.

	returns OpenBCI V3 8-16 channel ADS1299 Device ID: 0x3E LIS3DH Device ID: 0x33 Firmware: v3.1.1 $$$
	*/
}


CStringA CExgDriverBciOpen03Setup::startStream(BOOL bReadRspns)
{
	CStringA buff;
	if (!m_pCom2openBci) return buff;
	if (!m_pCom2openBci->isOpen()) return buff;

	// clear serial port buffers first
	m_pCom2openBci->clearBuf();
	if (0 == m_pCom2openBci->writeCmdUc1('b', OPENBCI_CMD_TIMEMAX)) {// if (1 != m_pCom2openBci->writeCmdC("b", 1)) //writeCmdC("b", 1);
		TRACE(_T("Send StartStream failed: %s \n"), m_pCom2openBci->m_stCurrentPortName);
		return "Send StartStream failed!"; // abort, write failed
	}

	if (bReadRspns) {
		addInfoStatus(m_pCom2openBci->m_stCurrentPortName);
		buff.Format("\n StartStream \n");

		Sleep(OPENBCI_DATA_TIMEMAX); //waiting for setup
		buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);

		addInfoStatus(CString(buff));
	}


	return buff;
}

CStringA CExgDriverBciOpen03Setup::stopStream(BOOL bReadRspns)
{
	CStringA buff;
	if (!m_pCom2openBci) return buff;
	if (!m_pCom2openBci->isOpen()) return buff;

	// clear serial port buffers first
	m_pCom2openBci->clearBuf();
	if (0 == m_pCom2openBci->writeCmdUc1('s', OPENBCI_CMD_TIMEMAX)) {// if (1 != m_pCom2openBci->writeCmdC("b", 1)) //writeCmdC("b", 1);
		TRACE(_T("Send StopStream failed: %s \n"), m_pCom2openBci->m_stCurrentPortName);
		return "Send StopStream failed!"; // abort, write failed
	}

	if (bReadRspns) {
		addInfoStatus(m_pCom2openBci->m_stCurrentPortName);
		buff.Format("\n StopStream\n");

		Sleep(OPENBCI_DATA_TIMEMAX); //waiting for setup
		buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);

		addInfoStatus(CString(buff));
	}


	return buff;
}



// configure channels: send channel commands to openbci and set gain values of device
CStringA CExgDriverBciOpen03Setup::configureChannels(CNeuromoreArray<CAcqChnlGeomxj*>	&pConfigChnl, BOOL bReadRspns)  
{
	CStringA buffAll;
	bool hasError = false;

	//CNeuromoreArray<CAcqChnlGeomxj*>	pConfigChnl = m_pDeviceBci->m_chnlGeomAry;
	const uint32 numElectrodes = pConfigChnl.Size();// m_pDeviceBci->GetNumNeuroSensors();

	for (uint32 i = 0; i<numElectrodes; ++i) {
		if (NULL == pConfigChnl[i]) continue;
		OPENBCIPARAMV1* pParam = (OPENBCIPARAMV1*)pConfigChnl[i]->pExData; ASSERT(pParam);
		if (!pParam) continue;

		// search for electrode parameters
		int hasConfig = 0;

		// 1) POWER_DOWN
		pParam->bPowerDown; // default = true;	 bool enable = !

		// 2) GAIN_SET
		uint32 gainIndex = 6; // default = 24x
		if (pParam->nGain) {//gainItem.IsNumber() == true) {
			hasConfig++;
			uint32 gain = pParam->nGain;// gainItem.GetInt();

			// remember gain for raw value scaling
			//m_uaElectrodeGain[i];

			// convert to index used by openbci command
			switch (gain) {
				case 1:  gainIndex = 0; break;
				case 2:  gainIndex = 1; break;
				case 4:  gainIndex = 2; break;
				case 6:  gainIndex = 3; break;
				case 8:  gainIndex = 4; break;
				case 12: gainIndex = 5; break;
				default:
					//LogError("OpenBCI: tried to set unknown gain value \'%i\', defaulting to \'24\'", gain); // no break, fall through
					hasError = true;
				case 24: gainIndex = 6; break;
			}
		}

		// 3) INPUT_TYPE_SET
		uint32 typeIndex = 0; // default
		if (!pParam->sInputType.IsEmpty()) {//typeItem.IsString() == true) {
			hasConfig++;
			CStringA type = pParam->sInputType;// typeItem.GetString();
			if (type.CompareNoCase(CytonAdsInputTypex[ADSINPUT_NORMAL]) ==0) // _T("normal")) == 0)
				typeIndex = 0;
			else if (type.CompareNoCase(CytonAdsInputTypex[ADSINPUT_SHORTED]) == 0)
				typeIndex = 1;
			else if (type.CompareNoCase(CytonAdsInputTypex[ADSINPUT_BIAS_MEAS]) == 0)
				typeIndex = 2;
			else if (type.CompareNoCase(CytonAdsInputTypex[ADSINPUT_MVDD]) == 0)
				typeIndex = 3;
			else if (type.CompareNoCase(CytonAdsInputTypex[ADSINPUT_TEMP]) == 0)
				typeIndex = 4;
			else if (type.CompareNoCase(CytonAdsInputTypex[ADSINPUT_TESTSIG]) == 0)
				typeIndex = 5;
			else if (type.CompareNoCase(CytonAdsInputTypex[ADSINPUT_BIAS_DRP]) == 0)
				typeIndex = 6;
			else if (type.CompareNoCase(CytonAdsInputTypex[ADSINPUT_BIAS_DRN]) == 0)
				typeIndex = 7;
			else {
				//LogError("OpenBCI: config contains unknown channel mode '%s' for channel %i, defaulting to 'normal'", type.AsChar(), i + 1);
				hasError = true;
			}
		}

		// 4) BIAS_SET
		bool bias = pParam->bWithinBias; // default = true;

		// 5) SRB2_SET
		bool srb2 = pParam->bInput2Srb2; // default = true;


		// 6) SRB1_SET
		bool srb1 = pParam->bAllNs2Srb1; // default = false;

		// power-off also requires discocnect from bias and SRB2 (taken from openbci code)
		if (pParam->bPowerDown){// == false) {
			bias = false;
			srb2 = false;
		}

		// skip command if no value is set (use openbci default)
		if (hasConfig == true) {
			// also send power-off command, too
			if (!pParam->bPowerDown){//enable == false) {
				CStringA s = turnOnOffChnl(i, true, bReadRspns);// == false) {
					//LogError("OpenBCI: Error sending channel power-off command for channel %i", i + 1);
				if (s.IsEmpty()) {
					hasError = true;
 				}
				//}
			}

			CStringA buff = sendChannelCommands(i, pParam->bPowerDown, gainIndex, typeIndex, bias, srb2, srb1, bReadRspns);
			if (buff.IsEmpty()) {
				//LogError("OpenBCI: Error sending channel config command for channel %i", i + 1);
				hasError = true;
			} else {
				buffAll += buff;
			}
		}
	}


	// flush read buffer
	m_pCom2openBci->clearBufRead();// Clear();

	return buffAll;// !hasError;
}

CStringA CExgDriverBciOpen03Setup::sendChannelCommands(uint32 index, BOOL bPowerDown, uint32 gainIndex, uint32 inputType, bool bias, bool srb2, bool srb1, BOOL bReadRspns)
{
	CStringA buff;
	assert(index <= 16);
	//check;
	if (index > 8) {
		if (m_pDeviceBci) {
			if (HDWR_COM_OPENBCI_DAISY != m_pDeviceBci->m_uDeviceType) {
				AfxMessageBox(_T("Only Cyton-Daisy device has more than 8 channels!?"));
			}
		}
	}

	// map channel index to ascii char
	char channel;
	if (index < 8) { // 0-7 -> '1'-'8', for single board channel select
		//channel = char('1' + index);
		switch (index) {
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

		switch (index) {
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
	//command.Format(_T("x%c%c%i%i%c%c%cX"), channel, (power ? '0' : '1'), gainIndex, inputType, (bias ? '1' : '0'), (srb2 ? '1' : '0'), (srb1 ? '1' : '0'));
	command.Format("x%c%c%i%i%c%c%cX", channel, (bPowerDown ? '1' : '0'), gainIndex, inputType, (bias ? '1' : '0'), (srb2 ? '1' : '0'), (srb1 ? '1' : '0'));
	const uint32 numBytes = command.GetLength();
	ASSERT(numBytes == 2 + 7);
	//LogDebug("OpenBCI: Sending Command '%s'", command.AsChar());


	//// send bytes separately and wait for a line of text as reply. This is faster than waiting for a safe amount of time each char (which adds up..)
	const char* data = command.GetBuffer();
 
	m_pCom2openBci->clearBuf();// Clear();
	if (0 == m_pCom2openBci->writeCmdC(data, numBytes, OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
		//LogDebug("!!!!! write failed");
		return buff = "Send channel command failed \n"; // abort, write failed
	}


	if ((bReadRspns) && (OPENBCI_DRVWORK_READ2STREAMDATA != m_nWorkMode)) {

		addInfoStatus(m_pCom2openBci->m_stCurrentPortName);
		buff.Format("\n send command:%s ->chnl:%d\n", command, index);

		Sleep(OPENBCI_DATA_TIMEMAX); //waiting for setup
		buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);

		addInfoStatus(CString(buff));
	}

	return buff;


	/*
	for (uint32 i = 0; i < numBytes; ++i) {
		//LogDebug("OpenBCI: writing \'%c\'", *(data + i));
		if (0 == m_pCom2openBci->writeCmdC(data + i, 1, OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
			//LogDebug("!!!!! write failed");
			return buff = "Send channel command failed \n"; // abort, write failed
		}
		
		Sleep(100);//m_pCom2openBci->wait4WriteSyn(50);m_pCom2openBci->wait4ReadSyn(50);

		// QT BUG QT BUG QT BUG
		// HACKHACKHACK
		if ((bReadRspns) && (OPENBCI_DRVWORK_READ2STREAMDATA != m_nWorkMode)){
		
			addInfoStatus(m_pCom2openBci->m_stCurrentPortName);
			buff.Format("\n send command:%d %x ->chnl:%d\n", i, data + i, index);

			Sleep(OPENBCI_DATA_TIMEMAX); //waiting for setup
			buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);

			addInfoStatus(CString(buff));
		}
	}	
	*/


	//m_pCom2openBci->clearBuf();// Clear();

	/*
	// configure the amplifier channels
	// board channel gain = 0-6 (=1/2/4/6/8/12/24)
	// inputType = 0-7
	// construct command (see https://github.com/OpenBCI/Docs/blob/master/software/01-OpenBCI_SDK.md)


	Channel Setting Commands

	** x (CHANNEL, POWER_DOWN, GAIN_SET, INPUT_TYPE_SET, BIAS_SET, SRB2_SET, SRB1_SET) X **
	Channel Settings commands have six parameters for each ADS channel. To access Channel Settings, first send x. The OpenBCI board will then expect the next 7 bytes to be channel settings specific commands. The first byte is the channel number. (If you have the Daisy Module, you can select up to 16 channels to set). The following six ASCII characters are accepted as parameters to set. Lastly, sending X will latch the settings to the ADS channel.

	CHANNEL

	1 2 3 4 5 6 7 8 for single board channel select
	Q W E R T Y U I for selecting channels on the Daisy Module

	POWER_DOWN

	0 = ON (default)
	1 = OFF

	GAIN_SET

	0 = Gain 1
	1 = Gain 2
	2 = Gain 4
	3 = Gain 6
	4 = Gain 8
	5 = Gain 12
	6 = Gain 24 (default)

	INPUT_TYPE_SET
	Select the ADC channel input source

	0 ADSINPUT_NORMAL (default)
	1 ADSINPUT_SHORTED
	2 ADSINPUT_BIAS_MEAS
	3 ADSINPUT_MVDD
	4 ADSINPUT_TEMP
	5 ADSINPUT_TESTSIG
	6 ADSINPUT_BIAS_DRP
	7 ADSINPUT_BIAS_DRN

	BIAS_SET
	Select to include the channel input in BIAS generation.

	0 = Remove form BIAS
	1 = Include in BIAS (default)

	SRB2_SET
	Select to connect this channel's P input to the SRB2 pin. This closes a switch 
	between P input and SRB2 for the given channel,
	and allows the P input also remain connected to the ADC.

	0 = Disconnect this input from SRB2
	1 = Connect this input to SRB2 (default)

	SRB1_SET
	Select to connect all channels' N inputs to SRB1. This effects all pins, and disconnects all N inputs from the ADC.

	0 = Disconnect all N inputs from SRB1 (default)
	1 = Connect all N inputs to SRB1

	EXAMPLE

	User sends x 3 0 2 0 0 0 0 X

	'x' enters Channel Settings mode. 
	Channel 3 is set up to be powered up, 
	with gain of 2, 
	normal input, 
	removed from BIAS generation, 
	removed from SRB2, 
	removed from SRB1. 
	The final 'X' latches the settings to the ADS1299 channel settings register.

	For firmware v0 and v1 it is required that you allow a time delay (>10mS) 
	when setting the channel and parameters. 
	As of v2.0.0, you may stack multiple channel settings together such as:

	EXAMPLE

	User sends x1020000Xx2020000Xx3020000X

	This will set the first three channels.

	returns

	On success:

	If streaming, no confirmation of success. Note: WiFi Shields will always get a response, even if streaming.
	If not streaming, returns Success: Channel set for 3$$$, where 3 is the channel that was requested to be set.

	On failure:

	If not streaming, NOTE: WiFi shield always sends the following responses without $$$
	Not enough characters received, Failure: too few chars$$$ (example user sends x102000X)
	9th character is not the upper case 'X', Failure: 9th char not X$$$ (example user sends x1020000V)
	Too many characters or some other issue, Failure: Err: too many chars$$$
	If not all commands are not received within 1 second, Timeout processing multi byte message - please send all commands at once as of v2$$$

	
	*/
}


CStringA  CExgDriverBciOpen03Setup::turnOnOffChnl(uint32 index, BOOL bTurnOn, BOOL bReadRspns)
{
	CStringA buff;

	assert(index <= 16);
	//check;
	if (index > 8) {
		if (m_pDeviceBci) {
			if (HDWR_COM_OPENBCI_DAISY != m_pDeviceBci->m_uDeviceType) {
				AfxMessageBox(_T("Only Cyton-Daisy device has more than 8 channels!?"));
			}
		}
	}
	if (!m_pCom2openBci) {
		AfxMessageBox(_T("Find or select port-device first!"));
		return buff;
	}
// turn channels on or off
	// get command char using two 16-level switch condition
	char c = 0;

	// turn on channel
	BOOL success = true;
	if (bTurnOn == true) {
		switch (index) {
			case 0: c = '!'; break;
			case 1: c = '@'; break;
			case 2: c = '#'; break;
			case 3: c = '$'; break;
			case 4: c = '%'; break;
			case 5: c = '^'; break;
			case 6: c = '&'; break;
			case 7: c = '*'; break;//_______________
			case  8: c = 'Q'; break;
			case  9: c = 'W'; break;
			case 10: c = 'E'; break;
			case 11: c = 'R'; break;
			case 12: c = 'T'; break;
			case 13: c = 'Y'; break;
			case 14: c = 'U'; break;
			case 15: c = 'I'; break;
			default: return buff;
		}

		unsigned char header[] = "**";
		m_pCom2openBci->writeCmdUca(header, 2, OPENBCI_CMD_TIMEMAX);
 
		success = (1 == m_pCom2openBci->writeCmdC(&c, 1, OPENBCI_CMD_TIMEMAX));

		m_pCom2openBci->writeCmdUca(header, 2, OPENBCI_CMD_TIMEMAX);



		//return   buff;

	} else {// power off channels

		switch (index) {
			case 0: c = '1'; break;
			case 1: c = '2'; break;
			case 2: c = '3'; break;
			case 3: c = '4'; break;
			case 4: c = '5'; break;
			case 5: c = '6'; break;
			case 6: c = '7'; break;
			case 7: c = '8'; break;//_______________
			case  8: c = 'q'; break;
			case  9: c = 'w'; break;
			case 10: c = 'e'; break;
			case 11: c = 'r'; break;
			case 12: c = 't'; break;
			case 13: c = 'y'; break;
			case 14: c = 'u'; break;
			case 15: c = 'i'; break;
			default: return buff;
		}
		
		// send command
		success = (1 == m_pCom2openBci->writeCmdC(&c, 1, OPENBCI_CMD_TIMEMAX));
		//return   success;
	}

	if (bReadRspns) { //this command return none, has no confirmation
		//addInfoStatus(m_pCom2openBci->m_stCurrentPortName);
		//buff.Format("\n QueryDeviceSettings\n");

		//Sleep(OPENBCI_DATA_TIMEMAX); //waiting for setup
		//buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);

		//addInfoStatus(CString(buff));
		if (success) buff = "OK";
		else buff = "Er";
	}


	return buff;
/*
Turn Channels OFF

1 2 3 4 5 6 7 8
These ASCII characters turn the respective channels [1-8] off.
The channel will read 0.00 when off during streamData mode.
These commands work in and out of streamData mode.

returns none, there is no confirmation.

Turn Channels ON

**! @ # $ % ^ & * **
These ASCII characters turn the respective channels [1-8] on. 
The channel will read ADC output values during streamData mode.
These commands work in and out of streamData mode.

returns none, there is no confirmation.
	
*/
}


CStringA CExgDriverBciOpen03Setup::getAllChnlSetReport(BOOL bReadRspns)
{
	CStringA buff;

	if (!m_pCom2openBci) return buff;
	if (!m_pCom2openBci->isOpen()) return buff;

	// clear serial port buffers first
	m_pCom2openBci->clearBuf();

	if (0 == m_pCom2openBci->writeCmdUc1(GET_ALLCHNL2DEFAULT_SETTING, OPENBCI_CMD_TIMEMAX)) {
		TRACE(_T("Send QueryChannelDefaultSettings failed: %s \n"), m_pCom2openBci->m_stCurrentPortName);
		return "Send query failed!"; // abort, write failed
	}

	if (bReadRspns) {
		addInfoStatus(_T("\n") + m_pCom2openBci->m_stCurrentPortName);
		buff.Format("\n QueryChannelDefaultSettings \n");

		Sleep(OPENBCI_CMD_TIMEWAIT); //waiting for setupOPENBCI_DATA_TIMEMAX
		buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);

		addInfoStatus(CString(buff));
	}


	return buff;

	/*
	m_pCom2openBci->writeCmdUc1(GET_ALLCHNL2DEFAULT_SETTING, OPENBCI_CMD_TIMEMAX);
	ZeroMemory(m_ucBuf, sizeof(m_ucBuf));
	CStringA sDvcMsg;
	DWORD dwRead = 0;
	int nRepeat = 0, nR = 0;
	do {
		nR = m_pCom2openBci->readEegWait(m_ucBuf, dwRead, READBUFSZ_OPENBCI, OPENBCI_CMD_TIME, OPENBCI_CMD_TIMEMAX);
		if (nR) {
			sDvcMsg.Format(("%s"), m_ucBuf);
			dwRead += nR;
		}

	//	Sleep(DETECT_TIME_OPENBCI);

		nRepeat++;
	} while ((!nR) && (nRepeat < m_nDetectDeviceRepeat));

	return  sDvcMsg;	
	
	*/

}


CStringA CExgDriverBciOpen03Setup::testSignalCtrlCmd(int nIndex, BOOL bReadRspns)
{
	CStringA buff;

	if (!m_pCom2openBci) return buff;
	if (!m_pCom2openBci->isOpen()) return buff;

	// clear serial port buffers first
	m_pCom2openBci->clearBuf();

	if (nIndex < ALLCHNL_CONNECT2INTGND) return buff;
	if (nIndex > ALLCHNL_2XAMP_FAST_PULSE) return buff;
	

	// send command
	if (0 == m_pCom2openBci->writeCmdUc1(cTestSignalType[nIndex], OPENBCI_CMD_TIMEMAX)) {
		TRACE(_T("Send QueryDeviceSettings failed: %s \n"), m_pCom2openBci->m_stCurrentPortName);
		return "Send query failed!"; // abort, write failed
	}
 
	// If not streaming, returns Success: Configured internal test signal.$$$, 
	//if streaming, there is no confirmation.
	if ((bReadRspns) && (OPENBCI_DRVWORK_READSNSSTAT != m_nWorkMode)){
		addInfoStatus(m_pCom2openBci->m_stCurrentPortName);
		buff.Format("\n QueryDeviceSettings\n");

		Sleep(OPENBCI_DATA_TIMEMAX); //waiting for setup
		buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);

		addInfoStatus(CString(buff));
	}


	return buff;
	/*
	Test Signal Control Commands

0 - = p [ ]
Turn all available channels on, and connect them to internal test signal. These are useful for self test and calibration. For example, you can measure the internal noise by sending 0 which connects all inputs to an internal GND. If streaming, the stream will be stopped, the proper registers set on the ADS1299, and the stream will be resumed.

    0 Connect to internal GND (VDD - VSS)

    - Connect to test signal 1xAmplitude, slow pulse

    = Connect to test signal 1xAmplitude, fast pulse

    p Connect to DC signal

    [ Connect to test signal 2xAmplitude, slow pulse

    ] Connect to test signal 2xAmplitude, fast pulse

    **Note: Not all possible internal test connections are implemented here **

returns If not streaming, returns Success: Configured internal test signal.$$$, if streaming, there is no confirmation.
	
	//unsigned char c = 0;

	//switch (cTest) {
	//	case cTestSignalType[ALLCHNL_CONNECT2INTGND]: c = cTest; break;
	//	case ALLCHNL_1XAMP_SLOW_PULSE: c = ALLCHNL_1XAMP_SLOW_PULSE; break;
	//	case ALLCHNL_1XAMP_FAST_PULSE: c = ALLCHNL_1XAMP_FAST_PULSE; break;
	//	case ALLCHNL_CONNECT2DC_SIGNAL: c = ALLCHNL_CONNECT2DC_SIGNAL; break;
	//	case ALLCHNL_2XAMP_SLOW_PULSE: c = ALLCHNL_2XAMP_SLOW_PULSE; break;
	//	case ALLCHNL_2XAMP_FAST_PULSE: c = ALLCHNL_2XAMP_FAST_PULSE; break;
	//		default: return false;
	//}
		const bool success = (1 == m_pCom2openBci->writeCmdUc1(cTest, OPENBCI_CMD_TIMEMAX));
		BOOL bFind = false;
		for (int i = 0; i < TOTAL_TEST_SIGNAL_TYPE; i++) {
		if (cTest == cTestSignalType[i]) {
		bFind = true;
		break;
		}
		}
		if (!bFind) return buff;
	*/
 }


CStringA CExgDriverBciOpen03Setup::resetAllChnl2default(BOOL bReadRspns)
{
	CStringA buff;

	if (!m_pCom2openBci) return buff;
	if (!m_pCom2openBci->isOpen()) return buff;

	// clear serial port buffers first
	m_pCom2openBci->clearBuf();

	if (0 == m_pCom2openBci->writeCmdUc1(SET_ALLCHNL2DEFAULT_SETTING, OPENBCI_CMD_TIMEMAX)) {
		TRACE(_T("Send QueryDeviceSettings failed: %s \n"), m_pCom2openBci->m_stCurrentPortName);
		return "Send query failed!"; // abort, write failed
	}

	if (bReadRspns) {
		addInfoStatus(m_pCom2openBci->m_stCurrentPortName);
		buff.Format("\n QueryDeviceSettings\n");

		Sleep(OPENBCI_DATA_TIMEMAX); //waiting for setup
		buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);

		addInfoStatus(CString(buff));
	}


	return buff;

	/*
	Default Channel Settings

d To set all channels to default

returns if not streaming, updating channel settings to default$$$

D To get a report of the default settings send.

returns When you query the default settings, expect to get 6 ASCII characters followed by $$$

Note: Users can change the default channel settings in the initialization function inside the OpenBCI library. Requires re-programming the board
	
	*/

	//// send command
	//bool set = (1 == m_pCom2openBci->writeCmdUc1(SET_ALLCHNL2DEFAULT_SETTING, OPENBCI_CMD_TIMEMAX));
	// 
	////Sleep(DETECT_TIME_OPENBCI);

	// bool get = (1 == m_pCom2openBci->writeCmdUc1(GET_ALLCHNL2DEFAULT_SETTING, OPENBCI_CMD_TIMEMAX));

	//return (set + get);

}

CStringA CExgDriverBciOpen03Setup::getDefault4AllChnl(BOOL bReadRspns)
{
	CStringA buff;

	if (!m_pCom2openBci) return buff;
	if (!m_pCom2openBci->isOpen()) return buff;

	// clear serial port buffers first
	m_pCom2openBci->clearBuf();

	if (0 == m_pCom2openBci->writeCmdUc1(GET_ALLCHNL2DEFAULT_SETTING, OPENBCI_CMD_TIMEMAX)) {
		TRACE(_T("Send GetDefaultSettings for all channels failed: %s \n"), m_pCom2openBci->m_stCurrentPortName);
		return "Send query failed!"; // abort, write failed
	}

	if (bReadRspns) {
		addInfoStatus(m_pCom2openBci->m_stCurrentPortName);
		buff.Format("\n GetDefaultSettings for all channels\n");

		Sleep(OPENBCI_DATA_TIMEMAX); //waiting for setup
		buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);

		addInfoStatus(CString(buff));
	}


	return buff;

	/*
	Default Channel Settings

d To set all channels to default

returns if not streaming, updating channel settings to default$$$

D To get a report of the default settings send.

returns When you query the default settings, expect to get 6 ASCII characters followed by $$$

Note: Users can change the default channel settings in the initialization function inside the OpenBCI library. Requires re-programming the board
	
	*/

	//// send command
	//bool set = (1 == m_pCom2openBci->writeCmdUc1(SET_ALLCHNL2DEFAULT_SETTING, OPENBCI_CMD_TIMEMAX));
	// 
	////Sleep(DETECT_TIME_OPENBCI);

	// bool get = (1 == m_pCom2openBci->writeCmdUc1(GET_ALLCHNL2DEFAULT_SETTING, OPENBCI_CMD_TIMEMAX));

	//return (set + get);

}

CStringA CExgDriverBciOpen03Setup::startSDcardRecord(unsigned char ucCmd, BOOL bReadRspns)
{
	CStringA buff;

	if (!m_pCom2openBci) return buff;
	if (!m_pCom2openBci->isOpen()) return buff;

	// clear serial port buffers first
	m_pCom2openBci->clearBuf();

	if (0 == m_pCom2openBci->writeCmdUc1(ucCmd, OPENBCI_CMD_TIMEMAX)) {
		TRACE(_T("Send GetDefaultSettings for all channels failed: %s \n"), m_pCom2openBci->m_stCurrentPortName);
		return "Send query failed!"; // abort, write failed
	}

	if (bReadRspns) {
		addInfoStatus(m_pCom2openBci->m_stCurrentPortName);
		buff.Format("\n GetDefaultSettings for all channels\n");

		Sleep(OPENBCI_DATA_TIMEMAX); //waiting for setup
		buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);

		addInfoStatus(CString(buff));
	}


	return buff;

	/*
	SD card Commands

A S F G H J K L
Send to initiate SD card data logging for specified time

    A = 5MIN
    S = 15MIN
    F = 30MIN
    G = 1HR
    H = 2HR
    J = 4HR
    K = 12HR
    L = 24HR
    a = about 14 seconds for testing

j
Stop logging data and close SD file
	
	*/
}


CStringA CExgDriverBciOpen03Setup::stopSDcardRecord(BOOL bReadRspns)
{
	CStringA buff;

	if (!m_pCom2openBci) return buff;
	if (!m_pCom2openBci->isOpen()) return buff;

	// clear serial port buffers first
	m_pCom2openBci->clearBuf();

	if (0 == m_pCom2openBci->writeCmdUc1(SD_CARD_LOGTIME_STOP, OPENBCI_CMD_TIMEMAX)) {
		TRACE(_T("Send GetDefaultSettings for all channels failed: %s \n"), m_pCom2openBci->m_stCurrentPortName);
		return "Send query failed!"; // abort, write failed
	}

	if (bReadRspns) {
		addInfoStatus(m_pCom2openBci->m_stCurrentPortName);
		buff.Format("\n GetDefaultSettings for all channels\n");

		Sleep(OPENBCI_DATA_TIMEMAX); //waiting for setup
		buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);

		addInfoStatus(CString(buff));
	}


	return buff;
}


CStringA CExgDriverBciOpen03Setup::queryDeviceSettings(BOOL bReadRspns)
{
	CStringA buff;

	if (!m_pCom2openBci) return buff;
	if (!m_pCom2openBci->isOpen()) return buff;

	// clear serial port buffers first
	m_pCom2openBci->clearBuf();

	if (0 == m_pCom2openBci->writeCmdUc1(OPENBCI_QUERY_REGISTER_SETTING, OPENBCI_CMD_TIMEMAX)) {
		TRACE(_T("Send QueryDeviceRegisterSettings failed: %s \n"),  m_pCom2openBci->m_stCurrentPortName);
		return "Send query failed!"; // abort, write failed
	}

	if (bReadRspns) {
		addInfoStatus(m_pCom2openBci->m_stCurrentPortName);
		buff.Format("\n QueryDeviceRegisterSettings \n");

		Sleep(OPENBCI_DATA_TIMEMAX); //waiting for setup
		buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);

		addInfoStatus(CString(buff));
	}


	return buff;

	/*
	?
Query register settings

returns Read and report all register settings for the ADS1299 and the LIS3DH. 
Expect to get a verbose serial output from the OpenBCI Board, followed by $$$

Sleep(100);//m_pCom2openBci->wait4WriteSyn(50);m_pCom2openBci->wait4ReadSyn(50);

uint32 numTries = 0;
const uint32 maxNumTries = 10; // 10*5 ms = 50 ms max time for response
CStringA buff = m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);
while (m_pCom2openBci->getNumBytes4read() > 0 ||
numTries < maxNumTries) {//m_pCom2openBci->wait4ReadSyn(5) ||

buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);
numTries++;
}
	*/
}


CStringA CExgDriverBciOpen03Setup::daisyModuleRemove(BOOL bReadRspns)
{
	CStringA buff;

	if (!m_pCom2openBci) return buff;
	if (!m_pCom2openBci->isOpen()) return buff;

	// clear serial port buffers first
	m_pCom2openBci->clearBuf();

	if (0 == m_pCom2openBci->writeCmdUc1(DAISY_MODULE_REMOVE, OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
		return "Reset OpenBci board failed!"; // abort, write failed
	}

	if (bReadRspns) {
		addInfoStatus(m_pCom2openBci->m_stCurrentPortName);
		buff.Format("\n GetDefaultSettings for all channels\n");

		Sleep(OPENBCI_DATA_TIMEMAX); //waiting for setup
		buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);

		addInfoStatus(CString(buff));
	}


	return buff;
	/*
	c

Use 8 channels only. If the Daisy Module is attached, it will be unattached, and access to only channels 1-8 are available.

returns

    If daisy is not present, no confirmation is sent because the board is already in the 8 channel mode. NOTE: If command from WiFi Shield then No daisy to remove is returned.
    If a daisy is present, returns daisy removed$$$.

	
	*/
}


CStringA CExgDriverBciOpen03Setup::daisyModuleAttach(BOOL bReadRspns)
{

	CStringA buff;

	if (!m_pCom2openBci) return buff;
	if (!m_pCom2openBci->isOpen()) return buff;

	// clear serial port buffers first
	m_pCom2openBci->clearBuf();

	if (0 == m_pCom2openBci->writeCmdUc1(DAISY_MODULE_ATTACH, OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
		return "Reset OpenBci board failed!"; // abort, write failed
	}
	if (bReadRspns) {
		addInfoStatus(m_pCom2openBci->m_stCurrentPortName);
		buff.Format("\n GetDefaultSettings for all channels\n");

		Sleep(OPENBCI_DATA_TIMEMAX); //waiting for setup
		buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);

		addInfoStatus(CString(buff));
	}


	return buff;
	/*
	C Use 16 channels.

returns

    If daisy already attached, returns 16$$$.
    If the daisy is not currently attached and is not able to be attached, then no daisy to attach!8$$$ is returned.
    If the daisy is not currently attached and is able to be attached, then daisy attached16$$$ is returned.

Note: On reset, the OpenBCI Cyton board will 'sniff' for the Daisy Module, and if it is present, it will default to 16 channel capability.
	
	
	*/
}


CStringA CExgDriverBciOpen03Setup::getRFDuinoDevice2Dongle(BOOL bReadRspns)
{
	CStringA buff;

	if (!m_pCom2openBci) return buff;
	if (!m_pCom2openBci->isOpen()) return buff;

	// clear serial port buffers first
	m_pCom2openBci->clearBuf();

	if (0 == m_pCom2openBci->writeCmdUc1(OPENBCI_NEWV2_CMDKEY, OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
		return "Send new command failed!"; // abort, write failed
	}
	if (0 == m_pCom2openBci->writeCmdUc1(RFDUINO_DEVICE2DONGLE_STATUS, OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
		return "Check OpenBci board<->dongle2 failed!"; // abort, write failed
	}


	if (bReadRspns) {
		addInfoStatus(m_pCom2openBci->m_stCurrentPortName);
		buff.Format("\n GetDefaultSettings for all channels\n");

		Sleep(OPENBCI_DATA_TIMEMAX); //waiting for setup
		buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);

		addInfoStatus(CString(buff));
	}


	return buff;

	/*
Firmware v2.0.0 New Commands

Firmware v2.0.0 was the first overhaul from Push The World which stabilized the core code and 
added several key new features to improve the user experience.
As of firmware version v2.0.0, 
a set of commands has been implemented to change the radio system 
and improve over-the-air programming of the main Cyton board. 
In order to use the commands you must keep to the form of key-code-(payload) 
where key is0xF0, code is defined below and payload is optional and
dependent on the code. For example, to get system status send 0xF0 then send 0x07.

If the RFDuinos cannot speak to each other, you will see a Failure: Communications timeout - Device failed to poll host which means the Device RFDuino (on the Cyton) has stopped polling the Host RFDuino on the Dongle.
Radio System Status

0x07

Get a health status check of your RFDuino to RFDuino communications.

Returns success or failure. On failure it will send a "Failure: System is down$$$" message. On success, it will send a "Success: System is up$$$" message.

EXAMPLE User sends 0xF0 0x07 to get status


	*/
}


CStringA CExgDriverBciOpen03Setup::turnTimeStamp(int bOn, BOOL bReadRspns)
{
	CStringA buff;

	if (!m_pCom2openBci) return buff;
	if (!m_pCom2openBci->isOpen()) return buff;

	// clear serial port buffers first
	m_pCom2openBci->clearBuf();

	if (0 == m_pCom2openBci->writeCmdUc1(OPENBCI_NEWV2_CMDKEY, OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
		return "Send new command failed!"; // abort, write failed
	}
	if (bOn) {
		if (0 == m_pCom2openBci->writeCmdUc1('<', OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
			return "Turn-On time stamping failed!"; // abort, write failed
		}
	} else {
		if (0 == m_pCom2openBci->writeCmdUc1('>', OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
			return "Turn-Off time stampingfailed!"; // abort, write failed
		}
	}

	if (bReadRspns) {
		addInfoStatus(m_pCom2openBci->m_stCurrentPortName);
		buff.Format("\n GetDefaultSettings for all channels\n");

		Sleep(OPENBCI_DATA_TIMEMAX); //waiting for setup
		buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);

		addInfoStatus(CString(buff));
	}

	return buff;
	/*
	Time Stamping

<

Start time stamping and resynchronize command. When the Driver sends a <, the Host radio will respond with a ,. Since the Host cannot send packets to the Device ad hoc, it may be helpful to know when the Host was actually able to send the command. If the Board is not streaming, then expect a response of Time stamp ON$$$. If the board is streaming, then you will get a response in the data stream when the Driver receives a data packet with a different stop byte as described in the document titled OpenBCI Streaming Data Format.

returns if not streaming, Time stamp ON$$$, if streaming then no confirmation

>

Stops time stamping. If the Board is not streaming, then expect a response of Time stamp OFF$$$; however if the board is streaming, then you will get a response in a different stop byte as described in the document titled OpenBCI Streaming Data Format.

returns if not streaming, Time stamp OFF$$$, if streaming then no confirmation
	
	*/
}


CStringA CExgDriverBciOpen03Setup::getRadioChnnelNumber(BOOL bReadRspns)
{
	CStringA buff;

	if (!m_pCom2openBci) return buff;
	if (!m_pCom2openBci->isOpen()) return buff;

	// clear serial port buffers first
	m_pCom2openBci->clearBuf();

	if (0 == m_pCom2openBci->writeCmdUc1(OPENBCI_NEWV2_CMDKEY, OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
		return "Sending cmd to get Radio channel error";
	}
	Sleep(OPENBCI_CMD_TIMEMAX); //waiting for setupOPENBCI_DATA_TIMEMAX

	if (0 == m_pCom2openBci->writeCmdUc1(0x00, OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
		return "Writing cmd to get Radio channel error";
	}

	if (bReadRspns) {
		addInfoStatus(m_pCom2openBci->m_stCurrentPortName);
		buff.Format("\n GetRadioChannel \n");

		Sleep(100);// OPENBCI_CMD_TIMEWAIT); //waiting for setupOPENBCI_DATA_TIMEMAX
		buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);

		addInfoStatus(CString(buff));
	}

	return buff;

/*
	Get Radio Channel Number

0x00

Returns either success or failure. If you get a failure, it will give you the host channel number and a failure message. If success it gives you both host and device channel numbers and a success message. Channel numbers can only be 1-25. The byte before EOT ($$$) will contain the channel number value in HEX.

EXAMPLE User sends 0xF0 0x00 to get the system to channel number
	
	*/
}


CStringA CExgDriverBciOpen03Setup::setRadioSystemChnlNumber(unsigned char nChnl, BOOL bReadRspns)
{
	CStringA buff;

	if (!m_pCom2openBci) return buff;
	if (!m_pCom2openBci->isOpen()) return buff;

	// clear serial port buffers first
	m_pCom2openBci->clearBuf();

	//send commands
	if (0 == m_pCom2openBci->writeCmdUc1(OPENBCI_NEWV2_CMDKEY, OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
		return "Sending cmd to set Radio channel error";
	}

	if (0 == m_pCom2openBci->writeCmdUc1(0x01, OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
		return "Writing cmd to set Radio channel error";
	}
	assert((nChnl >= 1) && (nChnl <= 25));
	if (0 == m_pCom2openBci->writeCmdUc1(nChnl, OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
		return "Writing cmd to set Radio channel error";
	}


	if (bReadRspns) {
		addInfoStatus(m_pCom2openBci->m_stCurrentPortName);
		buff.Format("\n Set radio and board channels\n");

		Sleep(OPENBCI_CMD_SETUPTIME); //waiting for setup
		buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);

		addInfoStatus(CString(buff));
	}

	return buff;
	/*
	
	Set Radio System Channel Number

0x01

If your radio system is up and talking, i.e. You sent 0xF007 and got a Success response signifying the Device and Host are on the same channel number.

Returns either success or failure. On failure it will ask you to verify the channel number and print a failure message. On success, it gives you both host and device channel numbers and a success message. Channel numbers can only be 1-25. The byte before EOT ($$$) will contain the channel number value in HEX.

EXAMPLE User sends 0xF0 0x01 0x07 to set the system to channel 7
	
	*/
}


CStringA CExgDriverBciOpen03Setup::setHostRadioChnlOverride(unsigned char nChnl, BOOL bReadRspns)
{
	CStringA buff;

	if (!m_pCom2openBci) return buff;
	if (!m_pCom2openBci->isOpen()) return buff;

	// clear serial port buffers first
	m_pCom2openBci->clearBuf();

	if (0 == m_pCom2openBci->writeCmdUc1(OPENBCI_NEWV2_CMDKEY, OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
		return buff;
	}

	if (0 == m_pCom2openBci->writeCmdUc1(0x02, OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
		return buff;
	}

	assert((nChnl >= 1) && (nChnl <= 25));
	if (0 == m_pCom2openBci->writeCmdUc1(nChnl, OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
		return buff;
	}

	if (bReadRspns) {
		addInfoStatus(m_pCom2openBci->m_stCurrentPortName);
		buff.Format("\n GetDefaultSettings for all channels\n");

		Sleep(OPENBCI_DATA_TIMEMAX); //waiting for setup
		buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);

		addInfoStatus(CString(buff));
	}

	return buff;

	/*
	0x02

If your radio system is not up and talking, i.e. You sent 0xF007 and got a Failure response signifying the Device and Host are not on the same channel number OR your Cyton does not have power. If your Cyton is powered on you can cycle the Host through all possible 25 channels in an attempt to realign your Host and Device on the same radio channel.

Returns either success or failure. On failure it will ask you to verify the channel number and print a failure message. If success it sends "Host Override" followed by the channel number. Channel numbers can only be 1-25. The byte before EOT ($$$) will contain the channel number value in HEX.

EXAMPLE User sends 0xF0 0x02 0x01 force the only the Host to channel 1
	
	*/
}


CStringA CExgDriverBciOpen03Setup::getRadioPulltime(BOOL bReadRspns)
{
	CStringA buff;

	if (!m_pCom2openBci) return buff;
	if (!m_pCom2openBci->isOpen()) return buff;

	// clear serial port buffers first
	m_pCom2openBci->clearBuf();

	if (0 == m_pCom2openBci->writeCmdUc1(OPENBCI_NEWV2_CMDKEY, OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
		return "Sending command key error";
	}

	if (0 == m_pCom2openBci->writeCmdUc1(0x03, OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
		return "Sending command get poll time error";
	}

	if (bReadRspns) {
		addInfoStatus(m_pCom2openBci->m_stCurrentPortName);
		buff.Format("\n GetDefaultSettings for all channels\n");

		Sleep(OPENBCI_DATA_TIMEMAX); //waiting for setup
		buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);

		addInfoStatus(CString(buff));
	}

	return buff;

	/*
	Radio Set Poll Time

	0x04

	The poll time is a critical factor in over the air uploads. There is a direct correlation between poll time, CPU performance, and successful over the air uploads of the Pic32 software. If you are continuously getting failures, check out your poll time and increase if needed. If you have a good computer, you can try lowering the poll time to speed up your over the air uploads!

	Returns either success or failure. On failure it will send a "Communications Timeout" message. On success it sends success followed by the poll time in HEX. Values sent must be from 0-255 and must be sent in HEX. Defaults to 80ms.

	EXAMPLE User sends 0xF0 0x04 0x40 which sets the poll time to 64ms.
	void get_poll(){
      board.write(0xF0);
      board.write(0x03);
      delay(100);
      
      byte input = byte(board.read());
      boolean space_found = false;
      int hex_to_int = 0;
     
      StringBuilder sb = new StringBuilder();
      
      //special case for error messages
      if(char(input) == 'S'){
        while(input != -1){
          print(char(input));
          if(char(input) != '$' && !space_found) sb.append(char(input));
          else if(space_found && char(input) != '$')hex_to_int = Integer.parseInt(String.format("%02X",input),16);
          
          if(char(input) == ' ')space_found = true;
          
          input = byte(board.read());
        }
        
        sb.append(hex_to_int);
        print_onscreen(sb.toString());
        print(" " + hex_to_int + "\n");
      }
      else{
        while(input != -1){
            print(char(input));
            if(char(input) != '$') sb.append(char(input));            
            input = byte(board.read());
          }
          
          sb.append(hex_to_int);
          print_onscreen(sb.toString());
          print(" " + hex_to_int + "\n");
      }
}


	*/
}


CStringA CExgDriverBciOpen03Setup::setRadioPulltime(unsigned char nRadioPollTime, BOOL bReadRspns)
{

	CStringA buff;

	if (!m_pCom2openBci) return buff;
	if (!m_pCom2openBci->isOpen()) return buff;

	// clear serial port buffers first
	m_pCom2openBci->clearBuf();

	//change decimal to hexadecimal
	char hexadecimal[2];
	ZeroMemory(hexadecimal, sizeof(hexadecimal));

	long decimal = nRadioPollTime;
	long quotient = decimal;
	long  remainder = 0;

	int j = 0;
	while ((quotient != 0) && (j <= 2)) {
		remainder = quotient % 16;          //step 1
		if (remainder < 10)
			hexadecimal[j++] = 48 + remainder;   //step 2
		else
			hexadecimal[j++] = 55 + remainder;   //step 3
		quotient = quotient / 16;            //step 4
	}
	TRACE("Equivalent hexadecimal value of decimal number %ld:", decimal);

	//sending commands;
	if (0 == m_pCom2openBci->writeCmdUc1(OPENBCI_NEWV2_CMDKEY, OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
		return "Sending command key error";
	}

	if (0 == m_pCom2openBci->writeCmdUc1(0x04, OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
		return "Sending command set poll time error";
	}

	assert((nRadioPollTime >= 0) && (nRadioPollTime <= 255));
	if (0 == m_pCom2openBci->writeCmdC(hexadecimal, 2, OPENBCI_CMD_TIMEMAX))//  writeCmdUc1(nRadioPollTime))
	{//Write(data + i, 1) != 1) {
		return "seting radio poll time command error";
	}

	if (bReadRspns) {
		addInfoStatus(m_pCom2openBci->m_stCurrentPortName);
		buff.Format("\n GetDefaultSettings for all channels\n");

		Sleep(OPENBCI_DATA_TIMEMAX); //waiting for setup
		buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);

		addInfoStatus(CString(buff));
	}

	return buff;

/*
	Radio Set Poll Time

0x04

The poll time is a critical factor in over the air uploads. There is a direct correlation between poll time, CPU performance, and successful over the air uploads of the Pic32 software. If you are continuously getting failures, check out your poll time and increase if needed. If you have a good computer, you can try lowering the poll time to speed up your over the air uploads!

Returns either success or failure. On failure it will send a "Communications Timeout" message. On success it sends success followed by the poll time in HEX. Values sent must be from 0-255 and must be sent in HEX. Defaults to 80ms.

EXAMPLE User sends 0xF0 0x04 0x40 which sets the poll time to 64ms.
	
	*/
}


CStringA CExgDriverBciOpen03Setup::setRadioHost2DriverBaudRateDefault(BOOL bReadRspns)
{

	CStringA buff;

	if (!m_pCom2openBci) return buff;
	if (!m_pCom2openBci->isOpen()) return buff;

	// clear serial port buffers first
	m_pCom2openBci->clearBuf();

	if (0 == m_pCom2openBci->writeCmdUc1(OPENBCI_NEWV2_CMDKEY, OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
		return buff;
	}

	if (0 == m_pCom2openBci->writeCmdUc1(0x04, OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
		return buff;
	}

	if (bReadRspns) {
		addInfoStatus(m_pCom2openBci->m_stCurrentPortName);
		buff.Format("\n GetDefaultSettings for all channels\n");

		Sleep(OPENBCI_DATA_TIMEMAX); //waiting for setup
		buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);

		addInfoStatus(CString(buff));
	}

	return buff;
	
	/*
	Radio Set HOST to Driver Baud Rate to Default

0x05

Tells the Host RFDuino to send UART Serial data out at 115200 to the FTDI Virtual Serial Port.

Returns success and sends the baud rate in ASCII 115200.

EXAMPLE User sends 0xF0 0x05 to set the baud rate to 115200
	
	*/
}


CStringA CExgDriverBciOpen03Setup::setRadioHost2DriverBaudRateHighSpeed(BOOL bReadRspns)
{
	CStringA buff;

	if (!m_pCom2openBci) return buff;
	if (!m_pCom2openBci->isOpen()) return buff;

	// clear serial port buffers first
	m_pCom2openBci->clearBuf();

	if (0 == m_pCom2openBci->writeCmdUc1(OPENBCI_NEWV2_CMDKEY, OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
		return buff;
	}

	if (0 == m_pCom2openBci->writeCmdUc1(0x06, OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
		return buff;
	}
	if (bReadRspns) {
		addInfoStatus(m_pCom2openBci->m_stCurrentPortName);
		buff.Format("\n GetDefaultSettings for all channels\n");

		Sleep(OPENBCI_DATA_TIMEMAX); //waiting for setup
		buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);

		addInfoStatus(CString(buff));
	}

	return buff;
	/*
	Radio Set HOST to Driver Baud Rate to High-Speed mode

0x06

Tells the Host RFDuino to send UART Serial data out at 230400 to the FTDI Virtual Serial Port. Note this does not help increase sample rate of the system, but it does help prevent dropped packets by allowing the computer to pull data off the serial-port faster because the data arrives so much faster to the FTDI virtual serial port.

Returns success and sends the baud rate in ASCII 230400.
	*/
}


CStringA CExgDriverBciOpen03Setup::setRadioHost2DriverBaudRateHyperSpeed(BOOL bReadRspns)
{
	CStringA buff;

	if (!m_pCom2openBci) return buff;
	if (!m_pCom2openBci->isOpen()) return buff;

	// clear serial port buffers first
	m_pCom2openBci->clearBuf();

	if (0 == m_pCom2openBci->writeCmdUc1(OPENBCI_NEWV2_CMDKEY, OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
		return buff;
	}

	if (0 == m_pCom2openBci->writeCmdUc1(0x0A, OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
		return buff;
	}

	if (bReadRspns) {
		addInfoStatus(m_pCom2openBci->m_stCurrentPortName);
		buff.Format("\n GetDefaultSettings for all channels\n");

		Sleep(OPENBCI_DATA_TIMEMAX); //waiting for setup
		buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);

		addInfoStatus(CString(buff));
	}

	return buff;

	/*
	Radio Set HOST to Driver Baud Rate to Hyper-Speed mode

0x0A

Tells the Host RFDuino to send UART Serial data out at 921600 to the FTDI Virtual Serial Port. Note this does not help increase sample rate of the system, but it does help prevent dropped packets by allowing the computer to pull data off the serial-port faster because the data arrives so much faster to the FTDI virtual serial port.

Returns success and sends the baud rate in ASCII 921600.

EXAMPLE User sends 0xF0 0x0A to set the baud rate to 921600
	
	*/
}


CStringA CExgDriverBciOpen03Setup::setSampleRate(unsigned char nSr, BOOL bReadRspns)
{
	CStringA buff;

	if (!m_pCom2openBci) return buff;
	if (!m_pCom2openBci->isOpen()) return buff;

	// clear serial port buffers first
	m_pCom2openBci->clearBuf();

	assert((nSr >= 0) && (nSr <= 6));
	if (0 == m_pCom2openBci->writeCmdUc1('~', OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
		return buff;
	}
	if (0 == m_pCom2openBci->writeCmdUc1(nSr, OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
		return buff;
	}

	if (bReadRspns) {
		addInfoStatus(m_pCom2openBci->m_stCurrentPortName);
		buff.Format("\n GetDefaultSettings for all channels\n");

		Sleep(OPENBCI_DATA_TIMEMAX); //waiting for setup
		buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);

		addInfoStatus(CString(buff));
	}

	return buff;

	/*
	Sample Rate

~(COMMAND)
This works similar to the Channel Settings commands, however, there is no latching character. Power cycling the OpenBCI board will cause the sample rate to reset back to default of 250Hz.

IMPORTANT! The Cyton with USB Dongle cannot and will not stream data over 250SPS. Plug in the WiFi Shield to get speeds over 250SPS streaming. You may still write to an SD card though, the firmware will not send EEG data over the Bluetooth radios.

COMMAND

    0 = 16000 Hz
    1 = 8000 Hz
    2 = 4000 Hz
    3 = 2000 Hz
    4 = 1000 Hz
    5 = 500 Hz
    6 = 250 Hz
    ~ = Get current sample rate

EXAMPLE

First, user sends ~~

returns Sample rate is 250Hz$$$

Then, user sends ~5

returns Sample rate set to 500Hz$$$

NOTE: if not all commands are not received within 1 second, Timeout processing multi byte message - please send all commands at once as of v2$$$
	
	*/
}


CStringA CExgDriverBciOpen03Setup::getSampleRate(BOOL bReadRspns)
{
	CStringA buff;

	if (!m_pCom2openBci) return buff;
	if (!m_pCom2openBci->isOpen()) return buff;

	// clear serial port buffers first
	m_pCom2openBci->clearBuf();


	if (0 == m_pCom2openBci->writeCmdUc1('~', OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
		return buff;
	}
	if (0 == m_pCom2openBci->writeCmdUc1('~', OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
		return buff;
	}

	if (bReadRspns) {
		addInfoStatus(m_pCom2openBci->m_stCurrentPortName);
		buff.Format("\n GetDefaultSettings for all channels\n");

		Sleep(OPENBCI_DATA_TIMEMAX); //waiting for setup
		buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);

		addInfoStatus(CString(buff));
	}

	return buff;

	/*
	First, user sends ~~

returns Sample rate is 250Hz$$$
	
	*/
}


CStringA CExgDriverBciOpen03Setup::setBoardMode4AuxByte(unsigned char nMode, BOOL bReadRspns)
{
	CStringA buff;

	if (!m_pCom2openBci) return buff;
	if (!m_pCom2openBci->isOpen()) return buff;

	// clear serial port buffers first
	m_pCom2openBci->clearBuf();

	if (0 == m_pCom2openBci->writeCmdUc1('/', OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
		return buff;
	}
	if (0 == m_pCom2openBci->writeCmdUc1(nMode, OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
		return buff;
	}

	if (bReadRspns) {
		addInfoStatus(m_pCom2openBci->m_stCurrentPortName);
		buff.Format("\n GetDefaultSettings for all channels\n");

		Sleep(OPENBCI_DATA_TIMEMAX); //waiting for setup
		buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);

		addInfoStatus(CString(buff));
	}

	return buff;

	/*
	Board Mode

/(COMMAND)
This works similar to the sample rate. Power cycling the OpenBCI board will cause the board mode to return to default mode with accelerometer in the aux bytes.

COMMAND

    0 = Default mode - Sends accelerometer data in aux bytes
    1 = Debug mode - Sends serial output over the external serial port which is helpful for debugging.
    2 = Analog mode - Reads from analog pins A5(D11), A6(D12) and if no wifi shield is present, then A7(D13) as well.
    3 = Digital mode - Reads from analog pins D11, D12 and D17. If no wifi present then also D13 and D18.
    4 = Marker mode - Turns accel off and injects markers into the stream by sending _X_ whereX` is any char to add to the first AUX byte.
    / = Get current board mode

EXAMPLE

First, user sends //

returns Board mode is default$$$

Then, user sends /2

returns Board mode set to analog$$$

NOTE: if not all commands are not received within 1 second, 
Timeout processing multi byte message - please send all commands at once as of v2$$$
	
	*/
}


CStringA CExgDriverBciOpen03Setup::getBoardMode4AuxByte(BOOL bReadRspns)
{
	CStringA buff;

	if (!m_pCom2openBci) return buff;
	if (!m_pCom2openBci->isOpen()) return buff;

	// clear serial port buffers first
	m_pCom2openBci->clearBuf();

	if (0 == m_pCom2openBci->writeCmdUc1('/', OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
		return "Send command to get Mode4AuxByte failed!";
	}
	if (0 == m_pCom2openBci->writeCmdUc1('/', OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
		return "Send command to get Mode4AuxByte failed!";
	}

	if (bReadRspns) {
		addInfoStatus(m_pCom2openBci->m_stCurrentPortName);
		buff.Format("\n GetDefaultSettings for all channels\n");

		Sleep(OPENBCI_DATA_TIMEMAX); //waiting for setup
		buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);

		addInfoStatus(CString(buff));
	}

	return buff;
 
}


CStringA CExgDriverBciOpen03Setup::wifiShieldAttach(BOOL bReadRspns)
{
	CStringA buff;

	if (!m_pCom2openBci) return buff;
	if (!m_pCom2openBci->isOpen()) return buff;

	// clear serial port buffers first
	m_pCom2openBci->clearBuf();

	if (0 == m_pCom2openBci->writeCmdUc1('{', OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
		return  "Send command to get Mode4AuxByte failed!";
	}

	if (bReadRspns) {
		addInfoStatus(m_pCom2openBci->m_stCurrentPortName);
		buff.Format("\n GetDefaultSettings for all channels\n");

		Sleep(OPENBCI_DATA_TIMEMAX); //waiting for setup
		buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);

		addInfoStatus(CString(buff));
	}

	return buff;
}


CStringA CExgDriverBciOpen03Setup::wifiShieldRemove(BOOL bReadRspns)
{
	CStringA buff;

	if (!m_pCom2openBci) return buff;
	if (!m_pCom2openBci->isOpen()) return buff;

	// clear serial port buffers first
	m_pCom2openBci->clearBuf();

	if (0 == m_pCom2openBci->writeCmdUc1('}', OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
		return  "Send command to get Mode4AuxByte failed!";
	}
	if (bReadRspns) {
		addInfoStatus(m_pCom2openBci->m_stCurrentPortName);
		buff.Format("\n GetDefaultSettings for all channels\n");

		Sleep(OPENBCI_DATA_TIMEMAX); //waiting for setup
		buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);

		addInfoStatus(CString(buff));
	}

	return buff;
	/*
	Wifi Shield Commands
	{

	Try to attach a Wifi Shield

	returns Success will send response Success: Wifi attached$$$ on failure response will be Failure: Wifi not attached$$$. Failure happens when the wifi shield is not powered up or the wifi shield does not power correctly. Try power cycling the system if failure continues.

	}

	Remove an attached wifi shield.

	returns Success will send response Success: Wifi removed$$$ on failure response will be Failure: Wifi not removed$$$. Failure occurs when no wifi shield is present to remove.

	:

	Get the status of the wifi shield, will either be connected or not connected.

	returns With wifi shield successfully attached will send response Wifi present$$$. If there is no OpenBCI board attached, will send Wifi not present, send { to attach the shield$$$.

	;

	Perform a soft reset of the Wifi shield. Will do a power on reset of just the wifi shield.

	*/
}


CStringA CExgDriverBciOpen03Setup::getOpenBciFirmwareVersion(BOOL bReadRspns)
{
	CStringA buff;

	if (!m_pCom2openBci) return buff;
	if (!m_pCom2openBci->isOpen()) return buff;

	// clear serial port buffers first
	m_pCom2openBci->clearBuf();

	if (0 == m_pCom2openBci->writeCmdUc1('V', OPENBCI_CMD_TIMEMAX)) {//Write(data + i, 1) != 1) {
		return  "Get firmware version failed!";
	}

	if (bReadRspns) {
		addInfoStatus(m_pCom2openBci->m_stCurrentPortName);
		buff.Format("\n GetDefaultSettings for all channels\n");

		Sleep(OPENBCI_DATA_TIMEMAX); //waiting for setup
		buff += m_pCom2openBci->readWaitAll2StrA(OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);

		addInfoStatus(CString(buff));
	}

	return buff;

	/*
	Get Version

V To get firmware version

returns v3.1.1$$$
	
	*/
}



int CExgDriverBciOpen03Setup::setBaudHigh()
{
	//board.write(0xF0);
	//board.write(0x06);
	//delay(100);
	//print_bytes();

	//try {
	//	board.stop();
	//	board = new Serial(this, serialPort, 230400);
	//	println(serialPorts[serialPorts.length - 1]);
	//	byte input = byte(board.read());

	//	while (input != -1) {
	//		print(char(input));
	//		input = byte(board.read());
	//	}
	//	print("\n");
	//} catch (Exception e) {
	//	println("error opening serial with BAUD 230400");
	//}
	return 0;
	//====== SET BAUD TO HIGH-SPEED MODE =======
	//= Sets BAUD to a higher rate (230400)
	//=
	//= First writes 0xF0 to let the board know
	//= a command is coming, then writes the 
	//= command (0x06). 
	//=
	//= After a short delay it then prints bytes
	//= from the board.
	//==========================================
}


int CExgDriverBciOpen03Setup::setBaudDefault()
{
	/*
	board.write(0xF0);
    board.write(0x05);
    delay(100);
    print_bytes();
    
    try{
      board.stop();
      board = new Serial(this,serialPort,115200);
      println(serialPorts[serialPorts.length -1]);
      byte input = byte(board.read());
      
      while(input != -1){
        print(char(input));
        input = byte(board.read());
      }
      print("\n");
    }
    catch (Exception e){
      println("error opening serial with BAUD 115200");
    }
	
	*/
	return 0;
	//========== SET BAUD TO DEFAULT ===========
	//= Sets BAUD to it's default value (115200)
	//=
	//= First writes 0xF0 to let the board know
	//= a command is coming, then writes the 
	//= command (0x05). 
	//=
	//= After a short delay it then prints bytes
	//= from the board.
	//==========================================
}


int CExgDriverBciOpen03Setup::getSystemStatus()
{
	/*
	board.write(0xF0);
	board.write(0x07);
	delay(100);
	print_bytes();	
	*/

	return 0;
	//=========== GET SYSTEM STATUS ============
	//= Get's the current status of the system
	//=
	//= First writes 0xF0 to let the board know
	//= a command is coming, then writes the 
	//= command (0x07). 
	//=
	//= After a short delay it then prints bytes
	//= from the board.
	//==========================================
}


int CExgDriverBciOpen03Setup::autoconnect()
{
	/*
	String[] serialPorts = new String[Serial.list().length];
	serialPorts = Serial.list();

	if(board != null) board.stop();


	for(int i = 0; i < serialPorts.length; i++){
	try{
	serialPort = serialPorts[i];
	board = new Serial(this,serialPort,115200);
	println(serialPort);

	delay(100);

	board.write(0xF0);
	board.write(0x07);
	delay(100);
	if(confirm_openbci()) {print_onscreen("Board connected on port " +serialPorts[i] + " with BAUD 115200");return;}
	}
	catch (Exception e){
	println("Board not on port " + serialPorts[i] +" with BAUD 115200");
	}
	try{
	board = new Serial(this,serialPort,230400);
	println(serialPort);

	delay(100);

	board.write(0xF0);
	board.write(0x07);
	delay(100);
	if(confirm_openbci()) {print_onscreen("Board connected on port " +serialPorts[i] + " with BAUD 230400");return;}

	}
	catch (Exception e){
	println("Board not on port " + serialPorts[i] +" with BAUD 230400");
	}
	}
	
	
	*/
	return 0;
}


int CExgDriverBciOpen03Setup::confirOpenBci()
{
	/* 
	byte input = byte(board.read());
	if (char(input) == 'F' || char(input) == 'S') { trash_bytes();
	return true;
	} else return false;
	*/
	return 0;
}


int CExgDriverBciOpen03Setup::confirmOpenBciDraw()
{
	/*
	if(board != null){
	board.write(0xF0);
	board.write(0x07);
	delay(100);
	byte input = byte(board.read());
	if(char(input) == 'S'){trash_bytes(); return true;}
	else if(char(input) == 'F'){trash_bytes(); return false;}
	else return false;
	}
	else return false;
	*/
	return 0;

	//**** Helper function to check if board is currently connected ****/
}


int CExgDriverBciOpen03Setup::scanChannels()
{
	/*
	byte input = byte(board.read());
  StringBuilder sb = new StringBuilder();
  String the_string = "Success: System is Up$$$";
  
  while(input != -1){
    if(char(input) != '$') sb.append(char(input));
    input = byte(board.read());
  }
  
  
  for(int i = 1; i < 26; i++){
    channel_number = i;
    //Channel override
    board.write(0xF0);
    board.write(0x02);
    board.write(byte(channel_number));
    delay(100);
    
    input = byte(board.read());
    //throw out data from override
    while(input != -1){
      input = byte(board.read());
    }
    
    //Channel Status
    board.write(0xF0);
    board.write(0x07);
    delay(100);
    
    input = byte(board.read());
    sb = new StringBuilder();
    
    while(input != -1){
      sb.append(char(input));
      input = byte(board.read());
    }
    
    println(the_string);
    println(sb.toString());
    
    if(sb.toString().equals(the_string)) {
      print_onscreen("Successfully connected to channel: " + i);
      println("Successfully connected to channel: " + i); 
      return;
    }
    
    
    
  }
  
  print_onscreen("Could not connect, is your board powered on?");
  println("Could not connect, is your board powered on?");

      
	
	*/
	return 0;
	//Scans through channels until a success message has been found
}
