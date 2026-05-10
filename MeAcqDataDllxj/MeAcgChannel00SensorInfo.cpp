#include "stdafx.h"
#include "MeAcgChannel00SensorInfo.h"


CMeAcgChannel00SensorInfo::CMeAcgChannel00SensorInfo()
{
}


CMeAcgChannel00SensorInfo::~CMeAcgChannel00SensorInfo()
{
}

CMEGSensorxj* CMeAcgChannel00SensorInfo::getMEGSensorxj()
{
	if (!m_Geom.pMsns) return NULL;
	if (m_nGeomType != GEOM_MEG_SNSR) return NULL;
 	 
	return (CMEGSensorxj *)m_Geom.pMsns;
 
	//if(bGood){
	//	if(!this->m_bGoodChannel){
	//		return NULL;
	//	}
	//}	////this is same to int CMDTrial::getTotalMEGChannel(void)
	//	if((this->m_nChannelType >= CHNL_TYPE_MEG_REF) && 
	//	(this->m_nChannelType <= CHNL_TYPE_MEG_RESET)){
	//		}

}

CBscMagSnsxj* CMeAcgChannel00SensorInfo::getMEGCoilxj(int nCoilID)
{
	CMEGSensorxj* pSns = this->getMEGSensorxj();
	if (pSns) {
		return pSns->getCoil(nCoilID);
	}
	return NULL;
}

CEEGelectrodexj* CMeAcgChannel00SensorInfo::getEegElectrode(BOOL bMeasure)
{
	if (!m_Geom.pEetd) return NULL;
	if (m_nGeomType != GEOM_EEG_ELTD) return NULL;
	if (bMeasure) {
		if (CHNL_TYPE_EEG_SNSR == this->m_nChannelType) {
			return (CEEGelectrodexj *)m_Geom.pEetd;
		}
	} else {
		if ((CHNL_TYPE_EEG_OVER_RANGE_FLAG >= this->m_nChannelType) && (m_nChannelType >= CHNL_TYPE_EEG_REF)) {
			return (CEEGelectrodexj *)m_Geom.pEetd;
		}
	}

	return NULL;
}

int CMeAcgChannel00SensorInfo::setChannelName(CString name, bool bRaw)
{
	if (bRaw) {
		this->m_sNameRaw = name;
	} else {
		this->m_sNameShow = name;
	}
	return true;
}

int CMeAcgChannel00SensorInfo::replaceDataChannlName(CString sOld, CString sNew, bool bRaw)
{

	if (bRaw) {
		this->m_sNameShow = this->m_sNameRaw;
		return this->m_sNameShow.Replace(sOld, sNew);
	} else {
		return this->m_sNameShow.Replace(sOld, sNew);
	}
	return 0;
}

CString CMeAcgChannel00SensorInfo::getSensorTypeName(void)
{
	return this->m_sNameShow;
}

int CMeAcgChannel00SensorInfo::initSensorBasic(int nSnsHdwType, int typ, CString sNameRaw, CString sNameShow, int nNumCoils, int nNumTurns[3], double dArea[3], double dPos1[3], double dPos2[3], double dOrn1[3])
{
	this->m_nChannelType = typ;
	if (m_Geom.pMsns) {
		if (m_nGeomType != GEOM_MEG_SNSR) {
			delete m_Geom.pMsns;
			m_Geom.pMsns = NULL;
		}
	}

	if (!m_Geom.pMsns) {
		m_Geom.pMsns = new CMEGSensorxj();
		if (!m_Geom.pMsns) return false;
		m_nGeomType = GEOM_MEG_SNSR;
	}
	CMEGSensorxj* pMsns = (CMEGSensorxj*)m_Geom.pMsns;
	if (!pMsns) return false;
	 
	return pMsns->initSensorBasic(nSnsHdwType,sNameRaw, sNameShow, nNumCoils, nNumTurns, dArea, dPos1, dPos2, dOrn1);

	//return true;
}

int CMeAcgChannel00SensorInfo::initSensorInfo(int nSnsHdwType, int nSnsrTypeIndex, int nOriginalRunNum, int nGradOrderNo, double dProperGain, double dQGain, double dIoGain, double dIoOffset)
{
	this->m_nChannelType = nSnsrTypeIndex;
	if (this->isMEGChannel()) {
		if (m_Geom.pMsns) {
			if (m_nGeomType != GEOM_MEG_SNSR) {
				delete m_Geom.pMsns;
				m_Geom.pMsns = NULL;
			}
		}

		if (!m_Geom.pMsns) {
			m_Geom.pMsns = new CMEGSensorxj();
			if (!m_Geom.pMsns) return false;
			m_nGeomType = GEOM_MEG_SNSR;
		}
	}
	CMEGSensorxj* pMsns = (CMEGSensorxj*)m_Geom.pMsns;
	if (!pMsns) return false;
	pMsns->initSensorInfo(nSnsHdwType,nSnsrTypeIndex, nOriginalRunNum, nGradOrderNo, dProperGain, dQGain, dIoGain, dIoOffset);
 

	return true;
}
//
//CMEGSensorxj* CMeAcgChannel00SensorInfo::getMEGSensorxj(void)
//{
//	return &this->m_snsr;
//}


bool CMeAcgChannel00SensorInfo::isMEGChannel()//bool bExcludeBad)
{
	//this is same to int CMDTrial::getTotalMEGChannel(void)
	//if(bExcludeBad){
	//	if(!this->m_bGoodChannel) return false;
	//}
	if ((this->m_nChannelType >= CHNL_TYPE_MEG_REF) &&
		(this->m_nChannelType <= CHNL_TYPE_MEG_RESET)) {
		return true;
	}

	return false;
}
int CMeAcgChannel00SensorInfo::isMEGMeasureChannel()//bool bExcludeBad
{
	//TRACE(_T("sensor index:%d \n"),this->m_nChannelType); 
	//if(bExcludeBad){
	//	if(!this->m_bGoodChannel) return false;
	//}

	if ((this->m_nChannelType >= CHNL_TYPE_MEG_SNSR) &&
		(this->m_nChannelType <= CHNL_TYPE_MEG_SNSR3)) {
		return true;
	}

	return false;
}

bool CMeAcgChannel00SensorInfo::isMEGReferenceChannel()//bool bExcludeBad)
{
	//if(bExcludeBad){
	//	if(!this->m_bGoodChannel) return false;
	//}
	if ((this->m_nChannelType >= CHNL_TYPE_MEG_REF) &&
		(this->m_nChannelType <= CHNL_TYPE_MEG_REF3)) {
		return true;
	}

	return false;
}

int CMeAcgChannel00SensorInfo::isMEG_EEG_Channel()//bool bExcludeBad)
{
	//if(bExcludeBad){
	//	if(!this->m_bGoodChannel) return false;
	//}
	if ((this->m_nChannelType >= CHNL_TYPE_MEG_REF) &&
		(this->m_nChannelType <= CHNL_TYPE_MEG_RESET)) {
		return true;
	}

	if ((this->m_nChannelType >= CHNL_TYPE_EEG_REF) &&
		(this->m_nChannelType <= CHNL_TYPE_EEG_OVER_RANGE_FLAG)) {
		return true;
	}

	return false;
}
int CMeAcgChannel00SensorInfo::isMXG_EXG_Channel()//bool bExcludeBad)
{
	//if(bExcludeBad){
	//	if(!this->m_bGoodChannel) return false;
	//}
	if ((this->m_nChannelType >= CHNL_TYPE_ALL_MXG_BEGIN) &&
		(this->m_nChannelType <= CHNL_TYPE_ALL_MXG_END)) {
		return true;
	}

	if ((this->m_nChannelType >= CHNL_TYPE_ALL_EXG_BEGIN) &&
		(this->m_nChannelType <= CHNL_TYPE_ALL_EXG_END)) {
		return true;
	}

	return false;
}

int CMeAcgChannel00SensorInfo::isEEGChannel()//bool bExcludeBad)
{
	//if(bExcludeBad){
	//	if(!this->m_bGoodChannel) return false;
	//}

	if ((this->m_nChannelType >= CHNL_TYPE_EEG_REF) &&
		(this->m_nChannelType <= CHNL_TYPE_EEG_OVER_RANGE_FLAG)) {
		return true;
	}

	return false;
}

int CMeAcgChannel00SensorInfo::isEEGMeasureChannel()//bool bExcludeBad)
{
	//if(bExcludeBad){
	//	if(!this->m_bGoodChannel) return false;
	//}

	if ((this->m_nChannelType >= CHNL_TYPE_EEG_SNSR) &&
		(this->m_nChannelType <= CHNL_TYPE_EEG_BIPOLAR)) {
		return true;
	}

	return false;
}

int CMeAcgChannel00SensorInfo::isEEGReferenceChannel()//bool bExcludeBad)
{
	//if(bExcludeBad){
	//	if(!this->m_bGoodChannel) return false;
	//}

	if ((this->m_nChannelType >= CHNL_TYPE_EEG_REF) &&
		(this->m_nChannelType <= CHNL_TYPE_EEG_REF)) {
		return true;
	}

	return false;
}

int CMeAcgChannel00SensorInfo::isEKGChannel()//bool bExcludeBad)
{
	//if(bExcludeBad){
	//	if(!this->m_bGoodChannel) return false;
	//}

	if ((this->m_nChannelType >= CHNL_TYPE_ECG_CH) &&
		(this->m_nChannelType <= CHNL_TYPE_ECG_CH)) {
		return true;
	}

	return false;
}

int CMeAcgChannel00SensorInfo::isIeegChannel()//bool bExcludeBad)
{
	//if(bExcludeBad){
	//	if(!this->m_bGoodChannel) return false;
	//}

	if ((this->m_nChannelType >= CHNL_TYPE_EEG_INTRACRANIAL) &&
		(this->m_nChannelType <= CHNL_TYPE_EEG_INTRACRANIAL)) {
		return true;
	}

	return false;
}

int CMeAcgChannel00SensorInfo::isSeegChannel()//bool bExcludeBad)
{
	//if(bExcludeBad){
	//	if(!this->m_bGoodChannel) return false;
	//}

	if ((this->m_nChannelType >= CHNL_TYPE_EEG_STEREO) &&
		(this->m_nChannelType <= CHNL_TYPE_EEG_STEREO)) {
		return true;
	}

	return false;
}

int CMeAcgChannel00SensorInfo::isMKGChannel()//bool bExcludeBad)
{
	//if(bExcludeBad){
	//	if(!this->m_bGoodChannel) return false;
	//}

	if ((this->m_nChannelType >= CHNL_TYPE_MkG_SNSR) &&
		(this->m_nChannelType <= CHNL_TYPE_MkG_REFE)) {
		return true;
	}

	return false;
}

int CMeAcgChannel00SensorInfo::isMKGMeasureChannel()//bool bExcludeBad)
{
	//if(bExcludeBad){
	//	if(!this->m_bGoodChannel) return false;
	//}

	if ((this->m_nChannelType >= CHNL_TYPE_MkG_SNSR) &&
		(this->m_nChannelType <= CHNL_TYPE_MkG_SNSR)) {
		return true;
	}

	return false;
}

int CMeAcgChannel00SensorInfo::isMKGReferenceChannel()//bool bExcludeBad)
{
	//if(bExcludeBad){
	//	if(!this->m_bGoodChannel) return false;
	//}

	if ((this->m_nChannelType >= CHNL_TYPE_MkG_REFE) &&
		(this->m_nChannelType <= CHNL_TYPE_MkG_REFE)) {
		return true;
	}

	return false;
}
 
bool CMeAcgChannel00SensorInfo::isTriggerChannel(void)
{
	if ((CHNL_TYPE_STIM <= this->m_nChannelType) && 
		(CHNL_TYPE_TASK >= m_nChannelType)) {
		return true;
	}
	return false;
}


int CMeAcgChannel00SensorInfo::isNeuromagQuaternionChnl(void)
{
	if (((this->m_nChannelType >= CHNL_TYPE_QUAT_0) && 
		(m_nChannelType <= CHNL_TYPE_HPI_MOV))) {
		return true;
	}

	return false;
}

int CMeAcgChannel00SensorInfo::isAcceleratChnl(void)
{
	if (((this->m_nChannelType >= CHNL_TYPE_ACCELERAT) && 
		(m_nChannelType <= CHNL_TYPE_ACCELERAT_FORWARD))) {
		return (1 + (m_nChannelType - CHNL_TYPE_ACCELERAT));
	}

	return false;
}

int CMeAcgChannel00SensorInfo::getChannelType(void)
{
	return m_nChannelType;
}
int CMeAcgChannel00SensorInfo::setChannelType(int nType)
{
	if (nType <= CHNL_TYPE_INVALID)	return false;
	if (nType > CHNL_TYPE_OTHER) return false;

	m_nChannelType = nType;

	return true;
}


int CMeAcgChannel00SensorInfo::getGeomType(void)
{
	if (!m_Geom.pMsns) return    GEOM_NONE;

	return m_nGeomType;
}
int CMeAcgChannel00SensorInfo::setGeomType(int nType)
{
	if (!m_Geom.pMsns) return false;
	if (nType <= GEOM_NONE)	return false;
	if (nType > GEOM_MSC_INFO) return false;

	m_nGeomType = nType;

	return true;
}

int CMeAcgChannel00SensorInfo::getSnsCoilWkCpyXYZ(int nID, double& dXp, double& dYp, double& dZp)
{
	if (nID < 0) nID = 0;
	if (nID > 1) nID = 1;
	CMEGSensorxj* pSns = this->getMEGSensorxj();
	if (pSns) {
		return pSns->getSnsPos(-1, 0, dXp, dYp, dZp);//m_megCoilWork[nID].getCoilPositionD(dXp, dYp, dZp);
	}
	return false;
	//return 0;
}


int CMeAcgChannel00SensorInfo::setChannelTypeName(CString sTypeName)
{
	m_sChnlTypeName = sTypeName;

	return true;
}

CString CMeAcgChannel00SensorInfo::getChannelTypeName()
{
	return m_sChnlTypeName;
}


CString CMeAcgChannel00SensorInfo::chnlType2Name(int nChnltype)
{
	if (-1 == nChnltype) {
		nChnltype = m_nChannelType;
	}

	switch (nChnltype) {
		case CHNL_TYPE_INVALID:
		case CHNL_TYPE_NONE: // An invalid channel 
			return _T("Unknown");
			break;

		//CHNL_TYPE_ALL_MXG_BEGIN = 9, //all type of magnetic channels such as MEG, MCG, etc  
		case CHNL_TYPE_MEG_REF: //old is 0? MEG sensors located above the helmet,// measures background noise 
		case CHNL_TYPE_MEG_REF1: //Reference 1st-order gradiometer channel
		case CHNL_TYPE_MEG_REF2://Reference 2nd-order gradiometer channel
		case CHNL_TYPE_MEG_REF3: //Reference 3rd-order gradiometer channel
			return _T("MEG Ref");
			break;
		case CHNL_TYPE_MCG_REF:// MCG resets - counts sensor jumps/resets for;MEG resets (counts sensor jumps for crosstalk purposes)
			return _T("MCG Ref");
			break;

		case CHNL_TYPE_MEG_SNSR: // MEG sensors located in the helmet, measures head and background noise
		case CHNL_TYPE_MEG_SNSR1: //Sensor 1st-order gradiometer channel located in head shell
		case CHNL_TYPE_MEG_SNSR2: //Sensor 2nd-order gradiometer channel located in head shell
		case CHNL_TYPE_MEG_SNSR3: //Sensor 3rd-order gradiometer channel located in head shell
			return _T("MEG Sensor");
			break;

		case CHNL_TYPE_MEG_AVERAGE: //AVERAGE OF ALL measuring sensor;
			return _T("MEG Average");
			break;

		case CHNL_TYPE_MCG_SNSR: // MCG resets - counts sensor jumps/resets for;MEG resets (counts sensor jumps for crosstalk purposes)
		//case CHNL_TYPE_MkG_SNSR: // MCG resets - counts sensor jumps/resets for;MEG resets (counts sensor jumps for crosstalk purposes)
		case CHNL_TYPE_MkG_REFE:// MCG resets - counts sensor jumps/resets for;MEG resets (counts sensor jumps for crosstalk purposes)
			return _T("MEG Average");
			break;

		case CHNL_TYPE_ALL_MXG_BEGIN://all type of magnetic channels such as MEG, MCG, etc  
		case CHNL_TYPE_BAD_MEG_SNSR:  // = 2000, //don' use it; we use bad or godd for all channels 
		case CHNL_TYPE_MEG_RESET:  // MEG resets - counts sensor jumps/resets for;MEG resets (counts sensor jumps for crosstalk purposes)
		case CHNL_TYPE_ALL_MXG_END: //all type of magnetic channels such as MEG, MCG, etc 
			return _T("MEG");
			break;


		case CHNL_TYPE_ALL_EXG_BEGIN: //All electrical channels, such as scalp EEG, iEEG, SEEG, SEEG, EKG;
		case CHNL_TYPE_EEG_REF: // EEG unipolar sensors that are not on the scalp 
		case CHNL_TYPE_EEG_GRND:     // EEG ground channel; 
			return _T("EEG Ref");
			break;
		
		case CHNL_TYPE_EEG_SNSR:        // EEG unipolar sensors that are on the scalp 
		case CHNL_TYPE_EEG_BIPOLAR:   // recorded EEG bipolar sensor (such as EMG, etc)  that will not be on the scalp
			return _T("EEG");
			break;
		
		
		case CHNL_TYPE_EOG_CH:// Digital  channels
			return _T("EOG");
			break;
		case CHNL_TYPE_EMG_CH:// Digital  channels
			return _T("EMG");
			break;
		case CHNL_TYPE_ECG_CH: // Digital  channels  or EKG?
		//CHNL_TYPE_EKG_CH = CHNL_TYPE_ECG_CH, // Digital  channels  or EKG?
			return _T("ECG/EKG");
			break;

		case CHNL_TYPE_EEG_INTRACRANIAL: // intracranial EEG
		//case CHNL_TYPE_IEEG_CH = CHNL_TYPE_EEG_INTRACRANIAL, // intracranial EEG
			return _T("ECoG/iEEG");
			break;

		case CHNL_TYPE_EEG_STEREO:// intracranial EEG
		//case CHNL_TYPE_SEEG_CH = CHNL_TYPE_EEG_STEREO, // intracranial EEG
			return _T("sEEG");
			break;

		case CHNL_TYPE_EEG_AVERAGE: // EEG measuring channels 
			return _T("EEG Average");
			break;

		case CHNL_TYPE_EEG_FIDUC_Pt://fiducial points
		case CHNL_TYPE_BAD_EEG_SNSR://don' use it;
		case CHNL_TYPE_EEG_OVER_RANGE_FLAG: // EEG ADC Over range flags
		case CHNL_TYPE_ALL_EXG_END: //All electrical channels, such as scalp EEG, iEEG, SEEG, SEEG, EKG;
			return _T("EEG");
			break;


		case CHNL_TYPE_ADC:   //ADC amp channels from HLU or PIU (old electronics)
		//case CHNL_TYPE_ADC_AMP = CHNL_TYPE_ADC, // ADC amp channels from UPI/PIU 
			return _T("ADC");
			break;

		case CHNL_TYPE_DAC: //DAC channel from UPI or HLU ;//DAC channel from ECC or HLU
		case CHNL_TYPE_ADC_VOLT: // ADC volt channels from UPI //ADC volt channels from ECC
			return _T("CDA");
			break;

		case CHNL_TYPE_STIM: // Stimulus channel for MEG41 
		case CHNL_TYPE_STIM_ANALYOG: // Analog trigger channels
		case CHNL_TYPE_STIM_DIGITAL: // Digital trigger channels

		case CHNL_TYPE_BIO_CH:// Analog  channels
			return _T("Bio");
			break;
		case CHNL_TYPE_RESP_CH: // Digital  channels
			return _T("Respiration");
			break;
		case CHNL_TYPE_MISC_CH: // Digital  channels
			return _T("Misc");
			break;

		/** Quaternion channels for head position monitoring*/
		case CHNL_TYPE_QUAT_0: //   700                 /* Quaternion parameter q0; obsolete for unit quaternion */
		case CHNL_TYPE_QUAT_1: //   701                 /* Quaternion parameter q1; rotation */
		case CHNL_TYPE_QUAT_2: //   702                 /* Quaternion parameter q2; rotation */
		case CHNL_TYPE_QUAT_3: //   703                 /* Quaternion parameter q3; rotation */
		case CHNL_TYPE_QUAT_4: //   704                 /* Quaternion parameter q4; translation */
		case CHNL_TYPE_QUAT_5: //   705                 /* Quaternion parameter q5; translation */
		case CHNL_TYPE_QUAT_6: //   706                 /* Quaternion parameter q6; translation */
		case CHNL_TYPE_HPI_G: //    707                 /* Goodness-of-fit in continuous hpi */
			return _T("Head Position");
			break;	
		case CHNL_TYPE_HPI_ERR: //  708                 /* Estimation error in continuous hpi */
		case CHNL_TYPE_HPI_MOV: //  709                 /* Estimated head movement speed in continuous hpi */
			return _T("Head Position");
			break;

		case CHNL_TYPE_POSITION: // Unused now, could measure position and orientation of dipole 
		case CHNL_TYPE_HEADLOCATION_ANGLE: //!< Orientation of head localization field
		case CHNL_TYPE_HEADLOCATION_EXTRACT: //!< Extracted signal from each sensor of field generated by each localization coil
		case CHNL_TYPE_HEADLOCATION_FITERROR: //!< Fit error from each head localization head coil
			return _T("Head Position");
			break;
		
		/* new channel types introduced in aquarius below */
		case CHNL_TYPE_SYST: //_CH, //  900
		case CHNL_TYPE_IAS: //_CH, //   910
		case CHNL_TYPE_EXCI: //_CH, //  920
			return _T("System");
			break;

		//CHNL_TYPE_DIPOLE_WAVE_CH, //   1000	   /* Dipole time curve */ =CHNL_TYPE_DIPOLE_SOURCE 
		//CHNL_TYPE_GOODNESS_FIT,//_CH, //  1001	   /* Goodness of fit */

		case CHNL_TYPE_TIME: // Time ref coming from video channel 
		case CHNL_TYPE_TIME_SYSTEM: // System time showing elapsed time since trial started 
			return _T("Time");
			break;
		default:
			return _T("Other");

		//CHNL_TYPE_SUPP_CHNL = 3000, //!< Supplementary channels, MEGReset and EEG_AFLG

		//CHNL_TYPE_OTHER = 4000, // Any other type of sensor not mentioned,but is still valid 

		///* source, virtual sensor/electrode are in different data sets;
		//we keep them for importing data and back compatible only
		//*/

		//CHNL_TYPE_DIPOLE_SOURCE, // Dipole source data analysis// cross talk purposes

		//CHNL_TYPE_SAM_SNSR = 900, // SAM channel derived through data analysis
		//CHNL_TYPE_SAM_SNSR_NORMAL, // Normalized SAM channel derived through// cross talk purposes

		//CHNL_TYPE_VIRTUAL_EEG_CHNL,    // Virtual channel derived by combining 2 or  more physical EEG channels 
		//CHNL_TYPE_VIRTUAL_MEG_SNSR,    // Virtual channel derived by combining 2 or  more physical MEG channels 
		//CHNL_TYPE_VIRTUAL_SRC_SNSR,    // Virtual channel derived by computing source;

		}

}
