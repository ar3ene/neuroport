#pragma once
#include "ExgDriverBciOpen03Setup.h"

class  AFX_EXT_CLASS  CExgDriverBciOpen06Record : public CExgDriverBciOpen03Setup {
public:
	CExgDriverBciOpen06Record();
	~CExgDriverBciOpen06Record();
public:
	int s3ReadStream();
	int s3ParseByteOpenBci(PACKETStructX* pK, unsigned char actbyte, int channelsInPacket);
	int s3PassPkg2ChnlOpenBci(PACKETStructX* pK);

	int s2ReadStream();
	int s2ParseByteOpenBci(PACKETStructX* pK, unsigned char actbyte, int channelsInPacket);
	int s2PassPkg2ChnlOpenBci();

	int s1ReadStream();
	int s1ReadStreamPacket8C3Aprocess(OpenBciCyton8c3aPacket* pKg);
	int s1ReadStreamPacket8CxAprocess(OpenBciCyton8c3aPacket* pKg); //pacete footer is 0xCx (0-f);
 
	int s0ReadStream();
	int s0ReadCyton();
	int s0ReadDaisy();
};

	// process data from an incoming stream packet

//private:
//	int copyRawDataToFullData();

//int CExgDriverBciOpen06Record::copyRawDataToFullData()
//{
//
//	//if (m_pkgdata.nTotalValue < 2 * m_pkgReceivedRaw.nTotalValue) {// dataPacket.values.length < 2 * rawReceivedDataPacket.values.length) {
//	//	//this is an 8 channel board, so simply copy the data
//	//	return m_pkgReceivedRaw.copyTo(m_pkgdata);// rawReceivedDataPacket.copyTo(dataPacket);
//	//} else {
//	//	//this is 16-channels, so copy the raw data into the correct channels of the new data
//	//	int offsetInd_values = 0;  //this is correct assuming we just recevied a  "board" packet (ie, channels 1-8)
//	//	int offsetInd_aux = 0;     //this is correct assuming we just recevied a  "board" packet (ie, channels 1-8)
//	//	if (m_pkgReceivedRaw.sampleIndex % 2 == 0) { // even data packets are from the daisy board
//	//		offsetInd_values = m_pkgReceivedRaw.nTotalValue;// .values.length;  //start copying to the 8th slot
//	//		//offsetInd_aux = rawReceivedDataPacket.auxValues.length;  //start copying to the 3rd slot
//	//		offsetInd_aux = 0;
//	//	}
//	//	return m_pkgReceivedRaw.copyTo(m_pkgdata, offsetInd_values, offsetInd_aux);
//	//}
//
//	return true;
//	//Prior to the 16-chan OpenBCI, we did NOT have rawReceivedDataPacket along with dataPacket...we just had dataPacket.
//	//With the 16-chan OpenBCI, where the first 8 channels are sent and then the second 8 channels are sent, we introduced
//	//this extra structure so that we could alternate between them.
//	//
//	//This function here decides how to join the latest data (rawReceivedDataPacket) into the full dataPacket
//}

//int CExgDriverBciOpen06Record::acqBegin()
//{
//	if (!m_pCom2openBci) return false;
//
//	if (m_pCom2openBci->writeCmdC("b", 1) == 1)
//		return true;
//
//	return false;
// }


//int CExgDriverBciOpen06Record::acqStop()
//{
//	if (!m_pCom2openBci) return false;
//
//	if (m_pCom2openBci->writeCmdC("s", 1) == 1)
//		return true;
//
//	return false;
//
//}

//bool s1ReadStreamPacket(OpenBciCyton8c3aPacket* &pKg);

	//int acqBegin();
	//int acqStop();
//
//int s1ReadStreamPacket8Cprocess(OpenBciCyton8cPkg* pKg);
//// else {
//pEonly = (OpenBciCyton8cPkg*)pKg;
//if (pEonly) {
//	if (true == pEonly->Verify()) {
//		if (s1ReadStreamPacket8Cprocess(pEonly)) {
//			TRACE("package without acceleration \n");
//
//			m_pMDTrial->m_nAcqInputPt++;
//			m_nParsPkg2Chnl++;
//
//			if (m_pMDTrial->m_nAcqInputPt >= nSmpMax) { //((m_uNumPackets >= nSmpMax) ||)
//				//m_uNumPackets = 0;//re-start;
//				m_pMDTrial->m_nAcqInputPt = 0;
//				m_pMDTrial->m_uAcqRepeat++;
//			}
//		}
//		//postMessage(WMU_MEACQ_MONIT_NEWDATA);
//		m_nBufPos4Parse += n8cPkgSzByte;
//		nParseOk = true;
//	}
//}
				//}
//int CExgDriverBciOpen06Record::s1ReadStreamPacket8Cprocess(OpenBciCyton8cPkg* pKg)
//{
//	assert(pKg);
//	int nChnl = m_pMDTrial->getTotalChannel();
//	__int64 nSmpMax = m_pMDTrial->getTotalSample();
//	CMeAcgChannelxj** ppChl = m_pMDTrial->getAllChannelPt(); assert(ppChl);
//	if (m_pMDTrial->m_nAcqInputPt >= nSmpMax) {
//		m_pMDTrial->m_nAcqInputPt = 0;//re-start;
//	}
//
//
//	// get current packet index and check for lost packets
//	//TRACE("test frame:%d \n", pKg->mSampleNumber);
//	const uint32 currentPacketIndex = (uint32)pKg->GetSampleNumber();//0-255
//	const uint32 expectedPacketIndex = (m_uLastPacketIndex + 1) % 256;
//	if (currentPacketIndex != expectedPacketIndex) {
//
//		// we lost packets -> calculate how many (remember: index is modulo 256!)
//		uint32 numLostPackets = 0;
//		if (currentPacketIndex > expectedPacketIndex) {
//			numLostPackets = currentPacketIndex - expectedPacketIndex;
//		} else {
//			numLostPackets = (currentPacketIndex + 256) - expectedPacketIndex;
//		}
//
//		//LogDetailedInfo("CExgDriverBciOpen06Record: missing %i packets (index is %i, should be %i)", numLostPackets, currentPacketIndex, expectedPacketIndex);
//		// TODO: First two packets contains obsolete data. This causes an exception at this point. Has to be handled
//		// add zero values to compensate for lost samples
//		/*for (uint32 i=0; i<m_pDeviceBci->GetNumElectrodes(); ++i)
//		m_pDeviceBci->GetSensor(i)->HandleLostSamples(numLostPackets);*/
//
//	}
//	m_uLastPacketIndex = currentPacketIndex;
//
//
//	// read out streampacket and feed raw samples into sensor channels
//	//TRACE("OpenBci pkg frame:%c  %d  %u\n", pKg->mSampleNumber, pKg->mSampleNumber, pKg->mSampleNumber);
//	__int64 nDp = m_pMDTrial->m_nAcqInputPt;
//	//OpenBCIStreamEEGData* sensors = pKg->mSensors;
//	uint32 i = 0;
//	if (m_bUseOpenBciEegScaleDefault) {
//		double dScale = 0.022351744; // (Volts/count) = 4.5 Volts / 24gain / (2^23 - 1)bits;volts =>microvolts (1000x1000)
//		if (m_pDeviceBci->m_uDeviceType == HDWR_COM_OPENBCI_DAISY) {
//			const uint32 numElectrodes = 8;
//			// first or second half? (offset is either 0 (main board packets) or 7 (daisy packets)
//			const bool isFromDaisy = (currentPacketIndex % 2 == 0) ? true : false;
//			const uint32 sensorIndexOffset = (isFromDaisy ? numElectrodes : 0);
//			for (i = 0; i < numElectrodes; ++i) {
//				ppChl[i + sensorIndexOffset]->addData1(nDp, pKg->mSensors[i].GetValue() * dScale);//m_pDeviceBci->m_aEegChnl [i + sensorIndexOffset]  AddQueuedSample((double)sampleValue);
//			}
//		} else {
//			// 8 channel device (and maybe ganglion)
//			const uint32 numElectrodes = 8;
//			for (i = 0; i < numElectrodes; ++i) {
//				ppChl[i]->addData1(nDp, pKg->mSensors[i].GetValue() * dScale);//m_pDeviceBci->m_aEegChnl[i]->addV(sampleValue);// AddQueuedSample((double)sampleValue);
//			}
//		}
//	} else {
//		// if this is a openbci + daisy device the 16 channels come in two successive packets (effective samplerate is halfed)
//		uint32 base = pow(2, 23) - 1.0;
//		if (m_pDeviceBci->m_uDeviceType == HDWR_COM_OPENBCI_DAISY) {
//			const uint32 numElectrodes = 8;
//			// first or second half? (offset is either 0 (main board packets) or 7 (daisy packets)
//			const bool isFromDaisy = (currentPacketIndex % 2 == 0) ? true : false;
//			const uint32 sensorIndexOffset = (isFromDaisy ? numElectrodes : 0);
//			for (i = 0; i < numElectrodes; ++i) {
//				double gain = m_uaElectrodeGain[i];
//				double scale = 4.5 / gain / base;
//
//				double sampleValue = pKg->mSensors[i].GetValue() * scale;
//				ppChl[i + sensorIndexOffset]->addData1(nDp, sampleValue);//m_pDeviceBci->m_aEegChnl [i + sensorIndexOffset]  AddQueuedSample((double)sampleValue);
//			}
//		} else {
//			// 8 channel device (and maybe ganglion)
//			const uint32 numElectrodes = 8;
//			for (i = 0; i < numElectrodes; ++i) {
//				double gain = m_uaElectrodeGain[i];
//				double scale = 4.5 / gain / base;
//
//				double sampleValue = pKg->mSensors[i].GetValue() * scale;
//				ppChl[i]->addData1(nDp, sampleValue);//m_pDeviceBci->m_aEegChnl[i]->addV(sampleValue);// AddQueuedSample((double)sampleValue);
//			}
//		}
//
//	}
//
//	//assuming no acceleration data, use the last one to fill in to avoid "bump"
//	ppChl[i]->addData1(nDp, m_dAccLft4FillEmpty); i++;////m_pDeviceBci->m_aAclChnlFwd->addV(mAccValueForward);// GetAccLeftSensor()->AddQueuedSample((double)mAccValueLeft);
//	ppChl[i]->addData1(nDp, m_dAccUp4FillEmpty); i++;//m_pDeviceBci->m_aAclChnlUp->addV();//GetAccUpSensor()->AddQueuedSample((double)mAccValueUp);
//	ppChl[i]->addData1(nDp, m_dAccFwd4FillEmpty); i++;//m_pDeviceBci->m_aAclChnlLft->addV(mAccValueLeft);//GetAccForwardSensor()->AddQueuedSample((double)mAccValueForward);
//
//
//	return true;
//
//	//if (accValueLeftDelta != 0)
//	//	mAccValueLeft = accValueLeftDelta;
//
//	//if (accValueUpDelta != 0)
//	//	mAccValueUp = accValueUpDelta;
//
//	//if (accValueForwardDelta != 0)
//	//	mAccValueForward = accValueForwardDelta;
//
//}
