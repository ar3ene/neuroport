#include "stdafx.h"
#include "ExgDeviceBci.h"



int setCtrExgSnsParm(CMeAcqTrialxj* pMDTrial) // ESensorDirection direction)
{
	if (!pMDTrial) return false;
	CMeAcgChannelxj** ppC = pMDTrial->getAllChannelPt();
	int nTc = pMDTrial->getTotalChannel();
	for (int c = 0; c < nTc; c++) {
		//setSensorParam(ppC[c]);// AddSensor(ppC[c]);
		if (ppC[c]->isEEGChannel()) {
			;// m_aEegChnl.Add(sensor);// add sensors to our lists
		} else if (ppC[c]->isAcceleratChnl()) {
			//sensor->m_dAcqSampleRate = m_dSamplingRate;
			ppC[c]->m_dMinPhysical = -2000.0;// GetChannel()->SetMinValue(-2000.0);
			ppC[c]->m_dMaxPhysical = 1996.1;//GetChannel()->SetMaxValue(1996.1);
			ppC[c]->m_sUnit = "mm/s^2";//GetChannel()->SetUnit("mm/s^2");

		} else {
			//has nothing to set currently
			;
		}
	}


	return true;


	//if (sensor->isEEGChannel()) {


	//	;// m_aEegChnl.Add(sensor);// add sensors to our lists
	//} else if (sensor->isAcceleratChnl()) {
	//	//sensor->m_dAcqSampleRate = m_dSamplingRate;
	//	sensor->m_dMinPhysical = -2000.0;// GetChannel()->SetMinValue(-2000.0);
	//	sensor->m_dMaxPhysical = 1996.1;//GetChannel()->SetMaxValue(1996.1);
	//	sensor->m_sUnit = "mm/s^2";//GetChannel()->SetUnit("mm/s^2");

	//	/*	int dir = sensor->isAcceleratChnl() - 1;
	//	ASSERT(dir >= ACCLT_DIR_LEFT);
	//	switch (dir) {
	//	case ACCLT_DIR_FORWARD:
	//	m_aAclChnlFwd = sensor;
	//	break;
	//	case ACCLT_DIR_UP:
	//	m_aAclChnlUp = sensor;
	//	break;
	//	case ACCLT_DIR_LEFT:
	//	m_aAclChnlLft = sensor;
	//	break;
	//	default:
	//	ASSERT(false);
	//	}*/

	//} else {
	//	ASSERT(false);
	//}

	////m_aEegChnl.Add(sensor);

	////if (direction == SENSOR_INPUT) {
	////	mInputSensors.Add(sensor);
	////} else {
	////	mOutputSensors.Add(sensor);

	////	// add output reader 
	////	//ChannelReader* reader = new ChannelReader(sensor->GetChannel());
	////	//mOutputReaders.Add(reader);
	////}

}


CExgDeviceBci::CExgDeviceBci()
{
	m_nClassLevel = 0x02;

	m_uDeviceType = HDWR_MODE_INVALIDE;
}

CExgDeviceBci::~CExgDeviceBci()
{
}


void CExgDeviceBci::Update(const CNeuromoreTime& elapsed, const CNeuromoreTime& delta)
{
	CExgDevice::Update(elapsed, delta);
}


void CExgDeviceBci::Configure(CHdwrConfigxj* config)
{
	CExgDevice::Configure(config);
	m_bDriverEnable = true;
	//ConfigureElectrodes(config.mJson);
}


int CExgDeviceBci::acgSns2chnl(CMeAcqDataxj*  pMegData, int nTrial, __int64 nSample, BOOL bRecordTrial)
{
	assert(pMegData);

	//1.check  sensors
	if (m_chnlGeomAry.Size() <= 0) {
		AfxMessageBox(_T("Initialize hardware sensors first!?"));
		return false;
	}


	//2. check channel;
	if (!pMegData) return false;
	if (0 < pMegData->getTotalMEGChannel(false, false)) {
		if (IDNO == AfxMessageBox(_T("Exist channels will be deleted?!"), MB_YESNO)) {
			return false;
		}
 	}

	CMEGRecordInfoxj* pRcd = pMegData->getMEGRecordInfoxj(); ASSERT(pRcd);
	pRcd->m_dSampleRate = pRcd->m_dBkSamplRate = m_dSamplingRate;
	if (nTrial <= 0) {
		nTrial = pRcd->m_nTrials;
	}
	if (nSample <= 0) {
		nSample = pRcd->m_nSamples;
	}

	if (bRecordTrial) {
		CString sDir = pMegData->m_sDirectory, sName = pMegData->m_sFileName;

		//record trials;
		if (!pMegData->acqInitDataTrlChnlGeom4Record(sDir, sName, nTrial, nSample, &m_chnlGeomAry, setCtrExgSnsParm)) {
			return false;
		}

		//CMeAcqTrialxj* pMDTrial = pMegData->m_pTrialMonit;// getTrialxj(0);
		//if (pMDTrial) {
		//	CMeAcgChannelxj** ppC = pMDTrial->getAllChannelPt();
		//	int nTc = pMDTrial->getTotalChannel();
		//	for (int c = 0; c < nTc; c++) {
		//		setSensorParam(ppC[c]);// AddSensor(ppC[c]);
		//	}
		//}
	} else {
		//monitor trial;
		if (!pMegData->acqInitDataTrlChnlGeom4Monit(1, nSample, &m_chnlGeomAry, setCtrExgSnsParm)) {
			return false;
		}

		//CMeAcqTrialxj* pMDTrial = pMegData->m_pTrialMonit;// getTrialxj(0);
		//if (pMDTrial) {
		//	CMeAcgChannelxj** ppC = pMDTrial->getAllChannelPt();
		//	int nTc = pMDTrial->getTotalChannel();
		//	for (int c = 0; c < nTc; c++) {
		//		setSensorParam(ppC[c]);// AddSensor(ppC[c]);
		//	}
		//}
	}



	return true;
	//m_aEegChnl.SetAll(NULL);
	//m_aEegChnl.Free();
	//m_aAclChnlFwd = NULL;
	//m_aAclChnlLft = NULL;
	//m_aAclChnlUp = NULL;

		//	if (ppC[c]->isEEGChannel()) {
 	//	m_aEegChnl.Add(ppC[c]);// add sensors to our lists
		//} else if (ppC[c]->isAcceleratChnl()) {
		//	int dir = ppC[c]->isAcceleratChnl() - 1; ASSERT(dir >= ACCLT_DIR_LEFT);
		//	switch (dir) {
		//		case ACCLT_DIR_FORWARD:
		//			m_aAclChnlFwd = ppC[c];
		//			break;
		//		case ACCLT_DIR_UP:
		//			m_aAclChnlUp = ppC[c];
		//			break;
		//		case ACCLT_DIR_LEFT:
		//			m_aAclChnlLft = ppC[c];
		//			break;
		//		default:
		//			ASSERT(false);
		//	}
		//}else{
		//	ASSERT(false);
		//}	
	//AddSensor(ppC[c]);

	// create electrodes with default positions
	//makeAcgSns();


	// copy original electrode configuration
	//mDefaultElectrodes = mElectrodes;

	// create a sensor for each electrode
	//const uint32 numSensors = mElectrodes.Size();
	//for (uint32 i = 0; i < numSensors; ++i) {
	//	// create sensor with the neuro headset sample rate
	//	CMeAcgChannelxj* sensor = new CMeAcgChannelxj(); 
	//	sensor->m_sNameRaw = sensor->m_sNameShow = mElectrodes[i]->m_sGivenName;
	//	sensor->m_dAcqSampleRate = m_dSamplingRate;

	//	// set unique color for each sensor
	//	sensor->m_nColor = m_meColor.getUniqueColor(i);
	//	//sensor->GetChannel()->GetColor().SetUniqueColor(i);

	//	// add sensors to our lists
	//	m_aEegChnl.Add(sensor);
	//	AddSensor(sensor);
	//}
}
//
//
//// UNTESTED, unused
//CMeAcgChannelxj* CExgDeviceBci::FindNeuroSensorByName(const char* electrodeName) const
//{
//	CString sName(electrodeName);
//	const uint32 numSensors = m_aEegChnl.Size();
//	for (uint32 i = 0; i < numSensors; ++i) {
//		if (0 == sName.Compare(m_aEegChnl[i]->m_sNameShow)) {// (Core::String::SafeCompare(m_aEegChnl[i]->GetName(), electrodeName) == 0)
//			return m_aEegChnl[i];
//		}
//	}
//
//	return NULL;
//}
//

// return the electrode position of a neuro sensor
CAcqChnlGeomxj* CExgDeviceBci::GetElectrodePosition(uint32 neuroSensorIndex) const
{
	ASSERT(neuroSensorIndex < m_chnlGeomAry.Size());

	// index is out of range
	if (neuroSensorIndex >= m_chnlGeomAry.Size()) return NULL;

	return m_chnlGeomAry[neuroSensorIndex];
		//return new CEEGelectrodexj(); // we have to return something?
}


// update the electrode position of a neuro sensor
void CExgDeviceBci::SetElectrodePosition(uint32 neuroSensorIndex, CAcqChnlGeomxj* electrode)
{
	

	// index is out of range
	ASSERT(neuroSensorIndex < m_chnlGeomAry.Size());
	if (neuroSensorIndex >= m_chnlGeomAry.Size()) {
		return;
 	}

	// update electrode
	m_chnlGeomAry[neuroSensorIndex] = electrode;

	// index is out of range
	ASSERT(neuroSensorIndex < GetNumNeuroSensors());
	if (neuroSensorIndex >= GetNumNeuroSensors()) {
		return;
 	}

	// update sensor / channel name
	//m_aEegChnl[neuroSensorIndex]->m_sNameShow = electrode->m_sGivenName;
	//GetNeuroSensor(neuroSensorIndex)->m_sNameShow = electrode->m_sGivenName;// GetName();
}
