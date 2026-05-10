#include "stdafx.h"
#include "NeuromoreSerialportDeviceBciHandler.h"


CThreadHandlerSerialportDeviceBci::CThreadHandlerSerialportDeviceBci()
	: m_pDlgParent(NULL)
	, m_bStop(0)
{
	mSerialPort = NULL;
	mDevice = NULL;

	// default gain values
	mElectrodeGainSettings.Resize(16);
	for (uint32 i = 0; i<16; ++i)
		mElectrodeGainSettings[i] = 24;		// openbci default

	mLastPacketIndex = 0;
	mNumPackets = 0;
	mSampleRate = mDevice->m_dSamplingRate;// GetSampleRate();

	mTimer = new CNeuromoreTimerx();// QTimer();
	mTimer->inter = 2 * 1000 / mSampleRate;// setInterval(2 * 1000 / mSampleRate);

	mIsConnected = false;

	mAccValueLeft = 0.0;
	mAccValueUp = 0.0;
	mAccValueForward = 0.0;

	this->m_pMegData = NULL;
	this->m_pMDTrial = NULL;
	m_pStimTrigxj = NULL;
}

CThreadHandlerSerialportDeviceBci::~CThreadHandlerSerialportDeviceBci()
{
	if (mSerialPort != NULL) {
		// if device has timed out, it means the bluetooth connection is gone
		if (mDevice->IsTimeoutReached() == false)
			Disconnect();
		else {
			//mSerialPort->Clear();
			//mSerialPort->Close();
		}
	}
}

BOOL CThreadHandlerSerialportDeviceBci::InitInstance()
{
	// default gain values
	mElectrodeGainSettings.Resize(16);
	for (uint32 i = 0; i < 16; ++i) {
		mElectrodeGainSettings[i] = 24;		// openbci default
 	}

	mLastPacketIndex = 0;
	mNumPackets = 0;
	if (mDevice) {
		mSampleRate = mDevice->m_dSamplingRate;// GetSampleRate();
	}

	mTimer->Reset();// = new CNeuromoreTimerx();// QTimer();
	mTimer->inter = 2 * 1000 / mSampleRate;// setInterval(2 * 1000 / mSampleRate);

	mIsConnected = false;

	mAccValueLeft = 0.0;
	mAccValueUp = 0.0;
	mAccValueForward = 0.0;
 
	return true;
	/*
	AfxBeginThread( ThreadFunc, (LPVOID) ptp );
	AfxEndThread( 0 )

	CWinThread initialization process calls InitInstance()
	when it first creates the thread
	the thread and expects a TRUE return value.
	The default function returns FALSE so the thread will not start.

	*/
}

int CThreadHandlerSerialportDeviceBci::Run()
{
	assert(mSerialPort);
	assert(mDevice);  

	if(!checkInitComDvc(mSerialPort, mDevice)) return false;

 	bool success = Connect();
	if (success) {
		ReadStream();
	}

	return 0; //Run->0->OK!

	//// creat serial port
	//// creat serial port
	//if (!m_pSp) {//CMegSerialPortxj serialPort(mPortName, NULL);
	//	m_pSp = new CMegSerialPortxj();// mPortName, NULL);
	//	if (!m_pSp) return -1;
	//	m_pSp->m_stCurrentPortName = mPortName;
	//}
	//// try to connect to the versus
	//OpenBCISerialHandler serialHandler(&serialPort, mDevice, this);
 	//const bool success = serialHandler.Connect();


	//if (success == false)
	//	;// LogError("%s device failed to initialize", mDevice->GetName().AsChar());
	//else {
	//	;// LogDetailedInfo("%s device successfully initialized", mDevice->GetName().AsChar());

	//	// start event loop.
	//	//exec();
	//}

}
void CThreadHandlerSerialportDeviceBci::quit()
{
	m_bStop = true;
	wait();

	ExitInstance();
	//exit(true);
	/*
	You can simply call the CreatThread() function on the object (inherited from CWinThread) 
	but that starts the thread immediately and does not give you an opportunity to perform 
	any initialization on the contents of the object and can sometime cause a race condition.
	A nice way to start the thread [I think] is to start it suspended, 
	do some initialization and then resume it. I have set the m_bAutoDelete to false 
	so that when the thread is finished I can still access the contents of the class to get 
	the results, but that’s optional. Setting it to true (the default) means that
	when the thread terminates the object will automatically be deleted.

	*/
}

void CThreadHandlerSerialportDeviceBci::wait()
{
	WaitForSingleObject(m_hThread, INFINITE);

}


int CThreadHandlerSerialportDeviceBci::checkInitComDvc(CMegSerialPortxj* port, CNeuromoreDeviceBci* headset)
{
	mSerialPort = port;
	mDevice = headset;

	// default gain values
	mElectrodeGainSettings.Resize(16);
	for (uint32 i = 0; i < 16; ++i) {
		mElectrodeGainSettings[i] = 24;		// openbci default
 	}

	mLastPacketIndex = 0;
	mNumPackets = 0;
	mSampleRate = mDevice->m_dSamplingRate;// GetSampleRate();

	mTimer = new CNeuromoreTimerx();// QTimer();
	//QObject::connect(mTimer, SIGNAL(timeout()), this, SLOT(ReadStream()));
	//mTimer->setTimerType(Qt::PreciseTimer);
	mTimer->inter = 2 * 1000 / mSampleRate;// setInterval(2 * 1000 / mSampleRate);

	mIsConnected = false;

	mAccValueLeft = 0.0;
	mAccValueUp = 0.0;
	mAccValueForward = 0.0;
 
	return true;
}


bool CThreadHandlerSerialportDeviceBci::Connect()
{
	assert(mSerialPort); //must have been setup!
 

	// initialize qt serial component
	mSerialPort->open();// Init();

	//LogDetailedInfo("OpenBCI: configuring serial port");
	//
	// 1) try to configure and open the port
	BOOL bR = mSerialPort->configure(115200, PARITY_NONE, 8, 1);
 	// configure/open failed
	if (bR == false) {
		//LogError("OpenBCI: failed opening serial port");
		mSerialPort->traceComErr();
		Disconnect();
		return false;
	}
	//
	//	// wait a little before sending the first command
	Sleep(5000);
	//
	//	// clear buffers before sending / receiving the very first command
	mSerialPort->clearBufRead();// clear();
	mSerialPort->clearBufWrite();// clear();	//

	//	// configure channels
	if (mDevice->IsConfigured() == true) {
		; //LogDetailedInfo("OpenBCI: configuring channels");
	}

	if (ConfigureChannels(mDevice->GetConfig()) == false) {
		//LogError("OpenBCI: channels not configured correctly");

	}
	//
	//	// clear buffers (device answers channel config commands)
	if (mSerialPort->purgeAll() == false) {
		;//LogWarning("OpenBCI: serialport clear() failed");
	}
	//
	//	//LogDetailedInfo("OpenBCI: starting raw stream");
	//
	//	// send the start-raw-stream command
	if (SendStartCommand() == false) {
		mSerialPort->traceComErr();// PrintError();
		//LogError("OpenBCI:Error sending start command");
		Disconnect();
		return false;
	}


	// start data receive thread
	mTimer->start();

	return true;
}


// disconnect from openbci
void CThreadHandlerSerialportDeviceBci::Disconnect()
{
	if (mSerialPort == NULL)
		return;

	if (mSerialPort->isOpen() == true) {
		if (SendStopCommand() == true)
			mSerialPort->close();
	}

	mIsConnected = false;
}



// configure channels: send channel commands to openbci and set gain values of device
bool CThreadHandlerSerialportDeviceBci::ConfigureChannels(CHdwrConfigxj* pHwConfig)
{
	bool hasError = false;

	CNeuromoreArray<CMeAcgChannelxj*>	pConfigChnl = mDevice->m_aEegChnl;
	const uint32 numElectrodes = pConfigChnl.Size();// mDevice->GetNumNeuroSensors();
	 
	for (uint32 i = 0; i<numElectrodes; ++i) {
		if (NULL == pConfigChnl[i]) continue;
 
		// search for electrode parameters
		int hasConfig = 0;

		// 1) POWER_DOWN
		bool enable = pConfigChnl[i]->m_bEnable; // default = true;

 		// 2) GAIN_SET
		uint32 gainIndex = 6; // default = 24x
		if (pConfigChnl[i]->m_bHasGain) {//gainItem.IsNumber() == true) {
			hasConfig++;
			uint32 gain = pConfigChnl[i]->m_nGain;// gainItem.GetInt();

			// remember gain for raw value scaling
			mElectrodeGainSettings[i];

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
		if (pConfigChnl[i]->m_bUseInputType) {//typeItem.IsString() == true) {
			hasConfig++;
			CString type = pConfigChnl[i]->m_sInputType;// typeItem.GetString();
			if (type.CompareNoCase(_T("normal")) == 0)
				typeIndex = 0;
			else if (type.CompareNoCase(_T("shorted")) == 0)
				typeIndex = 1;
			else if (type.CompareNoCase(_T("bias_meas")) == 0)
				typeIndex = 2;
			else if (type.CompareNoCase(_T("mvdd")) == 0)
				typeIndex = 3;
			else if (type.CompareNoCase(_T("temp")) == 0)
				typeIndex = 4;
			else if (type.CompareNoCase(_T("testsig")) == 0)
				typeIndex = 5;
			else if (type.CompareNoCase(_T("bias_drp")) == 0)
				typeIndex = 6;
			else if (type.CompareNoCase(_T("bias_drn")) == 0)
				typeIndex = 7;
			else {
				//LogError("OpenBCI: config contains unknown channel mode '%s' for channel %i, defaulting to 'normal'", type.AsChar(), i + 1);
				hasError = true;
			}
		}

		// 4) BIAS_SET
		bool bias = pConfigChnl[i]->m_bHasBias; // default = true;

		// 5) SRB2_SET
		bool srb2 = pConfigChnl[i]->m_bSrb2; // default = true;
 

		// 6) SRB1_SET
		bool srb1 = pConfigChnl[i]->m_bSrb1; // default = false;

		// power-off also requires discocnect from bias and SRB2 (taken from openbci code)
		if (enable == false) {
			bias = false;
			srb2 = false;
		}

		// skip command if no value is set (use openbci default)
		if (hasConfig == true) {
			// also send power-off command, too
			if (enable == false) {
				if (SendChannelPowerCommands(i, enable) == false) {
					//LogError("OpenBCI: Error sending channel power-off command for channel %i", i + 1);
					hasError = true;
				}
			}

			if (SendChannelCommands(i, enable, gainIndex, typeIndex, bias, srb2, srb1) == false) {
				//LogError("OpenBCI: Error sending channel config command for channel %i", i + 1);
				hasError = true;
			}
		}
	}


	// flush read buffer
	mSerialPort->clearBufRead();// Clear();

	return !hasError;
}


// send the read-config command and append the answer to the string
bool CThreadHandlerSerialportDeviceBci::getChannelConfig(CString& outConfig)
{
	outConfig.Empty();

	// clear serial port buffers first
	mSerialPort->clearBuf();

	// write the command
	if (mSerialPort->writeCharCommand("?", 1) != 1)
		return false;

	// read very slowly...
	char buff[1];
	DWORD read = 0;
	while (mSerialPort->wait4ReadSyn(200) == true) {
		memset(buff, 0, 1);
		//const uint32 numBytes = mSerialPort->GetNumBytesAvailable();
		//buff.Resize(numBytes);
		if (FALSE == mSerialPort->readSynChar(buff, 1, read, true))
			continue; // ??
		if (read >= 1) {
			outConfig += CString(buff);
 		}

		Sleep(50);
	}

	return true;
}


// configure the amplifier channels
// gain = 0-6 (=1/2/4/6/8/12/24)
// inputType = 0-7
bool CThreadHandlerSerialportDeviceBci::SendChannelCommands(uint32 index, bool power, uint32 gainIndex, uint32 inputType, bool bias, bool srb2, bool srb1)
{
	// construct command (see https://github.com/OpenBCI/Docs/blob/master/software/01-OpenBCI_SDK.md)

	// map channel index to ascii char
	char channel;
	if (index < 8) // 0-7 -> '1'-'8'
		channel = char('1' + index);
	else // 8-15 -> Q/W/E/R/T/Y/U/I
	{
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
	command.Format("x%c%c%i%i%c%c%cX", channel, (power ? '0' : '1'), gainIndex, inputType, (bias ? '1' : '0'), (srb2 ? '1' : '0'), (srb1 ? '1' : '0'));
	const uint32 numBytes = command.GetLength();
	ASSERT(numBytes == 2 + 7);
	//LogDebug("OpenBCI: Sending Command '%s'", command.AsChar());
	
	mSerialPort->clearBuf();// Clear();

	//// send bytes separately and wait for a line of text as reply. This is faster than waiting for a safe amount of time each char (which adds up..)
	 const char* data = command.GetBuffer();
	CStringA buff;

	for (uint32 i = 0; i < numBytes; ++i) {
		//LogDebug("OpenBCI: writing \'%c\'", *(data + i));
		if (0 == mSerialPort->writeCharCommand(data + i, 1)) {//Write(data + i, 1) != 1) {
			//LogDebug("!!!!! write failed");
			return false; // abort, write failed
		}

		mSerialPort->wait4WriteSyn(50);
		mSerialPort->wait4ReadSyn(50);
		//Sleep(100);

		// QT BUG QT BUG QT BUG
		// HACKHACKHACK
		uint32 numTries = 0;
		const uint32 maxNumTries = 10; // 10*5 ms = 50 ms max time for response
		buff = mSerialPort->readSynAll2StrA();
		while (mSerialPort->wait4ReadSyn(5) ||
			   mSerialPort->getNumBytes4readSyn() > 0 ||
			   numTries < maxNumTries) {

			// unless we call bytesAvailable() on the serial port, readAll doesn't reply with the current data (sometimes old data, but most of the times no data at all)
			//ASSERT(mSerialPort->GetNumBytesAvailable() != -1);
			buff += mSerialPort->readSynAll2StrA();
			numTries++;
		}

		//LogDebug("OpenBCI: answered with '%s'", buff.AsChar());
	}

	mSerialPort->clearBuf();// Clear();

	return true;
}


// turn channels on or off
bool CThreadHandlerSerialportDeviceBci::SendChannelPowerCommands(uint32 index, bool enable)
{
	// get command char using two 16-level switch condition
	char c = 0;

	// power on channel
	if (enable == true) {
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
			default: return false;
		}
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
			default: return false;
		}
	}

	// send command
	//const bool success = (mSerialPort->Write(&c, 1) == 1);
	return true;// success;
}


// start raw data stream
bool CThreadHandlerSerialportDeviceBci::SendStartCommand()
{
	if (mSerialPort->writeCharCommand("b", 1) == 1)
		return true;

	return false;
}


// stop raw data stream
bool CThreadHandlerSerialportDeviceBci::SendStopCommand()
{
	if (mSerialPort->writeCharCommand("s", 1) == 1)
		return true;

	return false;
}


// reset board
bool CThreadHandlerSerialportDeviceBci::SendResetCommand()
{
	if (mSerialPort->writeCharCommand("v", 1) == 1)
		return true;

	return false;
}


void CThreadHandlerSerialportDeviceBci::ReadStreamPacketProcess(const OpenBCIStreamPacket& packet)
{
	if (mDevice->IsEnabled() == false)
		return;

	// this is first packet (we now know the device has received our start stream command and answered)
	if (mIsConnected == false) {
		mIsConnected = true;
		//LogInfo("OpenBCI connected");
	}

	// get current packet index and check for lost packets
	const uint32 currentPacketIndex = (uint32)packet.GetSampleNumber();
	const uint32 expectedPacketIndex = (mLastPacketIndex + 1) % 256;
	if (currentPacketIndex != expectedPacketIndex) {

		// we lost packets -> calculate how many (remember: index is modulo 256!)
		uint32 numLostPackets = 0;
		if (currentPacketIndex > expectedPacketIndex)
			numLostPackets = currentPacketIndex - expectedPacketIndex;
		else
			numLostPackets = (currentPacketIndex + 256) - expectedPacketIndex;

		//LogDetailedInfo("CThreadHandlerSerialportDeviceBci: missing %i packets (index is %i, should be %i)", numLostPackets, currentPacketIndex, expectedPacketIndex);
		// TODO: First two packets contains obsolete data. This causes an exception at this point. Has to be handled
		// add zero values to compensate for lost samples
		/*for (uint32 i=0; i<mDevice->GetNumElectrodes(); ++i)
		mDevice->GetSensor(i)->HandleLostSamples(numLostPackets);*/

	}
	mLastPacketIndex = currentPacketIndex;


	// read out streampacket and feed raw samples into sensor channels
	const OpenBCIStreamEEGData* sensors = packet.mSensors;

	// if this is a openbci + daisy device the 16 channels come in two successive packets (effective samplerate is halfed)
	if (mDevice->m_uDeviceType == HDWR_COM_OPENBCI_DAISY) {
		const uint32 numElectrodes = 8;
		// first or second half? (offset is either 0 (main board packets) or 7 (daisy packets)
		const bool isFromDaisy = (currentPacketIndex % 2 == 0) ? true : false;
		const uint32 sensorIndexOffset = (isFromDaisy ? numElectrodes : 0);
		for (uint32 i = 0; i < numElectrodes; ++i) {
			const double gain = mElectrodeGainSettings[i];
			const uint32 base = pow(2, 23) - 1.0;
			const double scale = 4.5 / gain / base;

			const double sampleValue = sensors[i].GetValue() * scale;
			mDevice->m_aEegChnl[i + sensorIndexOffset]->addV(sampleValue);//AddQueuedSample((double)sampleValue);
		}
	} else {
		// 8 channel device (and maybe ganglion)
		const uint32 numElectrodes = mDevice->GetNumNeuroSensors();
		for (uint32 i = 0; i < numElectrodes; ++i) {
			const double gain = mElectrodeGainSettings[i];
			const uint32 base = pow(2, 23) - 1.0;
			const double scale = 4.5 / gain / base;

			const double sampleValue = sensors[i].GetValue() * scale;
			mDevice->m_aEegChnl[i]->addV(sampleValue);// AddQueuedSample((double)sampleValue);
		}
	}
	
	// read out acceleration streampacket and feed them into the sensor channels
	const OpenBCIStreamAccData* accSensor = packet.mAcceleration;
	double accValueLeftDelta = accSensor[0].GetValue();
	double accValueForwardDelta = accSensor[1].GetValue();
	double accValueUpDelta = accSensor[2].GetValue();

	const uint32 scaleFactor = 8500;
	accValueLeftDelta /= scaleFactor;
	accValueUpDelta /= scaleFactor;
	accValueForwardDelta /= scaleFactor;

	if (accValueLeftDelta != 0)
		mAccValueLeft = accValueLeftDelta;

	if (accValueUpDelta != 0)
		mAccValueUp = accValueUpDelta;

	if (accValueForwardDelta != 0)
		mAccValueForward = accValueForwardDelta;

	// set values for acceleration
	mDevice->m_aAclChnlFwd->addV(mAccValueForward);// GetAccLeftSensor()->AddQueuedSample((double)mAccValueLeft);
	mDevice->m_aAclChnlUp->addV(mAccValueUp);//GetAccUpSensor()->AddQueuedSample((double)mAccValueUp);
	mDevice->m_aAclChnlLft->addV(mAccValueLeft);//GetAccForwardSensor()->AddQueuedSample((double)mAccValueForward);
}


// read one stream packet from serial port into data struct
bool CThreadHandlerSerialportDeviceBci::ReadStreamPacket(OpenBCIStreamPacket* data)
{
	if (mSerialPort == NULL)
		return false;

	// no data -> return (probably does not happen?)
	if (0 == mSerialPort->getNumBytes4readSyn()) //GetNumBytesAvailable() == 0)
		return false;

	// check if first byte is a stream packet header char
	char header=0;
 	mSerialPort->readSyn1Char(header,true);// GetChar(&header);
	if (header != OpenBCIStreamPacket::GetProtocolHeader()) {
		// first byte is not the header of a stream packet 

		// if we received an 's', the openbci was disconnected
		if (header == 's' && mDevice->IsStreaming() == true) {
			Disconnect();
			return false;
		} else {
			// forward until header char is found
			while (mSerialPort->getNumBytes4readSyn() > 0 && header != OpenBCIStreamPacket::GetProtocolHeader()) {

				mSerialPort->readSyn1Char(header,true);// GetChar(&header);
 				//LogDebug("OpenBCI: dropped rx byte %c", header);
 			}

			// put back header char (if any)
			if (header == OpenBCIStreamPacket::GetProtocolHeader())
				mSerialPort->unGetChar(header);// UngetChar(header);
			else
				return false;
		}
	} else {
		mSerialPort->unGetChar(header);//UngetChar(header);
	}

	// check if the buffer has enough bytes are present to read the rest
	//const uint32 packetSize = sizeof(data);
	// FIXME: Why is sizeof(data) = 4 bytes? This doesn't make any sense
	const uint32 packetSize = sizeof(data->mHeader) + sizeof(data->mSampleNumber) +
		sizeof(data->mSensors) + sizeof(data->mAcceleration) +
		sizeof(data->mFooter);

	//if (mSerialPort->GetNumBytesAvailable() < packetSize)
	//	return false;

	// try to read the stream packet
	DWORD nRead = 0;
	int nR = mSerialPort->readSynChar((char*)data, packetSize, nRead, false);

	ASSERT(nRead == packetSize);

	// debug : print received data bytes as hex to console
	CStringA tmp;
	unsigned char* bdata = reinterpret_cast<unsigned char*>(data);
	for (uint32 i = 0; i<nRead; i++)
	{
		TRACE("%x ", (int)bdata[i]);
		//tmp.Format("%x ",(int)bdata[i]);
		//OutputDebugStringA(tmp.AsChar());
	}
	TRACE(" \n");

	return true;
}

void CThreadHandlerSerialportDeviceBci::ReadStream()
{
	//check;
	ASSERT(m_pMegData);
	ASSERT(m_pMDTrial);
	double dSr = m_pMegData->getSampleRate();
	int nChnl = m_pMDTrial->getTotalChannel();
	__int64 nSmpMax = m_pMDTrial->getTotalSample();
	CMeAcgChannelxj** ppChl = m_pMDTrial->getAllChannelPt(); assert(ppChl);

	m_pMDTrial->m_nAcqRecordPt = 0;
	m_pMDTrial->m_nAcqDrawPt = 0;

	m_pMDTrial->m_nMonitRepeat = 0;
	m_pMDTrial->m_nAcqInputPt = 0;
	mNumPackets = 0;


	//flush serial instream do debug log
 	CString str = mSerialPort->readSynAll2StrA();
	TRACE(str + "\n");

	//try to read stream packets
	m_bStop = false;
	while ((ReadStreamPacket(&mStreamPacket) == true) && (!m_bStop)) {
		if (mStreamPacket.Verify() == true) {
			ReadStreamPacketProcess(mStreamPacket);
			m_pMDTrial->m_nAcqInputPt++;
			mNumPackets++;

			if ((mNumPackets >= nSmpMax) || (m_pMDTrial->m_nAcqInputPt >= nSmpMax)) {
				mNumPackets = 0;//re-start;
				m_pMDTrial->m_nAcqInputPt = 0;
				m_pMDTrial->m_nMonitRepeat++;
			}

			if (m_pDlgParent) {
				m_pDlgParent->PostMessage(WMU_MEACQ_MONIT_NEWDATA, 0, 0); //SendMessage
			}
			TRACE("Read %i stream packets", mNumPackets);
		} else {
			TRACE("CThreadHandlerSerialportDeviceBci: received invalid stream packet:");
		}
	}

}
