#include "stdafx.h"
#include "ExgDriverBciOpen06Record.h"
//#include "BrainBayDefs.h"

CExgDriverBciOpen06Record::CExgDriverBciOpen06Record()
{
}


CExgDriverBciOpen06Record::~CExgDriverBciOpen06Record()
{
}


int CExgDriverBciOpen06Record::s3ReadStream()
{
	//check;
	ASSERT(m_pMegData);
	ASSERT(m_pMDTrial);
	int nChnl = m_pMDTrial->getTotalChannel();
	__int64 nSmpMax = m_pMDTrial->getTotalSample();
	CMeAcgChannelxj** ppChl = m_pMDTrial->getAllChannelPt(); assert(ppChl);

	m_pMDTrial->m_nAcqPrcsPt = 0;
	m_pMDTrial->m_nAcqDrawPt = 0;

	m_pMDTrial->m_uAcqRepeat = 0;
	m_pMDTrial->m_nAcqInputPt = 0;
	//mNumPackets = 0;
	int channelsInPacket = 0;
	int n8c3aPkgSzByte = 0;

	assert(m_pDeviceBci);
	switch (m_pDeviceBci->m_uDeviceType) {
		case HDWR_COM_OPENBCI_CYTON:
			channelsInPacket = 8;
			assert((8 + 3) == nChnl); //8 EEG channel, and 3 acceleration channel;
			n8c3aPkgSzByte = 33;
			break;
		case HDWR_COM_OPENBCI_DAISY:
			channelsInPacket = 16;
			assert((16 + 3) == nChnl);
			n8c3aPkgSzByte = 33;
			break;
		default:
			assert(false);
			return false;
 	}
 

	SecureZeroMemory(m_ucBuf, sizeof(m_ucBuf));
	SecureZeroMemory(&m_PACKET, sizeof(m_PACKET));// .readstate = 0;
	m_PACKET.readstate = 0;

	m_nBufPos4Read = 0;
	m_nBufPos4Parse = 0;
	m_nParsPkg2Chnl = 0;

	//clear buffers before sending / receiving the very first command
	assert(m_pCom2openBci);
	if (!m_pCom2openBci->clearBuf()) return false;// clear();
	if (!m_pCom2openBci->purgeAll()) return false;
	if (0 == m_pCom2openBci->writeCmdUc1('b', OPENBCI_CMD_TIMEMAX)) {// if (1 != m_pCom2openBci->writeCmdC("b", 1)) //writeCmdC("b", 1);
		m_pCom2openBci->traceComErr();
		return false;
	}

	m_bStopReadData = false;
	do {
		//1. check and read data;
		int nExpect = m_pCom2openBci->getNumBytes4read();
		if ((m_nBufPos4Read + nExpect) >= READBUFSZ_OPENBCI) {//assumed to have a large buffer, which is much bigger than each read size;
			int residue = m_nBufPos4Read - m_nBufPos4Parse; ASSERT(residue <= n8c3aPkgSzByte);
			for (int i = 0; i < residue; i++) { //take care of the corner;
				m_ucBuf[i] = m_ucBuf[m_nBufPos4Parse + i];
			}
			m_nBufPos4Parse = m_nBufPos4Read = residue;
			TRACE("repeat buffer \n");
		}
		int nRead = m_pCom2openBci->readEegWait(m_ucBuf, m_nBufPos4Read, READBUFSZ_OPENBCI, OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);// ReadComPort(comdev, buffer, inpos, COMREADERBUFLEN);
		

		//2. Processing the data;
		if (nRead > 0) {
			unsigned char* pNewDataB = m_ucBuf + m_nBufPos4Parse;

			for (int i = 0; i < nRead; i++) {
				s3ParseByteOpenBci(&m_PACKET, pNewDataB[i], channelsInPacket);
			}
			//m_nBufPos4Read += nRead;
			m_nBufPos4Parse += nRead;
		}

	} while (!m_bStopReadData);
	 

	if (!m_pCom2openBci->clearBufWrite()) {
		TRACE("Clean write buffer error:%d \n", GetLastError());
	}

	if (0 == m_pCom2openBci->writeCmdUc1('s', OPENBCI_CMD_TIME)) {// if (1 != m_pCom2openBci->writeCmdC("b", 1)) //writeCmdC("b", 1);
		m_pCom2openBci->traceComErr();
		//return false;
	}
	//amPostMessage(WMU_MEACQ_END, 0, 0);

	return true;

		//inpos = (inpos + i) % READBUFSZ_OPENBCI;// COMREADERBUFLEN;
		//if (inpos != outpos) {
		//	float act_outvalue = (float)m_ucBuf[outpos] / 256 * ((float)out_ports[0].out_max - (float)out_ports[0].out_min) + (float)out_ports[0].out_min;
		//	//pass_values(0, act_outvalue);
		//	outpos = (++outpos) % READBUFSZ_OPENBCI;// COMREADERBUFLEN;
		//	processed++;
		//}





}

int CExgDriverBciOpen06Record::s2ReadStream()
{
	//check;
	ASSERT(m_pMegData);
	ASSERT(m_pMDTrial);
	int nChnl = m_pMDTrial->getTotalChannel();
	__int64 nSmpMax = m_pMDTrial->getTotalSample();
	CMeAcgChannelxj** ppChl = m_pMDTrial->getAllChannelPt(); assert(ppChl);

	m_pMDTrial->m_nAcqPrcsPt = 0;
	m_pMDTrial->m_nAcqDrawPt = 0;

	m_pMDTrial->m_uAcqRepeat = 0;
	m_pMDTrial->m_nAcqInputPt = 0;
	//mNumPackets = 0;
	int channelsInPacket = 0;
	int n8c3aPkgSzByte = 0;

	assert(m_pDeviceBci);
	switch (m_pDeviceBci->m_uDeviceType) {
		case HDWR_COM_OPENBCI_CYTON:
			channelsInPacket = 8;
			assert((8 + 3) == nChnl); //8 EEG channel, and 3 acceleration channel;
			n8c3aPkgSzByte = 33;
			break;
		case HDWR_COM_OPENBCI_DAISY:
			channelsInPacket = 16;
			assert((16 + 3) == nChnl);
			n8c3aPkgSzByte = 33;
			break;
		default:
			assert(false);
			return false;
 	}
 

	SecureZeroMemory(m_ucBuf, sizeof(m_ucBuf));
	SecureZeroMemory(&m_PACKET, sizeof(m_PACKET));// .readstate = 0;
	m_PACKET.readstate = 0;

	m_nBufPos4Read = 0;
	m_nBufPos4Parse = 0;
	m_nParsPkg2Chnl = 0;

	//clear buffers before sending / receiving the very first command
	assert(m_pCom2openBci);
	if (!m_pCom2openBci->clearBuf()) return false;// clear();
	if (!m_pCom2openBci->purgeAll()) return false;
	if (0 == m_pCom2openBci->writeCmdUc1('b', OPENBCI_CMD_TIMEMAX)) {// if (1 != m_pCom2openBci->writeCmdC("b", 1)) //writeCmdC("b", 1);
		m_pCom2openBci->traceComErr();
		return false;
	}

	m_bStopReadData = false;
	do {
		//1. check and read data;
		int nExpect = m_pCom2openBci->getNumBytes4read();
		if ((m_nBufPos4Read + nExpect) >= READBUFSZ_OPENBCI) {//assumed to have a large buffer, which is much bigger than each read size;
			int residue = m_nBufPos4Read - m_nBufPos4Parse; ASSERT(residue <= n8c3aPkgSzByte);
			for (int i = 0; i < residue; i++) { //take care of the turn around ;
				m_ucBuf[i] = m_ucBuf[m_nBufPos4Parse + i];
			}
			m_nBufPos4Parse = m_nBufPos4Read = residue;
			TRACE("repeat buffer \n");
		}
		DWORD nRead = m_pCom2openBci->readEegWait(m_ucBuf, m_nBufPos4Read, READBUFSZ_OPENBCI, OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);// ReadComPort(comdev, buffer, inpos, COMREADERBUFLEN);
		

		//2. Processing the data;
		if (nRead > 0) {
			unsigned char* pNewDataB = m_ucBuf + m_nBufPos4Parse;

			for (int i = 0; i < nRead; i++) {
				s2ParseByteOpenBci(&m_PACKET, pNewDataB[i], channelsInPacket);
			}
			//m_nBufPos4Read += nRead;
			m_nBufPos4Parse += nRead;
		}

	} while (!m_bStopReadData);
	 

	if (!m_pCom2openBci->clearBufWrite()) {
		TRACE("Clean write buffer error:%d \n", GetLastError());
	}

	if (0 == m_pCom2openBci->writeCmdUc1('s', OPENBCI_CMD_TIMEMAX)) {// if (1 != m_pCom2openBci->writeCmdC("b", 1)) //writeCmdC("b", 1);
		m_pCom2openBci->traceComErr();
		//return false;
	}
	//amPostMessage(WMU_MEACQ_END, 0, 0);

	return true;

		//inpos = (inpos + i) % READBUFSZ_OPENBCI;// COMREADERBUFLEN;
		//if (inpos != outpos) {
		//	float act_outvalue = (float)m_ucBuf[outpos] / 256 * ((float)out_ports[0].out_max - (float)out_ports[0].out_min) + (float)out_ports[0].out_min;
		//	//pass_values(0, act_outvalue);
		//	outpos = (++outpos) % READBUFSZ_OPENBCI;// COMREADERBUFLEN;
		//	processed++;
		//}





}

int CExgDriverBciOpen06Record::s3ParseByteOpenBci(PACKETStructX* pK, unsigned char actbyte, int channelsInPacket)
{
	assert(pK);
	static int bytecounter = 0;
	static int channelcounter = 0;
	static int tempval = 0;
	static unsigned char framenumber = 0;

	switch (pK->readstate) {

		// To better sync up when lost, look for two byte sequence.  It has happened
		// previously, that when data contains lots of A0's, sync could not reestablish.
		//
		case 0:
			if (actbyte == 0xC0) {			// look for end indicator
				pK->readstate++;
			}
			break;

		case 1:	
			if (actbyte == 0xA0) {		    // look for start indicator next
				pK->readstate++;
			} else {
				pK->readstate = 0;
			}
			break;
		case 2:
			if (actbyte != framenumber) {// but go ahead and parse it anyway, 
				pK->nSyncLoss++;
			}
			framenumber = actbyte + 1;		// next expected frame number
			bytecounter = 0;
			channelcounter = 0;
			tempval = 0;
			pK->readstate++;
			break;

		case 3: // get channel values 
			tempval |= (((unsigned int)actbyte) << (16 - (bytecounter * 8)));		// big endian
			// tempval |= (((unsigned int)actbyte) << (bytecounter*8));	// little endian
			bytecounter++;
			if (bytecounter == 3) {
				if ((tempval & 0x00800000) > 0) {
					tempval |= 0xFF000000;
				} else {
					tempval &= 0x00FFFFFF;
				}
				pK->buffer[channelcounter] = tempval;
				channelcounter++;
				if (channelcounter == channelsInPacket) {  // all channels arrived !
					pK->readstate++;
					bytecounter = 0;
					tempval = 0;
				} else { bytecounter = 0; tempval = 0; }
			}
			break;

		case 4: // get accelerometer XYZ
			tempval |= (((unsigned int)actbyte) << (8 - (bytecounter * 8)));		// big endian
			// tempval |= (((unsigned int)actbyte) << (bytecounter*8));	// little endian
			bytecounter++;
			if (bytecounter == 2) {
				if ((tempval & 0x00008000) > 0) {
					tempval |= 0xFFFF0000;
				} else {
					tempval &= 0x0000FFFF;
				}
				pK->buffer[channelcounter] = tempval;
				channelcounter++;
				if (channelcounter == (channelsInPacket + 3)) {  // all channels arrived !
					pK->readstate++;
					pK->nParsedChnl += channelcounter;
					channelcounter = 0;
					bytecounter = 0;
					tempval = 0;
				} else { 
					bytecounter = 0; 
					tempval = 0; 
				}
			}
			break;

		case 5:
			if (actbyte == 0xC0){          //if correct end delimiter found:
				s3PassPkg2ChnlOpenBci(pK);   // process_packets()call message pump
				assert(0 == pK->nParsedChnl);
				pK->readstate = 1;
			} else {
				pK->nSyncLoss++;
				pK->readstate = 0;	// resync
			}
			break;

		default:
			pK->readstate = 0;  // resync
	}

	return true;


	/********************************************************************

	Packet Parser for OpenBCI:

	https://github.com/OpenBCI/OpenBCI/wiki/Data-Format-for-OpenBCI-V3

	3-byte signed integers are stored in 'big endian' format, MSB first.
	The 3-byte values are converted to 4-byte signed longs during the unpacking.

	Accelerometer data are 2-byte signed ints.  Also converted to signed longs.

	Start Indicator: 0xA0
	Frame number   : 1 byte  (advances on each packet)
	Channel N data : 3 bytes per channel (repeats for ch 1-8, or ch 1-16)
	...
	A_channel X    : 2 bytes (note these may also be instead, optional user data,
	A_channel Y    : 2 bytes  replacing accelerometer values.)
	A_channel Z    : 2 bytes
	End Indcator:    0xC0
	**********************************************************************/

}

int CExgDriverBciOpen06Record::s2ParseByteOpenBci(PACKETStructX* pK, unsigned char actbyte, int channelsInPacket)
{
	assert(pK);

 
	boolean flag_copyRawDataToFullData = false;

	//println("InterfaceSerial: interpretBinaryStream: pK->readstate " + pK->readstate);
	switch (pK->readstate) {
		case 0:
			//look for header byte
			if (actbyte == byte(0xA0)) {          // look for start indicator
				// println("InterfaceSerial: interpretBinaryStream: found 0xA0");
				pK->readstate++;
			}
			break;
		case 1:
			{
				//check the packet counter
				// println("case 1");
				byte inByte = actbyte;
				m_pkgReceivedRaw.sampleIndex = int(inByte); //changed by JAM
				if ((m_pkgReceivedRaw.sampleIndex - pK->prevSampleIndex) != 1) {
					if (m_pkgReceivedRaw.sampleIndex != 0) {  // if we rolled over, don't count as error
						pK->serialErrorCounter++;
						pK->werePacketsDroppedSerial = true; //set this true to activate packet duplication in serialEvent

						if (m_pkgReceivedRaw.sampleIndex < pK->prevSampleIndex) {   //handle the situation in which the index jumps from 250s past 255, and back to 0
							pK->numPacketsDroppedSerial = (m_pkgReceivedRaw.sampleIndex + 255) - pK->prevSampleIndex; //calculate how many times the last received packet should be duplicated...
						} else {
							pK->numPacketsDroppedSerial = m_pkgReceivedRaw.sampleIndex - pK->prevSampleIndex; //calculate how many times the last received packet should be duplicated...
						}

						//println("InterfaceSerial: apparent sampleIndex jump from Serial data: " + prevSampleIndex + " to  " + m_pkgReceivedRaw.sampleIndex + ".  Keeping packet. (" + serialErrorCounter + ")");
					}
				}
				pK->prevSampleIndex = m_pkgReceivedRaw.sampleIndex;
				pK->localByteCounter = 0;  //prepare for next usage of localByteCounter
				pK->localChannelCounter = 0; //prepare for next usage of localChannelCounter
				pK->readstate++;
			}
			break;
		case 2:
			// get ADS channel values
			// println("case 2");
			pK->localAdsByteBuffer[pK->localByteCounter] = actbyte;
			pK->localByteCounter++;
			if (pK->localByteCounter == 3) { //good for one channel 3 bytes;
				m_pkgReceivedRaw.values[pK->localChannelCounter] = interpret24bitAsInt32(pK->localAdsByteBuffer);
				//memcpy(pK->localAdsByteBuffer, m_pkgReceivedRaw.rawValues[pK->localChannelCounter], 3);direct copy to channel data
				pK->localChannelCounter++;
				if (pK->localChannelCounter == 8) { //nDataValuesInPacket) {
					// all ADS channels arrived !
					// println("InterfaceSerial: interpretBinaryStream: localChannelCounter = " + localChannelCounter);
					pK->readstate++;
					if (pK->prefered_datamode != DATAMODE_BIN_WAUX) pK->readstate++;  //if not using AUX, skip over the next readstate
					pK->localByteCounter = 0;
					pK->localChannelCounter = 0;
					//isNewDataPacketAvailable = true;  //tell the rest of the code that the data packet is complete
				} else {
					//prepare for next data channel
					pK->localByteCounter = 0; //prepare for next usage of localByteCounter
				}
			}
			break;
		case 3:
			// get LIS3DH channel values 2 bytes times 3 axes
			// println("case 3");
			pK->localAccelByteBuffer[pK->localByteCounter] = actbyte;
			pK->localByteCounter++;
			if (pK->localByteCounter == 2) {
				m_pkgReceivedRaw.auxValues[pK->localChannelCounter] = interpret16bitAsInt32(pK->localAccelByteBuffer);
				//memcpy(pK->localAccelByteBuffer, m_pkgReceivedRaw.rawAuxValues[pK->localChannelCounter],3); //direct copy to Channel;
				if (m_pkgReceivedRaw.auxValues[pK->localChannelCounter] != 0) {
					pK->validAuxValues[pK->localChannelCounter] = m_pkgReceivedRaw.auxValues[pK->localChannelCounter];
					pK->freshAuxValuesAvailable[pK->localChannelCounter] = true;
					pK->freshAuxValues = true;
				} else {
					pK->freshAuxValues = false;
				}
				pK->localChannelCounter++;
				if (pK->localChannelCounter == pK->nAuxValues) { //number of accelerometer axis) {
					// all Accelerometer channels arrived !
					// println("InterfaceSerial: interpretBinaryStream: Accel Data: " + m_pkgReceivedRaw.auxValues[0] + ", " + m_pkgReceivedRaw.auxValues[1] + ", " + m_pkgReceivedRaw.auxValues[2]);
					pK->readstate++;
					pK->localByteCounter = 0;
					//isNewDataPacketAvailable = true;  //tell the rest of the code that the data packet is complete
				} else {
					//prepare for next data channel
					pK->localByteCounter = 0; //prepare for next usage of localByteCounter
				}
			}
			break;
		case 4:
			//look for end byte
			// println("case 4");
			if (actbyte == byte(0xC0) || actbyte == byte(0xC1)) {    // if correct end delimiter found:
				// println("... 0xCx found");
				// println("InterfaceSerial: interpretBinaryStream: found end byte. Setting isNewDataPacketAvailable to TRUE");
				pK->isNewDataPacketAvailable = true; //original place for this.  but why not put it in the previous case block
				flag_copyRawDataToFullData = true;  //time to copy the raw data packet into the full data packet (mainly relevant for 16-chan OpenBCI)
			} else {
				pK->serialErrorCounter++;
				//println("InterfaceSerial: interpretBinaryStream: Actbyte = " + actbyte);
				//println("InterfaceSerial: interpretBinaryStream: expecteding end-of-packet byte is missing.  Discarding packet. (" + serialErrorCounter + ")");
			}
			pK->readstate = 0;  // either way, look for next packet
			break;
		default:
			//TRACE("InterfaceSerial: interpretBinaryStream: Unknown byte: " + actbyte + " .  Continuing...");
			pK->readstate = 0;  // look for next packet
	}

	if (flag_copyRawDataToFullData) {
		s2PassPkg2ChnlOpenBci(); 
		pK->isNewDataPacketAvailable = false;  
		flag_copyRawDataToFullData = false;
	}
	return true;

	/* **** Borrowed from Chris Viegl from his OpenBCI parser for BrainBay
	Modified by Joel Murphy and Conor Russomanno to read OpenBCI data
	Packet Parser for OpenBCI (1-N channel binary format):
	3-byte data values are stored in 'little endian' formant in AVRs
	so this protocol parser expects the lower bytes first.
	Start Indicator: 0xA0
	EXPECTING STANDARD PACKET LENGTH DON'T NEED: Packet_length  : 1 byte  (length = 4 bytes framenumber + 4 bytes per active channel + (optional) 4 bytes for 1 Aux value)
	Framenumber     : 1 byte (Sequential counter of packets)
	Channel 1 data  : 3 bytes
	...
	Channel 8 data  : 3 bytes
	Aux Values      : UP TO 6 bytes
	End Indcator    : 0xC0
	TOTAL OF 33 bytes ALL DAY
	*/

}

int CExgDriverBciOpen06Record::s3PassPkg2ChnlOpenBci(PACKETStructX* pK)
{
	assert(pK);
	int channelsInPacket = 0;
	int nTc = 0;
	assert(m_pDeviceBci);
	switch (m_pDeviceBci->m_uDeviceType) {
		case HDWR_COM_OPENBCI_CYTON:
			channelsInPacket = 8;
			nTc = (8 + 3); //8 EEG channel, and 3 acceleration channel;
			break;
		case HDWR_COM_OPENBCI_DAISY:
			channelsInPacket = 16;
			nTc = (16 + 3); //8 EEG channel, and 3 acceleration channel;
			break;
		default:
			assert(false);
			return false;
	}

	int nChnl = m_pMDTrial->getTotalChannel(); assert(nChnl == nTc);
	__int64 nSmpMax = m_pMDTrial->getTotalSample();
	CMeAcgChannelxj** ppChl = m_pMDTrial->getAllChannelPt(); assert(ppChl);
	if (m_pMDTrial->m_nAcqInputPt >= nSmpMax){
		m_pMDTrial->m_nAcqInputPt = 0;//re-start;
 	}
	__int64 nDp = m_pMDTrial->m_nAcqInputPt;


	int nV=0;
	for (int k = 0; k < pK->nParsedChnl; ) {//k++
		for (int x = 0; (x < nTc) && (k < pK->nParsedChnl); x++, k++) { //assuming the last 3 channels are acceleartion;
			const double gain = m_uaElectrodeGain[x];
			const uint32 base = pow(2, 23) - 1.0;
			const double scale = 4.5 / gain / base;

			nV = (int)pK->buffer[k];
			const double sampleValue = nV* scale;
			ppChl[x]->addData1(nDp, nV); 
 		}

		nDp++;
		m_pMDTrial->m_nAcqInputPt++;//one set is done;k += nTc;
		if ((nDp >= nSmpMax) || (m_pMDTrial->m_nAcqInputPt >= nSmpMax)) {
			nDp = 0;//re-start;
			m_pMDTrial->m_nAcqInputPt = 0;
			m_pMDTrial->m_uAcqRepeat++;
		}
 	}
	pK->nParsedChnl = 0;

	if (m_nParsPkg2Chnl < 18446744073709551615) {
		m_nParsPkg2Chnl++;
	}

	return true;

	//double uvpercount, maxcount, pbufferuv;
	//int nV = 0;
	//maxcount = (float)((1 << 23) - 1);
	//for (int k = 0; k < pK->nParsedChnl;) {//k++
	//	for (int x = 0; (x < nTc) && (k < pK->nParsedChnl); x++, k++) { //assuming the last 3 channels are acceleartion;
	//		//uvpercount = (float)(out_ports[x].out_max) / maxcount;
	//		nV = (int)pK->buffer[k];// PACKET.buffer is unsigned int, but our values are signed.
	//		ppChl[x]->addData1(nDp, nV);// *uvpercount);
	//		//pass_values(x, pbufferuv);
	//		// if (x == 1)	write_logfile("uvpc %f, pbuf %d, pbufuv %f\n", uvpercount, pbuffer, pbufferuv);
	//	}

	//	nDp++;
	//	m_pMDTrial->m_nAcqInputPt++;//one set is done;k += nTc;
	//	if ((nDp >= nSmpMax) || (m_pMDTrial->m_nAcqInputPt >= nSmpMax)) {
	//		nDp = 0;//re-start;
	//		m_pMDTrial->m_nAcqInputPt = 0;
	//		m_pMDTrial->m_uAcqRepeat++;
	//	}
	//}
 
}

int CExgDriverBciOpen06Record::s2PassPkg2ChnlOpenBci()
{
 //	int channelsInPacket = 0;
	//int nTc = 0;
	//assert(m_pDeviceBci);
	//switch (m_pDeviceBci->m_uDeviceType) {
	//	case HDWR_COM_OPENBCI_CYTON:
	//		channelsInPacket = 8;
	//		nTc = (8 + 3); //8 EEG channel, and 3 acceleration channel;
	//		break;
	//	case HDWR_COM_OPENBCI_DAISY:
	//		channelsInPacket = 16;
	//		nTc = (16 + 3); //8 EEG channel, and 3 acceleration channel;
	//		break;
	//	default:
	//		assert(false);
	//		return false;
	//}

	int nChnl = m_pMDTrial->getTotalChannel();
	__int64 nSmpMax = m_pMDTrial->getTotalSample();
	CMeAcgChannelxj** ppChl = m_pMDTrial->getAllChannelPt(); assert(ppChl);
	if (m_pMDTrial->m_nAcqInputPt >= nSmpMax){
		m_pMDTrial->m_nAcqInputPt = 0;//re-start;
 	}
	__int64 nDp = m_pMDTrial->m_nAcqInputPt;

	switch (m_pDeviceBci->m_uDeviceType) {// if (m_pkgdata.nTotalValue < 2 * m_pkgReceivedRaw.nTotalValue) dataPacket.values.length < 2 * rawReceivedDataPacket.values.length) {
		case HDWR_COM_OPENBCI_CYTON://this is an 8 channel board, so simply copy the data
			{
				assert(nChnl == (8+3));
				int c = 0;
				for (int v = 0; v < m_pkgReceivedRaw.nTotalValue; v++, c++) {
					const double gain = m_uaElectrodeGain[v];
					const uint32 base = pow(2, 23) - 1.0;
					const double scale = 4.5 / gain / base;

					ppChl[c]->addData1(nDp, m_pkgReceivedRaw.values[v] * scale);
				}

				//Accelerometer Scale Factor = 0.00125 = 0.002 / 2 ^ 4 (assume 4Gs, so 2mG per digit)
				for (int a = 0; a < m_pkgReceivedRaw.nTotalAuxValue; a++, c++) {
					ppChl[c]->addData1(nDp, m_pkgReceivedRaw.auxValues[a] * 0.00125);
				}
			}
			break;
		case HDWR_COM_OPENBCI_DAISY:

			{
				assert(nChnl == (2*8 + 3));

				//this is 16-channels, so copy the raw data into the correct channels of the new data
				int offsetInd_values = 0;  //this is correct assuming we just recevied a  "board" packet (ie, channels 1-8)
				if (m_pkgReceivedRaw.sampleIndex % 2 == 0) { // even data packets are from the daisy board
					offsetInd_values = m_pkgReceivedRaw.nTotalValue;// .values.length;  //start copying to the 8th slot
				}
				int c = 0;
				for (int v = offsetInd_values; v < m_pkgReceivedRaw.nTotalValue; v++, c++) {
					const double gain = m_uaElectrodeGain[v];
					const uint32 base = pow(2, 23) - 1.0;
					const double scale = 4.5 / gain / base;

					ppChl[c]->addData1(nDp, m_pkgReceivedRaw.values[v] * scale);
				}

				//Accelerometer Scale Factor = 0.00125 = 0.002 / 2 ^ 4 (assume 4Gs, so 2mG per digit)
				for (int a = 0; a < m_pkgReceivedRaw.nTotalAuxValue; a++, c++) {
					ppChl[c]->addData1(nDp, m_pkgReceivedRaw.auxValues[a] * 0.00125);
				}
			}
			break;
		default:
			assert(false);
			return false;
	}

	m_pMDTrial->m_nAcqInputPt++;//one set is done;k += nTc;
	if ((nDp >= nSmpMax) || (m_pMDTrial->m_nAcqInputPt >= nSmpMax)) {
		nDp = 0;//re-start;
		m_pMDTrial->m_nAcqInputPt = 0;
		m_pMDTrial->m_uAcqRepeat++;
	}
 
	if (m_nParsPkg2Chnl < 18446744073709551615) {
		m_nParsPkg2Chnl++;
	}

	return true;
 
}

int CExgDriverBciOpen06Record::s1ReadStreamPacket8C3Aprocess(OpenBciCyton8c3aPacket* pKg)
{
	assert(pKg);
	int nChnl = m_pMDTrial->getTotalChannel(); 
	__int64 nSmpMax = m_pMDTrial->getTotalSample();
	CMeAcgChannelxj** ppChl = m_pMDTrial->getAllChannelPt(); assert(ppChl);
	if (m_pMDTrial->m_nAcqInputPt >= nSmpMax) {
		m_pMDTrial->m_nAcqInputPt = 0;//re-start;
	}


	// get current packet index and check for lost packets
	//TRACE("test frame:%d \n", pKg->mSampleNumber);
	//TRACE("OpenBci pkg frame:%c  %d  %u\n", pKg->mSampleNumber, pKg->mSampleNumber, pKg->mSampleNumber);
	const uint32 currentPacketIndex = (uint32)pKg->GetSampleNumber();//0-255
	const uint32 expectedPacketIndex = (m_uLastPacketIndex + 1) % 256;
	if (currentPacketIndex != expectedPacketIndex) {

		// we lost packets -> calculate how many (remember: index is modulo 256!)
		uint32 numLostPackets = 0;
		if (currentPacketIndex > expectedPacketIndex) {
			numLostPackets = currentPacketIndex - expectedPacketIndex;
		} else {
			numLostPackets = (currentPacketIndex + 256) - expectedPacketIndex;
		}

		//LogDetailedInfo("CExgDriverBciOpen06Record: missing %i packets (index is %i, should be %i)", numLostPackets, currentPacketIndex, expectedPacketIndex);
		// TODO: First two packets contains obsolete data. This causes an exception at this point. Has to be handled
		// add zero values to compensate for lost samples
		/*for (uint32 i=0; i<m_pDeviceBci->GetNumElectrodes(); ++i)
		m_pDeviceBci->GetSensor(i)->HandleLostSamples(numLostPackets);*/

	}
	m_uLastPacketIndex = currentPacketIndex;


	// read out streampacket and feed raw samples into sensor channels
	__int64 nDp = m_pMDTrial->m_nAcqInputPt;

	uint32 i = 0;
	const uint32 numElectrodes = 8;
	if (m_bUseOpenBciEegScaleDefault) {
		double dScale = 0.022351744; // (Volts/count) = 4.5 Volts / 24gain / (2^23 - 1)bits;volts =>microvolts (1000x1000)
		if (m_pDeviceBci->m_uDeviceType == HDWR_COM_OPENBCI_DAISY) {
			uint32 sensorIndexOffset = (currentPacketIndex % 2 == 0) ? numElectrodes : 0;////odd number->Board ADS1299, even number->Daisy ADS1299 

			for (i = 0; i < numElectrodes; ++i) {
				ppChl[i + sensorIndexOffset]->addData1(nDp, pKg->mSensors[i].GetValue() * dScale);//m_pDeviceBci->m_aEegChnl [i + sensorIndexOffset]  AddQueuedSample((double)sampleValue);
			}

			//each package just has half EEG (8), the accelerometers data have two, so average them;
			if ((currentPacketIndex % 2 == 0) && (m_bFirstSample4Record)) {
				m_dAccLft4FillEmpty += pKg->mAcceleration[0].GetValue()*0.00125;
				m_dAccUp4FillEmpty += pKg->mAcceleration[1].GetValue()*0.00125;
				m_dAccFwd4FillEmpty += pKg->mAcceleration[2].GetValue()*0.00125;
				m_dAccLft4FillEmpty /= 2.0;
				m_dAccUp4FillEmpty /= 2.0;
				m_dAccFwd4FillEmpty /= 2.0;
				// set values for acceleration
				ppChl[i]->addData1(nDp, m_dAccLft4FillEmpty); i++;//m_pDeviceBci->m_aAclChnlLft->addV(mAccValueLeft);//GetAccForwardSensor()->AddQueuedSample((double)mAccValueForward);
				ppChl[i]->addData1(nDp, m_dAccUp4FillEmpty); i++;//m_pDeviceBci->m_aAclChnlUp->addV();//GetAccUpSensor()->AddQueuedSample((double)mAccValueUp);
				ppChl[i]->addData1(nDp, m_dAccFwd4FillEmpty); i++;////m_pDeviceBci->m_aAclChnlFwd->addV(mAccValueForward);// GetAccLeftSensor()->AddQueuedSample((double)mAccValueLeft);
			} else {
				m_dAccLft4FillEmpty = pKg->mAcceleration[0].GetValue()*0.00125;
				m_dAccUp4FillEmpty = pKg->mAcceleration[1].GetValue()*0.00125;
				m_dAccFwd4FillEmpty = pKg->mAcceleration[2].GetValue()*0.00125;
				m_bFirstSample4Record = true;
			}
		} else {
			for (i = 0; i < numElectrodes; ++i) {
				ppChl[i]->addData1(nDp, pKg->mSensors[i].GetValue() * dScale);//m_pDeviceBci->m_aEegChnl[i]->addV(sampleValue);// AddQueuedSample((double)sampleValue);
			}

			m_dAccLft4FillEmpty = pKg->mAcceleration[0].GetValue()*0.00125;
			m_dAccUp4FillEmpty = pKg->mAcceleration[1].GetValue()*0.00125;
			m_dAccFwd4FillEmpty = pKg->mAcceleration[2].GetValue()*0.00125;

			// set values for acceleration
			ppChl[i]->addData1(nDp, m_dAccLft4FillEmpty); i++;//m_pDeviceBci->m_aAclChnlLft->addV(mAccValueLeft);//GetAccForwardSensor()->AddQueuedSample((double)mAccValueForward);
			ppChl[i]->addData1(nDp, m_dAccUp4FillEmpty); i++;//m_pDeviceBci->m_aAclChnlUp->addV();//GetAccUpSensor()->AddQueuedSample((double)mAccValueUp);
			ppChl[i]->addData1(nDp, m_dAccFwd4FillEmpty); i++;////m_pDeviceBci->m_aAclChnlFwd->addV(mAccValueForward);// GetAccLeftSensor()->AddQueuedSample((double)mAccValueLeft);

		}
		//Accelerometer Scale Factor = 0.00125 = 0.002 / 2 ^ 4 (assume 4Gs, so 2mG per digit)


	} else {
 		// if this is a openbci + daisy device the 16 channels come in two successive packets (effective samplerate is halfed)
		uint32 base = pow(2, 23) - 1.0;
		if (m_pDeviceBci->m_uDeviceType == HDWR_COM_OPENBCI_DAISY) {
			const uint32 numElectrodes = 8;
			// first or second half? (offset is either 0 (main board packets) or 7 (daisy packets)
			const bool isFromDaisy = (currentPacketIndex % 2 == 0) ? true : false;
			const uint32 sensorIndexOffset = (isFromDaisy ? numElectrodes : 0);
			for (i = 0; i < numElectrodes; ++i) {
				double gain = m_uaElectrodeGain[i];
				double scale = 4.5 / gain / base;

				double sampleValue = pKg->mSensors[i].GetValue() * scale;
				ppChl[i + sensorIndexOffset]->addData1(nDp, sampleValue);//m_pDeviceBci->m_aEegChnl [i + sensorIndexOffset]  AddQueuedSample((double)sampleValue);
			}

			//each package just has half EEG (8), the accelerometers data have two, so average them;

			//double scaleFactor = 0.000117647 == 1.0/8500 const uint32 scaleFactor = 8500;
 			if ((currentPacketIndex % 2 == 0) && (m_bFirstSample4Record)) {
				m_dAccLft4FillEmpty += pKg->mAcceleration[0].GetValue() * 000117647;
				m_dAccUp4FillEmpty += pKg->mAcceleration[1].GetValue() * 000117647;
				m_dAccFwd4FillEmpty += pKg->mAcceleration[2].GetValue() * 000117647;
				m_dAccLft4FillEmpty /= 2.0;
				m_dAccUp4FillEmpty /= 2.0;
				m_dAccFwd4FillEmpty /= 2.0;
				// set values for acceleration
				ppChl[i]->addData1(nDp, m_dAccLft4FillEmpty); i++;//m_pDeviceBci->m_aAclChnlLft->addV(mAccValueLeft);//GetAccForwardSensor()->AddQueuedSample((double)mAccValueForward);
				ppChl[i]->addData1(nDp, m_dAccUp4FillEmpty); i++;//m_pDeviceBci->m_aAclChnlUp->addV();//GetAccUpSensor()->AddQueuedSample((double)mAccValueUp);
				ppChl[i]->addData1(nDp, m_dAccFwd4FillEmpty); i++;////m_pDeviceBci->m_aAclChnlFwd->addV(mAccValueForward);// GetAccLeftSensor()->AddQueuedSample((double)mAccValueLeft);
			} else {
				m_dAccLft4FillEmpty = pKg->mAcceleration[0].GetValue() * 000117647;
				m_dAccUp4FillEmpty = pKg->mAcceleration[1].GetValue() * 000117647;
				m_dAccFwd4FillEmpty = pKg->mAcceleration[2].GetValue() * 000117647;
				m_bFirstSample4Record = true;
			}
		} else {
			// 8 channel device (and maybe ganglion)
			const uint32 numElectrodes = 8;
			for (i = 0; i < numElectrodes; ++i) {
				double gain = m_uaElectrodeGain[i];
				double scale = 4.5 / gain / base;

				double sampleValue = pKg->mSensors[i].GetValue() * scale;
				ppChl[i]->addData1(nDp, sampleValue);//m_pDeviceBci->m_aEegChnl[i]->addV(sampleValue);// AddQueuedSample((double)sampleValue);
			}
			// read out acceleration streampacket and feed them into the sensor channels
			OpenBCIStreamAccData* accSensor = pKg->mAcceleration;
			m_dAccLft4FillEmpty = accSensor[0].GetValue() * 000117647;
			m_dAccUp4FillEmpty = accSensor[1].GetValue() * 000117647;
			m_dAccFwd4FillEmpty = accSensor[2].GetValue()*000117647;
 			// set values for acceleration
			ppChl[i]->addData1(nDp, m_dAccLft4FillEmpty); i++;//m_pDeviceBci->m_aAclChnlLft->addV(mAccValueLeft);//GetAccForwardSensor()->AddQueuedSample((double)mAccValueForward);
			ppChl[i]->addData1(nDp, m_dAccUp4FillEmpty); i++;//m_pDeviceBci->m_aAclChnlUp->addV();//GetAccUpSensor()->AddQueuedSample((double)mAccValueUp);
			ppChl[i]->addData1(nDp, m_dAccFwd4FillEmpty); i++;////m_pDeviceBci->m_aAclChnlFwd->addV(mAccValueForward);// GetAccLeftSensor()->AddQueuedSample((double)mAccValueLeft);
 		}

	}


	return true;


}

int CExgDriverBciOpen06Record::s1ReadStreamPacket8CxAprocess(OpenBciCyton8c3aPacket* pKg)
{
	assert(pKg);
	int nChnl = m_pMDTrial->getTotalChannel(); 
	__int64 nSmpMax = m_pMDTrial->getTotalSample();
	CMeAcgChannelxj** ppChl = m_pMDTrial->getAllChannelPt(); assert(ppChl);
	if (m_pMDTrial->m_nAcqInputPt >= nSmpMax) {
		m_pMDTrial->m_nAcqInputPt = 0;//re-start;
	}


	// get current packet index and check for lost packets
	//TRACE("test frame:%d \n", pKg->mSampleNumber);
	const uint32 currentPacketIndex = (uint32)pKg->GetSampleNumber();//0-255
	const uint32 expectedPacketIndex = (m_uLastPacketIndex + 1) % 256;
	if (currentPacketIndex != expectedPacketIndex) {

		// we lost packets -> calculate how many (remember: index is modulo 256!)
		uint32 numLostPackets = 0;
		if (currentPacketIndex > expectedPacketIndex) {
			numLostPackets = currentPacketIndex - expectedPacketIndex;
		} else {
			numLostPackets = (currentPacketIndex + 256) - expectedPacketIndex;
		}

		//LogDetailedInfo("CExgDriverBciOpen06Record: missing %i packets (index is %i, should be %i)", numLostPackets, currentPacketIndex, expectedPacketIndex);
		// TODO: First two packets contains obsolete data. This causes an exception at this point. Has to be handled
		// add zero values to compensate for lost samples
		/*for (uint32 i=0; i<m_pDeviceBci->GetNumElectrodes(); ++i)
		m_pDeviceBci->GetSensor(i)->HandleLostSamples(numLostPackets);*/

	}
	m_uLastPacketIndex = currentPacketIndex;


	// read out streampacket and feed raw samples into sensor channels
	//TRACE("OpenBci pkg frame:%c  %d  %u\n", pKg->mSampleNumber, pKg->mSampleNumber, pKg->mSampleNumber);
	__int64 nDp = m_pMDTrial->m_nAcqInputPt;
	//OpenBCIStreamEEGData* sensors = pKg->mSensors;
	uint32 i = 0;
	if (m_bUseOpenBciEegScaleDefault) {
		double dScale = 0.022351744; // (Volts/count) = 4.5 Volts / 24gain / (2^23 - 1)bits;volts =>microvolts (1000x1000)
		if (m_pDeviceBci->m_uDeviceType == HDWR_COM_OPENBCI_DAISY) {
			const uint32 numElectrodes = 8;
			// first or second half? (offset is either 0 (main board packets) or 7 (daisy packets)
			const bool isFromDaisy = (currentPacketIndex % 2 == 0) ? true : false;
			const uint32 sensorIndexOffset = (isFromDaisy ? numElectrodes : 0);
			for (i = 0; i < numElectrodes; ++i) {
				ppChl[i + sensorIndexOffset]->addData1(nDp, pKg->mSensors[i].GetValue() * dScale);//m_pDeviceBci->m_aEegChnl [i + sensorIndexOffset]  AddQueuedSample((double)sampleValue);
			}
		} else {
			// 8 channel device (and maybe ganglion)
			const uint32 numElectrodes = 8;
			for (i = 0; i < numElectrodes; ++i) {
				ppChl[i]->addData1(nDp, pKg->mSensors[i].GetValue() * dScale);//m_pDeviceBci->m_aEegChnl[i]->addV(sampleValue);// AddQueuedSample((double)sampleValue);
			}
		}
		//Accelerometer Scale Factor = 0.00125 = 0.002 / 2 ^ 4 (assume 4Gs, so 2mG per digit)
 
		// set values for acceleration
		ppChl[i]->addData1(nDp, m_dAccLft4FillEmpty); i++;//m_pDeviceBci->m_aAclChnlLft->addV(mAccValueLeft);//GetAccForwardSensor()->AddQueuedSample((double)mAccValueForward);
		ppChl[i]->addData1(nDp, m_dAccUp4FillEmpty); i++;//m_pDeviceBci->m_aAclChnlUp->addV();//GetAccUpSensor()->AddQueuedSample((double)mAccValueUp);
		ppChl[i]->addData1(nDp, m_dAccFwd4FillEmpty); i++;////m_pDeviceBci->m_aAclChnlFwd->addV(mAccValueForward);// GetAccLeftSensor()->AddQueuedSample((double)mAccValueLeft);

	} else {
 		// if this is a openbci + daisy device the 16 channels come in two successive packets (effective samplerate is halfed)
		uint32 base = pow(2, 23) - 1.0;
		if (m_pDeviceBci->m_uDeviceType == HDWR_COM_OPENBCI_DAISY) {
			const uint32 numElectrodes = 8;
			// first or second half? (offset is either 0 (main board packets) or 7 (daisy packets)
			const bool isFromDaisy = (currentPacketIndex % 2 == 0) ? true : false;
			const uint32 sensorIndexOffset = (isFromDaisy ? numElectrodes : 0);
			for (i = 0; i < numElectrodes; ++i) {
				double gain = m_uaElectrodeGain[i];
				double scale = 4.5 / gain / base;

				double sampleValue = pKg->mSensors[i].GetValue() * scale;
				ppChl[i + sensorIndexOffset]->addData1(nDp, sampleValue);//m_pDeviceBci->m_aEegChnl [i + sensorIndexOffset]  AddQueuedSample((double)sampleValue);
			}
		} else {
			// 8 channel device (and maybe ganglion)
			const uint32 numElectrodes = 8;
			for (i = 0; i < numElectrodes; ++i) {
				double gain = m_uaElectrodeGain[i];
				double scale = 4.5 / gain / base;

				double sampleValue = pKg->mSensors[i].GetValue() * scale;
				ppChl[i]->addData1(nDp, sampleValue);//m_pDeviceBci->m_aEegChnl[i]->addV(sampleValue);// AddQueuedSample((double)sampleValue);
			}
		}

		// read out acceleration streampacket and feed them into the sensor channels
 		// set values for acceleration
		ppChl[i]->addData1(nDp, m_dAccLft4FillEmpty); i++;//m_pDeviceBci->m_aAclChnlLft->addV(mAccValueLeft);//GetAccForwardSensor()->AddQueuedSample((double)mAccValueForward);
		ppChl[i]->addData1(nDp, m_dAccUp4FillEmpty); i++;//m_pDeviceBci->m_aAclChnlUp->addV();//GetAccUpSensor()->AddQueuedSample((double)mAccValueUp);
		ppChl[i]->addData1(nDp, m_dAccFwd4FillEmpty); i++;////m_pDeviceBci->m_aAclChnlFwd->addV(mAccValueForward);// GetAccLeftSensor()->AddQueuedSample((double)mAccValueLeft);
 
	}


	return true;

	//if (accValueLeftDelta != 0)
	//	mAccValueLeft = accValueLeftDelta;

	//if (accValueUpDelta != 0)
	//	mAccValueUp = accValueUpDelta;

	//if (accValueForwardDelta != 0)
	//	mAccValueForward = accValueForwardDelta;

}

//// read one stream packet from serial port into data struct
//bool CExgDriverBciOpen06Record::s1ReadStreamPacket(OpenBciCyton8c3aPacket* &pKg)
//{
//	return false;
//	////check;
//	//ASSERT(m_pMegData);
//	//ASSERT(m_pMDTrial);
//	//double dSr = m_pMegData->getSampleRate();
//	//int nChnl = m_pMDTrial->getTotalChannel();
//	//__int64 nSmpMax = m_pMDTrial->getTotalSample();
//	//CMeAcgChannelxj** ppChl = m_pMDTrial->getAllChannelPt(); assert(ppChl);
//
//	//m_pMDTrial->m_nAcqPrcsPt = 0;
//	//m_pMDTrial->m_nAcqDrawPt = 0;
//
//	//m_pMDTrial->m_uAcqRepeat = 0;
//	//m_pMDTrial->m_nAcqInputPt = 0;
//	////mNumPackets = 0;
//	//int channelsInPacket = 0;
//	//assert(m_pDeviceBci);
//	//switch (m_pDeviceBci->m_uDeviceType) {
//	//	case HDWR_COM_OPENBCI_CYTON:
//	//		channelsInPacket = 8;
//	//		assert((8 + 3) == nChnl); //8 EEG channel, and 3 acceleration channel;
//	//		break;
//	//	case HDWR_COM_OPENBCI_DAISY:
//	//		channelsInPacket = 16;
//	//		assert((16 + 3) == nChnl);
//	//		break;
//	//	default:
//	//		assert(false);
//	//		return false;
//	//}
//
//	////check
//	////// check if the buffer has enough bytes are present to read the rest
//	//////const uint32 packetSize = sizeof(data);
//	////// FIXME: Why is sizeof(data) = 4 bytes? This doesn't make any sense
//	//OpenBciCyton8c3aPacket data;
//	//const uint32 packetSize = sizeof(data.mHeader) + sizeof(data.mSampleNumber) +
//	//	sizeof(data.mSensors) + sizeof(data.mAcceleration) +
//	//	sizeof(data.mFooter);
//
//	//SecureZeroMemory(m_ucBuf, sizeof(m_ucBuf));
//	//SecureZeroMemory(&m_PACKET, sizeof(m_PACKET));// .readstate = 0;
//	//m_PACKET.readstate = 0;
//	//m_nBufPos4Read = 0;
//	//m_nParsPkg2Chnl = 0;
//
//	//assert(m_pCom2openBci);
//	//if (!m_pCom2openBci->clearBuf()) return false;// clear();
//	//if (!m_pCom2openBci->purgeAll()) return false;
//	//if (0 == m_pCom2openBci->writeCmdUc1('b')) {// if (1 != m_pCom2openBci->writeCmdC("b", 1)) //writeCmdC("b", 1);
//	//	m_pCom2openBci->traceComErr();
//	//	return false;
//	//}
//
//
//	//// no data -> return (probably does not happen?)
//	//if (0 == m_pCom2openBci->getNumBytes4read()) //GetNumBytesAvailable() == 0)
//	//	return false;
//	////1. check and read data;
//	//int nExpect = m_pCom2openBci->getNumBytes4read();
//	//if ((m_nBufPos4Read + nExpect) >= READBUFSZ_OPENBCI) {
//	//	m_nBufPos4Read = 0; //assumed to have a large buffer, which is much bigger than each read size;
//	//}
//	//int nRead = m_pCom2openBci->readEegWait(m_ucBuf, m_nBufPos4Read, READBUFSZ_OPENBCI);// ReadComPort(comdev, buffer, inpos, COMREADERBUFLEN);
//	//unsigned char* pNewDataB = m_ucBuf + m_nBufPos4Read;
//
//	////2. Processing the data;
//	//double maxcount = (double)((1 << 23) - 1);
//	//for (int i = 0; i < nRead; i++) {
//	//	s3ParseByteOpenBci(&m_PACKET, pNewDataB[i], channelsInPacket);
//	//}
//	//m_nBufPos4Read += nRead;
//
//	//m_nParsPkg2Chnl += nRead;
//
//	//// check if first byte is a stream packet header char
//	//const unsigned char ucHead = 0xA0;
//	//const unsigned char ucFoot =  0xC0;
// //	unsigned char unReadHead = 0;
// //
//	//if (!m_pCom2openBci->readSynEeg1Char(unReadHead, true)) return false; // readSyn1Char(header, true);// GetChar(&header);
//	//if (ucHead != unReadHead) {
//	//	// first byte is not the header of a stream packet 
//
//	//	// if we received an 's', the openbci was disconnected
//	//	if (ucHead == 's' && m_pDeviceBci->IsStreaming() == true) {
//	//		//Disconnect();
//	//		return false;
//	//	} else {
//
//	//		// forward until header char is found
//	//		while ((m_pCom2openBci->getNumBytes4read() > 0)
//	//			   && (ucHead != unReadHead)) {
//
//	//			if(!m_pCom2openBci->readSynEeg1Char(unReadHead, true)) return false;
//	//			//m_pCom2openBci->readSyn1Char(header, true);// GetChar(&header);
//	//			TRACE("OpenBCI: dropped rx byte %c \n", unReadHead);
//	//		}
//
//	//		// put back header char (if any)
//	//		if (ucHead != unReadHead){//header == OpenBciCyton8c3aPacket::GetProtocolHeader()) {
//	//			m_pCom2openBci->unGetChar(ucHead);// UngetChar(header);
//	//		} else {
//	//			return false;
//	//		}
//	//	}
//	//} else {
//	//	m_pCom2openBci->unGetChar(ucHead);//UngetChar(header);
//	//}
//
//	//// check if the buffer has enough bytes are present to read the rest
//	////const uint32 packetSize = sizeof(data);
//	//// FIXME: Why is sizeof(data) = 4 bytes? This doesn't make any sense
//	//const uint32 packetSize = sizeof(data->mHeader) + sizeof(data->mSampleNumber) +
//	//	sizeof(data->mSensors) + sizeof(data->mAcceleration) +
//	//	sizeof(data->mFooter);
//
//	//if (m_pCom2openBci->getNumBytes4read() < packetSize)
//	//	return false;
//
//	//// try to read the stream packet
//	//DWORD nRead = m_pCom2openBci->readEegWait((unsigned char*)data,0, packetSize);// readSynChar((char*)data, packetSize, nRead, false);
//
//	//ASSERT(nRead == packetSize);
//
//	//return true;
//
//	// debug : print received data bytes as hex to console
//	//CStringA tmp;
//	//unsigned char* bdata = reinterpret_cast<unsigned char*>(data);
//	//for (uint32 i = 0; i<nRead; i++) {
//	//	TRACE("%x ", (int)bdata[i]);
//	//	//tmp.Format("%x ",(int)bdata[i]);
//	//	//OutputDebugStringA(tmp.AsChar());
//	//}
//	//TRACE(" \n");
//
//}

int CExgDriverBciOpen06Record::s1ReadStream()
{
	//check;
	ASSERT(m_pMegData);
	ASSERT(m_pMDTrial);
	int nChnl = m_pMDTrial->getTotalChannel();
	__int64 nSmpMax = m_pMDTrial->getTotalSample();
	CMeAcgChannelxj** ppChl = m_pMDTrial->getAllChannelPt(); assert(ppChl);

	m_pMDTrial->m_nAcqPrcsPt = 0;
	m_pMDTrial->m_nAcqDrawPt = 0;

	m_pMDTrial->m_uAcqRepeat = 0;
	m_pMDTrial->m_nAcqInputPt = 0;

	int channelsInPacket = 0;
	int n8c3aPkgSzByte = 0;
	assert(m_pDeviceBci);
	switch (m_pDeviceBci->m_uDeviceType) {
		case HDWR_COM_OPENBCI_CYTON:
			channelsInPacket = 8;
			n8c3aPkgSzByte = 33;
			assert((8 + 3) == nChnl); //8 EEG channel, and 3 acceleration channel;
			break;
		case HDWR_COM_OPENBCI_DAISY:
			channelsInPacket = 16;
			n8c3aPkgSzByte = 33;
			assert((16 + 3) == nChnl);
			break;
		default:
			assert(false);
			return false;
	}


	m_bStopReadData = false;

	m_dAccLft4FillEmpty = 0;
	m_dAccUp4FillEmpty = 0;
	m_dAccFwd4FillEmpty = 0;

	m_nBufPos4Read = 0;
	m_nBufPos4Parse = 0;
	m_nParsPkg2Chnl = 0;

	//clear buffers before sending / receiving the very first command
	assert(m_pCom2openBci);
	if (!m_pCom2openBci->clearBuf()) return false;// clear();
	if (!m_pCom2openBci->purgeAll()) return false;

	if (0 == m_pCom2openBci->writeCmdUc1('b', OPENBCI_CMD_TIMEMAX)) {// if (1 != m_pCom2openBci->writeCmdC("b", 1)) //writeCmdC("b", 1);
		m_pCom2openBci->traceComErr();
		return false;
	}
	//try to read stream packets
	//const unsigned char ucHead = 0xA0;
	//const unsigned char ucFoot = 0xC0;
	//const unsigned char ucStop =  's';
	amPostMessage(WMU_MEACQ_MONIT_NEWDATA, 0, 0);
	OpenBciCyton8c3aPacket* pKg = NULL;
	do {

		//1. check and read data;
		int nExpect = m_pCom2openBci->getNumBytes4read();
		if ((m_nBufPos4Read + nExpect) >= READBUFSZ_OPENBCI) {//assumed to have a large buffer, which is much bigger than each read size;
			int residue = m_nBufPos4Read - m_nBufPos4Parse; ASSERT(residue <= n8c3aPkgSzByte);
			for (int i = 0; i < residue; i++) { //take care of the corner;
				m_ucBuf[i] = m_ucBuf[m_nBufPos4Parse + i];
			}
			m_nBufPos4Parse = m_nBufPos4Read = residue;
			TRACE("repeat buffer \n");
		}
		DWORD nRead = m_pCom2openBci->readEegWait(m_ucBuf, m_nBufPos4Read, READBUFSZ_OPENBCI, OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);// ReadComPort(comdev, buffer, inpos, COMREADERBUFLEN);
		pKg = NULL;
		//pEonly = NULL;

		//2. Processing the data;
		if (nRead < 0) nRead = 0;

		m_nBufPos4Read += nRead;

		int nWait4ParseSz = m_nBufPos4Read - m_nBufPos4Parse;
		do {
			//2.1 check header and footer;
 			nWait4ParseSz = m_nBufPos4Read - m_nBufPos4Parse;
			if (nWait4ParseSz >= n8c3aPkgSzByte) {//find the header;
				unsigned char *pData = (m_ucBuf + m_nBufPos4Parse);
				for (int i = 0; i < nWait4ParseSz; i++) {
					if ((BGN_BYTE == pData[i]) && (END_BYTE_MIN == pData[i + OPENBCI_DATAPKGSZ_33BYTES-1])) { //find header and set pointer for parsing data;
						m_nBufPos4Parse += i;
						pKg = (OpenBciCyton8c3aPacket*)(&pData[i]);// (m_ucBuf + m_nBufPos4Parse);
						break;
					} else if ((END_BYTE_MAX & 0xF0) == (pData[i] & 0xF0)) {//ucFoot
						int nJunkHead = ((m_nBufPos4Parse + i) - n8c3aPkgSzByte);
						if (nJunkHead >= 0) {
							//TRACE("OpenBCI read junk: header <-----footer?: %x --> %x \n", m_ucBuf[nJunkHead], pData[i]);
						} else {
							//TRACE("OpenBci footer: %x \n", pData[i]);
						}

					} else if ('s' == pData[i]) {
						//TRACE("Read 's' indicates stop!? \n");
						//m_bStopReadData = true;
					} else {
						//TRACE("OpenBCI read unknown: %c   %x \n", pData[i], pData[i]);
					}
				}

				if (!pKg) {//trying to parse all, not find
					m_nBufPos4Parse += nWait4ParseSz;
					nWait4ParseSz = 0;
				} else { //find in the middle
					nWait4ParseSz = m_nBufPos4Read - m_nBufPos4Parse;//updated
				}
			} else if (nWait4ParseSz < 0) {
				//TRACE("Wait for parse < 0, reset !! \n");
				m_nBufPos4Parse = m_nBufPos4Read;
			}

			//2.2 process found package
			if ((pKg) && (nWait4ParseSz >= n8c3aPkgSzByte)) { //has at least one package?!
				int nParseOk = false;
				if (true == pKg->Verify()) {
					if (s1ReadStreamPacket8C3Aprocess(pKg)) {
						m_pMDTrial->m_nAcqInputPt++;
						m_nParsPkg2Chnl++;

						if (m_pMDTrial->m_nAcqInputPt >= nSmpMax) { //((m_uNumPackets >= nSmpMax) ||)
							//m_uNumPackets = 0;//re-start;
							m_pMDTrial->m_nAcqInputPt = 0;
							m_pMDTrial->m_uAcqRepeat++;
						}
					}
					//postMessage(WMU_MEACQ_MONIT_NEWDATA);
					m_nBufPos4Parse += n8c3aPkgSzByte;
					nParseOk = true;
				} else  if (pKg->VerifyFcx()) {//Byte 33: 0xCX where X is 0-F in hex
					if (s1ReadStreamPacket8CxAprocess(pKg)) {
						m_pMDTrial->m_nAcqInputPt++;
						m_nParsPkg2Chnl++;

						if (m_pMDTrial->m_nAcqInputPt >= nSmpMax) { //((m_uNumPackets >= nSmpMax) ||)
							//m_uNumPackets = 0;//re-start;
							m_pMDTrial->m_nAcqInputPt = 0;
							m_pMDTrial->m_uAcqRepeat++;
						}
					}
					m_nBufPos4Parse += n8c3aPkgSzByte;
					nParseOk = true;
					TRACE("Footer is 0xCx: %d \n", pKg->mFooter);
				}

				if (nParseOk) {
					//TRACE("Parse ok:%I64d \n", m_nParsPkg2Chnl);
				} else {//move forward;
					m_nBufPos4Parse++;
				}
			}

		} while (nWait4ParseSz >= n8c3aPkgSzByte);

	} while (!m_bStopReadData);

 
	if (!m_pCom2openBci->clearBufWrite()) {
		TRACE("Clean write buffer error:%d \n", GetLastError());
	}

	if (0 == m_pCom2openBci->writeCmdUc1('s', OPENBCI_CMD_TIMEMAX)) {// if (1 != m_pCom2openBci->writeCmdC("b", 1)) //writeCmdC("b", 1);
		m_pCom2openBci->traceComErr();
		//return false;
	}
	//amPostMessage(WMU_MEACQ_END,0,0);

	return true;


			//if (m_pDlgParent) {
			//	m_pDlgParent->PostMessage(, 0, 0); //SendMessage
			//}
			//TRACE("Read %i stream packets", mNumPackets);
	//CString str = m_pCom2openBci->readWaitAll2StrA();
	//TRACE(str + "\n");
	//if (nRead > 0) {

	//	//2.1 check header and footer;
	//	m_nBufPos4Read += nRead;
	//	int nWait4ParseSz = m_nBufPos4Read - m_nBufPos4Parse;
	//	if (nWait4ParseSz >= n8c3aPkgSzByte) {//find the header;
	//		unsigned char *pData = (m_ucBuf + m_nBufPos4Parse);
	//		for (int i = 0; i < nWait4ParseSz; i++) {
	//			if (ucHead == pData[i]) { //find header and set pointer for parsing data;
	//				m_nBufPos4Parse += i;
	//				pKg = (OpenBciCyton8c3aPacket*)(m_ucBuf + m_nBufPos4Parse);
	//				break;
	//			} else if (ucStop == pData[i]) {
	//				TRACE("Read 's' indicates stop!? \n");
	//				//m_bStopReadData = true;
	//			} else {
	//				//TRACE("OpenBCI read unknown: %x   %c \n", pData[i], pData[i]);
	//			}
	//		}

	//		if (!pKg) {//not find
	//			m_nBufPos4Parse += nWait4ParseSz;
	//			nWait4ParseSz = 0;
	//		} else {
	//			nWait4ParseSz = m_nBufPos4Read - m_nBufPos4Parse;//updated
	//		}
	//	} else if (nWait4ParseSz < 0) {
	//		TRACE("Wait for parse < 0?!, reset!! \n");
	//		m_nBufPos4Parse = m_nBufPos4Read;
	//	}

	//	//2.2 process one package
	//	if ((pKg) && (nWait4ParseSz >= n8c3aPkgSzByte)) { //has at least one package?!
	//		if (true == pKg->Verify()) {
	//			if (s1ReadStreamPacket8C3Aprocess(pKg)) {
	//				m_nBufPos4Parse += n8c3aPkgSzByte;

	//				m_pMDTrial->m_nAcqInputPt++;
	//				m_nParsPkg2Chnl++;

	//				if (m_pMDTrial->m_nAcqInputPt >= nSmpMax) { //((m_uNumPackets >= nSmpMax) ||)
	//					//m_uNumPackets = 0;//re-start;
	//					m_pMDTrial->m_nAcqInputPt = 0;
	//					m_pMDTrial->m_uAcqRepeat++;
	//				}
	//			}
	//			//postMessage(WMU_MEACQ_MONIT_NEWDATA);

	//		} else {
	//			TRACE("BciOpen: received invalid stream packet: %d of %d \n", nWait4ParseSz, n8c3aPkgSzByte);
	//		}
	//	}
	//}
}


int CExgDriverBciOpen06Record::s0ReadCyton()
{
	//check;
	ASSERT(m_pMegData);
	ASSERT(m_pMDTrial);
	int nChnl = m_pMDTrial->getTotalChannel();
	__int64 nSmpMax = m_pMDTrial->getTotalSample();
	CMeAcgChannelxj** ppChl = m_pMDTrial->getAllChannelPt(); assert(ppChl);

	m_pMDTrial->m_nAcqInputPt = 0;
	m_pMDTrial->m_nAcqPrcsPt = 0;
	m_pMDTrial->m_nAcqDrawPt = 0;
	m_pMDTrial->m_uAcqRepeat = 0;

	m_bStopReadData = false;

	m_nBufPos4Read = 0;
	m_nBufPos4Parse = 0;
	m_nParsPkg2Chnl = 0;

	//clear buffers before sending / receiving the very first command
	assert(m_pCom2openBci);
	if (!m_pCom2openBci->clearBuf()) return false;// clear();
	if (!m_pCom2openBci->purgeAll()) return false;

	if (0 == m_pCom2openBci->writeCmdUc1('b', OPENBCI_CMD_TIMEMAX)) {// if (1 != m_pCom2openBci->writeCmdC("b", 1)) //writeCmdC("b", 1);
		m_pCom2openBci->traceComErr();
		return false;
	}

	unsigned char* b = m_ucBuf; // [32]; Have a bigger buff instead of 32 bits;
	do { 

		//1. check and read data;
		int nExpect = m_pCom2openBci->getNumBytes4read();
		if ((m_nBufPos4Read + nExpect) >= READBUFSZ_OPENBCI) {//assumed to have a large buffer, which is much bigger than each read size;
			int residue = m_nBufPos4Read - m_nBufPos4Parse; ASSERT(residue <= OPENBCI_DATAPKGSZ_33BYTES);
			for (int i = 0; i < residue; i++) { //take care of the corner;
				m_ucBuf[i] = m_ucBuf[m_nBufPos4Parse + i];
			}
			m_nBufPos4Parse = m_nBufPos4Read = residue;
			TRACE("repeat buffer \n");
		}
		int nRead = m_pCom2openBci->readEegWait(m_ucBuf, m_nBufPos4Read, READBUFSZ_OPENBCI,  OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);// ReadComPort(comdev, buffer, inpos, COMREADERBUFLEN);

		//2. Processing the data;
		if (nRead < 0) nRead = 0;

		m_nBufPos4Read += nRead;
		int nWait4ParseSz = m_nBufPos4Read - m_nBufPos4Parse;
		b = m_ucBuf + m_nBufPos4Parse;

		while (nWait4ParseSz >= OPENBCI_DATAPKGSZ_33BYTES) { //at least one package size (>= 33);
			if ((BGN_BYTE == b[0]) && ((END_BYTE_STANDARD <= b[32]) && (END_BYTE_MAX >= b[32]))) {//find one
				__int64 nDp = m_pMDTrial->m_nAcqInputPt;

				// package num  == (double)b[1];
				int i = 0;
				for (i = 0; i < 8; i++) { //place 8 eeg-> (25 bits)
					ppChl[i]->addData1(nDp, eeg_scale * cast_24bit_to_int32(b + 1 + 1 + 3 * i));
				}

				if (b[32] == END_BYTE_STANDARD) {// place processed bytes for accel
					ppChl[i]->addData1(nDp, accel_scale * cast_16bit_to_int32(b + 26)); i++;
					ppChl[i]->addData1(nDp, accel_scale * cast_16bit_to_int32(b + 28)); i++;
					ppChl[i]->addData1(nDp, accel_scale * cast_16bit_to_int32(b + 30)); i++;
				} else if (b[32] == END_BYTE_ANALOG) {// place processed bytes for analog
					ppChl[i]->addData1(nDp, cast_16bit_to_int32(b + 26)); i++;
					ppChl[i]->addData1(nDp, cast_16bit_to_int32(b + 28)); i++;
					ppChl[i]->addData1(nDp, cast_16bit_to_int32(b + 30)); i++;
				} else { //place all others
					ppChl[i]->addData1(nDp, cast_16bit_to_uint32(b + 26)); i++;
					ppChl[i]->addData1(nDp, cast_16bit_to_uint32(b + 28)); i++;
					ppChl[i]->addData1(nDp, cast_16bit_to_uint32(b + 30)); i++;
				}

				//one package done;
				m_pMDTrial->m_nAcqInputPt++;
				m_nParsPkg2Chnl++;

				if (m_pMDTrial->m_nAcqInputPt >= nSmpMax) { //((m_uNumPackets >= nSmpMax) ||)
					//m_uNumPackets = 0;//re-start;
					m_pMDTrial->m_nAcqInputPt = 0;
					m_pMDTrial->m_uAcqRepeat++;
				}

				//move the pointer forward;
				m_nBufPos4Parse += OPENBCI_DATAPKGSZ_33BYTES;
				nWait4ParseSz = m_nBufPos4Read - m_nBufPos4Parse;
				b = m_ucBuf + m_nBufPos4Parse;
			} else { //not a package?
				m_nBufPos4Parse++;
				nWait4ParseSz = m_nBufPos4Read - m_nBufPos4Parse;
				b = m_ucBuf + m_nBufPos4Parse;
			}

		}//one loop done;

	} while (!m_bStopReadData);

	if (!m_pCom2openBci->clearBufWrite()) {
		TRACE("Clean write buffer error:%d \n", GetLastError());
	}

	if (0 == m_pCom2openBci->writeCmdUc1('s', OPENBCI_CMD_TIMEMAX)) {// if (1 != m_pCom2openBci->writeCmdC("b", 1)) //writeCmdC("b", 1);
		m_pCom2openBci->traceComErr();
		//return false;
	}
	//amPostMessage(WMU_MEACQ_END,0,0);

	return true;
}

int CExgDriverBciOpen06Record::s0ReadDaisy()
{

	//check;
	ASSERT(m_pMegData);
	ASSERT(m_pMDTrial);
	int nChnl = m_pMDTrial->getTotalChannel();
	__int64 nSmpMax = m_pMDTrial->getTotalSample();
	CMeAcgChannelxj** ppChl = m_pMDTrial->getAllChannelPt(); assert(ppChl);

	m_pMDTrial->m_nAcqPrcsPt = 0;
	m_pMDTrial->m_nAcqDrawPt = 0;

	m_pMDTrial->m_uAcqRepeat = 0;
	m_pMDTrial->m_nAcqInputPt = 0;

	m_bStopReadData = false;

	m_nBufPos4Read = 0;
	m_nBufPos4Parse = 0;
	m_nParsPkg2Chnl = 0;

	//clear buffers before sending / receiving the very first command
	assert(m_pCom2openBci);
	if (!m_pCom2openBci->clearBuf()) return false;// clear();
	if (!m_pCom2openBci->purgeAll()) return false;

	if (0 == m_pCom2openBci->writeCmdUc1('b', OPENBCI_CMD_TIMEMAX)) {// if (1 != m_pCom2openBci->writeCmdC("b", 1)) //writeCmdC("b", 1);
		m_pCom2openBci->traceComErr();
		return false;
	}

	BOOL first_sample = true;
	double package[30] = { 0. }; //temporal for 
	unsigned char* b = m_ucBuf; // [32]; Have a bigger buff instead of 32 bits;
	do {

		//1. check and read data;
		int nExpect = m_pCom2openBci->getNumBytes4read();
		if ((m_nBufPos4Read + nExpect) >= READBUFSZ_OPENBCI) {//assumed to have a large buffer, which is much bigger than each read size;
			int residue = m_nBufPos4Read - m_nBufPos4Parse; ASSERT(residue <= OPENBCI_DATAPKGSZ_33BYTES);
			for (int i = 0; i < residue; i++) { //take care of the corner;
				m_ucBuf[i] = m_ucBuf[m_nBufPos4Parse + i];
			}
			m_nBufPos4Parse = m_nBufPos4Read = residue;
			TRACE("repeat buffer \n");
		}
		int nRead = m_pCom2openBci->readEegWait(m_ucBuf, m_nBufPos4Read, READBUFSZ_OPENBCI, OPENBCI_DATA_TIMEMIN, OPENBCI_DATA_TIMEMAX);// ReadComPort(comdev, buffer, inpos, COMREADERBUFLEN);

		//2. Processing the data;
		if (nRead < 0) nRead = 0;
		m_nBufPos4Read += nRead;
		int nWait4ParseSz = m_nBufPos4Read - m_nBufPos4Parse;
		b = m_ucBuf + m_nBufPos4Parse;
		while (nWait4ParseSz >= OPENBCI_DATAPKGSZ_33BYTES) { //at least one package size (>= 33);
			if ((BGN_BYTE == b[0]) && ((END_BYTE_STANDARD <= b[32]) && (END_BYTE_MAX >= b[32]))) {//find one
				__int64 nDp = m_pMDTrial->m_nAcqInputPt;
				b = b + 1;//b[0] is frame number, move one byte forward to compatible with brain flow;

				// EEG_channels for all modes
				if ((b[0] % 2 == 0) && (first_sample)) { //even number, Daisy ADS1299 samples

					for (int i = 0; i < 8; i++) {// eeg
						package[i + 9] = eeg_scale * cast_24bit_to_int32(b + 1 + 3 * i);
					}
					//auxillary need to average other_channels

				} else {//odd number, Board ADS1299 
					first_sample = true;
					package[0] = (double)b[0]; //frame or package number;

					for (int i = 0; i < 8; i++) {// eeg
						package[i + 1] = eeg_scale * cast_24bit_to_int32(b + 1 + 3 * i);
					}

				}

				//  accel or other auxillary data
				if (b[31] == END_BYTE_STANDARD) {
					if ((b[0] % 2 == 0) && (first_sample)) {
						// need to average accel data
						package[17] += accel_scale * cast_16bit_to_int32(b + 25);
						package[18] += accel_scale * cast_16bit_to_int32(b + 27);
						package[19] += accel_scale * cast_16bit_to_int32(b + 29);
						package[17] /= 2.0f;
						package[18] /= 2.0f;
						package[19] /= 2.0f;
						package[20] = (double)b[31];
					} else {
						first_sample = true;
						package[0] = (double)b[0];
						// accel
						package[17] = accel_scale * cast_16bit_to_int32(b + 25);
						package[18] = accel_scale * cast_16bit_to_int32(b + 27);
						package[19] = accel_scale * cast_16bit_to_int32(b + 29);
					}
				} else if (b[31] == END_BYTE_ANALOG) {// place processed analog data
					if ((b[0] % 2 == 0) && (first_sample)) {
						// need to average analog data
						package[17] += cast_16bit_to_int32(b + 25);
						package[18] += cast_16bit_to_int32(b + 27);
						package[19] += cast_16bit_to_int32(b + 29);
						package[17] /= 2.0f;
						package[18] /= 2.0f;
						package[19] /= 2.0f;
						package[20] = (double)b[31]; // cyton end byte
					} else {
						first_sample = true;
						package[0] = (double)b[0];
						// analog
						package[17] = cast_16bit_to_int32(b + 25);
						package[18] = cast_16bit_to_int32(b + 27);
						package[19] = cast_16bit_to_int32(b + 29);
					}
				} else {
					if ((b[0] % 2 == 0) && (first_sample)) {
						// need to average analog data
						package[17] += cast_16bit_to_uint32(b + 25);
						package[18] += cast_16bit_to_uint32(b + 27);
						package[19] += cast_16bit_to_uint32(b + 29);
						package[17] /= 2.0f;
						package[18] /= 2.0f;
						package[19] /= 2.0f;
						package[20] = (double)b[31]; // cyton end byte
					} else {
						first_sample = true;
						package[0] = (double)b[0];
						// analog
						package[17] = cast_16bit_to_uint32(b + 25);
						package[18] = cast_16bit_to_uint32(b + 27);
						package[19] = cast_16bit_to_uint32(b + 29);
					}
				}

				//one package done, move the pointer forward;
				m_nBufPos4Parse += OPENBCI_DATAPKGSZ_33BYTES;
				nWait4ParseSz = m_nBufPos4Read - m_nBufPos4Parse;
				b = m_ucBuf + m_nBufPos4Parse;

				//two-package commit for one-sample channel data;
				if ((b[0] % 2 == 0) && (first_sample)) {
					for (int c = 0, i = 1; c < 19; c++, i++) {//8+8+3
						ppChl[i]->addData1(nDp, package[i]);
					}
					//one package done;
					m_pMDTrial->m_nAcqInputPt++;
					m_nParsPkg2Chnl++;

					if (m_pMDTrial->m_nAcqInputPt >= nSmpMax) { //((m_uNumPackets >= nSmpMax) ||)
						//m_uNumPackets = 0;//re-start;
						m_pMDTrial->m_nAcqInputPt = 0;
						m_pMDTrial->m_uAcqRepeat++;
					}
				}
			} else {//not a package?
				m_nBufPos4Parse++;
				nWait4ParseSz = m_nBufPos4Read - m_nBufPos4Parse;
				b = m_ucBuf + m_nBufPos4Parse;
			}

		}

	}while (!m_bStopReadData);


	if (!m_pCom2openBci->clearBufWrite()) {
		TRACE("Clean write buffer error:%d \n", GetLastError());
	}

	if (0 == m_pCom2openBci->writeCmdUc1('s', OPENBCI_CMD_TIMEMAX)) {// if (1 != m_pCom2openBci->writeCmdC("b", 1)) //writeCmdC("b", 1);
		m_pCom2openBci->traceComErr();
		//return false;
	}
	//amPostMessage(WMU_MEACQ_END,0,0);

	return true;
 
	/*
	The first sample sent will be invalid because there is no previous sample to average it with. 
	After this, on odd sample numbers, the Board ADS1299 values are sent, 
	and on even sample numbers, the Daisy ADS1299 samples are sent. 

	0|board(0),daisy(0)| |an invalid sample | | 
	1|board(1),daisy(1)|avg(board(0),board(1))| | |
	2|board(2),daisy(2)| |avg(daisy(1),daisy(2))| | 
	3|board(3),daisy(3)|avg(board(2),board(3))| | |  //odd -> Board ADS1299
	4|board(4),daisy(4)| |avg(daisy(3),daisy(4))| |  //even-> Daisy ADS1299
	5|board(5),daisy(5)|avg(board(4),board(5))| | | 
	6|board(6),daisy(6)| |avg(daisy(5),daisy(6))|

	*/
}

int CExgDriverBciOpen06Record::s0ReadStream()
{
	switch (m_pDeviceBci->m_uDeviceType) {
		case HDWR_COM_OPENBCI_CYTON:
			return s0ReadCyton();
			break;
		case HDWR_COM_OPENBCI_DAISY:
			return s0ReadDaisy();
			break;
		default:
			assert(false);
			return false;
	}

	return false;
}
