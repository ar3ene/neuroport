#include "stdafx.h"
#include "megsensor.h"
#include <math.h>

CMEGSensor::CMEGSensor(void)
	:m_nHdwMode(MESNS_HDW_MODE_NONE)
{
	m_hdwMode.pSquid = NULL;

	m_nGeomType = GEOM_MEG_SNSR;

	this->resetSensors();
}

CMEGSensor::~CMEGSensor(void)
{
	cleanHardwareType();
}

int CMEGSensor::resetSensors(void)
{
	//
 	this->m_nBkup = 0;
	this->m_sNameRaw = "SnsRaw";
	this->m_sNameShow = "SnsShow";
    //this->m_nGeomType = CHNL_TYPE_INVALID;
    this->m_nSnsrType = MSNS_COIL_TYPE_NONE;

	this->m_nSnsrIndex = 0; 
 	for(int i=0; i < 4; i++){
		m_dPos4[i] = 0;
		m_dOrn4[i] = 0;
		m_dLocalSphere4[i] = 0;

	}

	this->m_nIntOrder = 0;
	this->m_nW12Pts = 0;
	for (int i = 0; i < 12; i++) {
		this->m_dW12[i] = 0;
	}
	this->m_bW12Evaluat = false;

	switch (m_nHdwMode) {
		case MESNS_HDW_MODE_SQUID:
			if (m_hdwMode.pSquid) {
				m_hdwMode.pSquid->resetSensors();
			}
			break;
		case MESNS_HDW_MODE_OPM:
			if (m_hdwMode.pOpm) {
				m_hdwMode.pOpm->resetSensors();
			}
			break;
		default:
			;
	}
 
	return true;
}


int CMEGSensor::cleanHardwareType()
{
	switch (m_nHdwMode) {
		case MESNS_HDW_MODE_SQUID:
			if (m_hdwMode.pSquid) {
				delete m_hdwMode.pSquid;
			}
			m_hdwMode.pSquid = NULL;
			break;
		case MESNS_HDW_MODE_OPM:
			if (m_hdwMode.pOpm) {
				delete m_hdwMode.pOpm;
			}
			m_hdwMode.pOpm = NULL;
			break;
		default:
			m_hdwMode.pSquid = NULL;
	}
	m_nHdwMode = MESNS_HDW_MODE_NONE;

	return true;
}

int CMEGSensor::initSensorBasic(int nSnsHdwType, CString sNameRaw, CString sNameShow, int nNumCoils, int nNumTurns[3], double dArea[3], double dPos1[3], double dPos2[3], double dOrn1[3])
{
	if (-1 == nSnsHdwType) {
		nSnsHdwType = m_nHdwMode;
	} else {
		m_nHdwMode = nSnsHdwType;
	}
	this->m_sNameRaw = sNameRaw;
	this->m_sNameShow = sNameShow;
	switch (m_nHdwMode) {
		case MESNS_HDW_MODE_SQUID:
			if (!m_hdwMode.pSquid) {
				m_hdwMode.pSquid = new CMegSquidxj();
				if (!m_hdwMode.pSquid) return false;
			}
			if (m_hdwMode.pSquid) {
				this->m_hdwMode.pSquid->m_nTotalCoils = nNumCoils;
				for (int i = 0; i < 3; i++) {
					this->m_hdwMode.pSquid->m_megCoilWork[0].m_dPositionA4[i] = dPos1[i];
					this->m_hdwMode.pSquid->m_megCoilWork[1].m_dPositionA4[i] = dPos2[i];
				}
				this->m_hdwMode.pSquid->m_megCoilWork[0].m_nNumTurns = nNumTurns[0];
				this->m_hdwMode.pSquid->m_megCoilWork[1].m_nNumTurns = nNumTurns[1];
				this->m_hdwMode.pSquid->m_megCoilWork[0].m_dArea = dArea[0];
				this->m_hdwMode.pSquid->m_megCoilWork[1].m_dArea = dArea[1];
			}
			break;
		case MESNS_HDW_MODE_OPM:
			if (!m_hdwMode.pOpm) {
				m_hdwMode.pOpm = new CMegOpmxj();
				if (!m_hdwMode.pOpm) return false;
			}
			if (m_hdwMode.pOpm) {
				this->m_hdwMode.pOpm->m_nTotalOpms = nNumCoils;
				for (int i = 0; i < 3; i++) {
					this->m_hdwMode.pOpm->m_megOpmWork[0].m_dPositionA4[i] = dPos1[i];
					this->m_hdwMode.pOpm->m_megOpmWork[1].m_dPositionA4[i] = dPos2[i];
				}
				//this->m_hdwMode.pOpm->m_megOpmWork[0].m_nNumTurns = nNumTurns[0];
				//this->m_hdwMode.pOpm->m_megOpmWork[1].m_nNumTurns = nNumTurns[1];
				//this->m_hdwMode.pOpm->m_megOpmWork[0].m_dArea = dArea[0];
				//this->m_hdwMode.pOpm->m_megOpmWork[1].m_dArea = dArea[1];
			}
		default:
			;
	}

	return true;
}

int CMEGSensor::initSensorInfo(int nSnsHdwType, int nSnsrTypeIndex, int nOriginalRunNum, int nGradOrderNo, double dProperGain, double dQGain, double dIoGain, double dIoOffset)
{
	if (-1 == nSnsHdwType) {
		nSnsHdwType = m_nHdwMode;
	} else {
		m_nHdwMode = nSnsHdwType;
	}

	this->m_nSnsrType = nSnsrTypeIndex;

	switch (m_nHdwMode) {
		case MESNS_HDW_MODE_SQUID:
			if (!m_hdwMode.pSquid) {
				m_hdwMode.pSquid = new CMegSquidxj();
				if (!m_hdwMode.pSquid) return false;
			}
			if (m_hdwMode.pSquid) {
				this->m_hdwMode.pSquid->initSensorInfo(nOriginalRunNum, nGradOrderNo, dProperGain, dQGain, dIoGain, dIoOffset);
			}
			break;
		case MESNS_HDW_MODE_OPM:
			if (!m_hdwMode.pOpm) {
				m_hdwMode.pOpm = new CMegOpmxj();
				if (!m_hdwMode.pOpm) return false;
			}
			if (m_hdwMode.pOpm) {
				this->m_hdwMode.pOpm->initSensorInfo(nOriginalRunNum, nGradOrderNo, dProperGain, dQGain, dIoGain, dIoOffset);
			}
		default:
			;
	}
	return true;
	//this->m_nOriginRunNum = nOriginalRunNum;
	//this->m_nGradOrderNo = nGradOrderNo;
	//this->m_dProperGain = dProperGain;
	//this->m_dqGain = dQGain;
	//this->m_dIoGain = dIoGain;
	//this->m_dIoOffset = dIoOffset;
	//
	////link to MEG data reading;
	//this->m_dSnsGain = (m_dProperGain*m_dqGain*m_dIoGain);/// 100000000000000000.0; ; //change to fT; 10^18?;

}

int CMEGSensor::setBackup(void)
{
	return this->m_nBkup++;
}

CMegGrdBscxj* CMEGSensor::getBscSns()
{
	switch (m_nHdwMode) {
		case MESNS_HDW_MODE_SQUID:
			return m_hdwMode.pSquid;
			break;
		case MESNS_HDW_MODE_OPM:
			return m_hdwMode.pOpm;
		default:
			;
	}
	return NULL;

}

CBscMagSnsxj* CMEGSensor::getCoil(int nCoilID)
{

	switch (m_nHdwMode) {
		case MESNS_HDW_MODE_SQUID:
			if (m_hdwMode.pSquid) {
				if (-1 == nCoilID) {
					nCoilID = m_hdwMode.pSquid->m_nCurrentCoils;
				}
				if (nCoilID < 0) return NULL;
				if (nCoilID >= MAX_GRAD4SNS) return NULL;
				return &m_hdwMode.pSquid->m_megCoilWork[nCoilID];
			}
			break;
		case MESNS_HDW_MODE_OPM:
 			if (m_hdwMode.pOpm) {
				if (-1 == nCoilID) {
					nCoilID = m_hdwMode.pOpm->m_nCurrentOpm;
				}
				if (nCoilID < 0) return NULL;
				if (nCoilID >= MAX_GRAD4SNS) return NULL;
				return &m_hdwMode.pOpm->m_megOpmWork[nCoilID];
			}
		default:
			;
	}
	return NULL;

}

CBscMagSnsxj* CMEGSensor::getCoilWkHdDw(int nW0H1D2, int nCoilID)
{

	switch (m_nHdwMode) {
		case MESNS_HDW_MODE_SQUID:
			if (m_hdwMode.pSquid) {
				if (-1 == nCoilID) {
					nCoilID = m_hdwMode.pSquid->m_nCurrentCoils;
				}
				if (nCoilID < 0) return NULL;
				if (nCoilID >= MAX_GRAD4SNS) return NULL;
				switch (nW0H1D2) {
					case 0:
						return &m_hdwMode.pSquid->m_megCoilWork[nCoilID];
						break;
					case 1:
						return &m_hdwMode.pSquid->m_megCoilHead[nCoilID];
						break;
					case 2:
						return &m_hdwMode.pSquid->m_megCoilDewa[nCoilID];
						break;
					default:
						return NULL;
				}
			}
			break;
		case MESNS_HDW_MODE_OPM:
 			if (m_hdwMode.pOpm) {
				if (-1 == nCoilID) {
					nCoilID = m_hdwMode.pOpm->m_nCurrentOpm;
				}
				if (nCoilID < 0) return NULL;
				if (nCoilID >= MAX_GRAD4SNS) return NULL;
				switch (nW0H1D2) {
					case 0:
						return &m_hdwMode.pOpm->m_megOpmWork[nCoilID];
						break;
					case 1:
						return &m_hdwMode.pOpm->m_megOpmHead[nCoilID];
						break;
					case 2:
						return &m_hdwMode.pOpm->m_megOpmDewa[nCoilID];
						break;
					default:
						return NULL;
				}				
			}
		default:
			;
	}
	return NULL;

}

int CMEGSensor::getTotalCoils(void)
{

	switch (m_nHdwMode) {
		case MESNS_HDW_MODE_SQUID:
			if (m_hdwMode.pSquid){
				return m_hdwMode.pSquid->m_nTotalCoils;
			}
			break;
		case MESNS_HDW_MODE_OPM:
			if (m_hdwMode.pOpm) {
				return m_hdwMode.pOpm->m_nTotalOpms;
			}
		default:
			;
	}

	return -1;
 }

int CMEGSensor::getCurrentCoilID(void)
{

	switch (m_nHdwMode) {
		case MESNS_HDW_MODE_SQUID:
			if (m_hdwMode.pSquid){
				return m_hdwMode.pSquid->m_nCurrentCoils;
			}
			break;
		case MESNS_HDW_MODE_OPM:
			if (m_hdwMode.pOpm) {
				return m_hdwMode.pOpm->m_nCurrentOpm;
			}
		default:
			;
	}

	return -1;
 }
 int CMEGSensor::setCurrentCoilID(int nGrd)
{
	if ((nGrd < 0) || (nGrd >= MAX_GRAD4SNS)) {
		nGrd = 0;
	}
	switch (m_nHdwMode) {
		case MESNS_HDW_MODE_SQUID:
			if (m_hdwMode.pSquid){
				m_hdwMode.pSquid->m_nCurrentCoils = nGrd;
 				return m_hdwMode.pSquid->m_nCurrentCoils;
			}
			break;
		case MESNS_HDW_MODE_OPM:
			if (m_hdwMode.pOpm) {
				m_hdwMode.pOpm->m_nCurrentOpm = nGrd;
				return m_hdwMode.pOpm->m_nCurrentOpm;
			}
		default:
			;
	}

	return -1;
 }
double CMEGSensor::sensorGain(void)
{

	switch (m_nHdwMode) {
		case MESNS_HDW_MODE_SQUID:
			if (m_hdwMode.pSquid) {
				m_hdwMode.pSquid->m_dSnsGain = (m_hdwMode.pSquid->m_dProperGain*m_hdwMode.pSquid->m_dqGain*m_hdwMode.pSquid->m_dIoGain);
				return m_hdwMode.pSquid->m_dSnsGain;
			}
			break;
		case MESNS_HDW_MODE_OPM:
			if (m_hdwMode.pOpm) {
				m_hdwMode.pOpm->m_dSnsGain = (m_hdwMode.pOpm->m_dProperGain*m_hdwMode.pOpm->m_dqGain*m_hdwMode.pOpm->m_dIoGain);
				return m_hdwMode.pOpm->m_dSnsGain;
			}
		default:
			;
	}
	
	return 1.0;
}

double CMEGSensor::sensorNeuromag2Ctf(BOOL bIsPlanarGrad)
{

	switch (m_nHdwMode) {
		case MESNS_HDW_MODE_SQUID:
			if (m_hdwMode.pSquid) {
				double fiff2ctf = (m_hdwMode.pSquid->m_dPolarity*m_hdwMode.pSquid->m_dSnsGain*m_hdwMode.pSquid->m_dqGain*m_hdwMode.pSquid->m_dIoGain);

				if (bIsPlanarGrad) {
					fiff2ctf *= 0.04;//experimental; m_megCoilHead[0].m_dBaseLine;
				}

				return fiff2ctf;
				//m_hdwMode.pSquid->m_dSnsGain = (m_hdwMode.pSquid->m_dProperGain*m_hdwMode.pSquid->m_dqGain*m_hdwMode.pSquid->m_dIoGain);
				//return m_hdwMode.pSquid->m_dSnsGain;
			}
			break;
		case MESNS_HDW_MODE_OPM:
			if (m_hdwMode.pOpm) {
				double fiff2ctf = (m_hdwMode.pOpm->m_dPolarity*m_hdwMode.pOpm->m_dSnsGain*m_hdwMode.pOpm->m_dqGain*m_hdwMode.pOpm->m_dIoGain);

				if (bIsPlanarGrad) {
					fiff2ctf *= 0.04;//experimental; m_megCoilHead[0].m_dBaseLine;
				}

				return fiff2ctf;
			}
		default:
			;
	}

	return 1.0;

	//this->m_dAcqGain = (this->m_dProperGain*this->m_dqGain)/this->m_dGainRatio;
	//double fiff2ctf = (this->m_dPolarity*this->m_dProperGain*this->m_dqGain*this->m_dIoGain);
}

double CMEGSensor::getSensorGain(void)
{
	switch (m_nHdwMode) {
		case MESNS_HDW_MODE_SQUID:
			if (m_hdwMode.pSquid) {
				return m_hdwMode.pSquid->m_dSnsGain;
			}
			break;
		case MESNS_HDW_MODE_OPM:
			if (m_hdwMode.pOpm) {
				return m_hdwMode.pOpm->m_dSnsGain;
			}
		default:
			;
	}

	return 1.0;
	//return m_dSnsGain;
}

CString CMEGSensor::getSensorTypeName(void)
{
	//CString s;
	switch(this->m_nSnsrType){
	case CHNL_TYPE_MEG_REF: // MEG sensors located above the helmet:// measures background noise 
		return _T("MEG_REF");
		break;
	case CHNL_TYPE_MEG_REF1: 
		return _T("MEG_REF1");
		break;
	case CHNL_TYPE_MEG_REF2:
		return _T("MEG_REF2");
		break;
	case CHNL_TYPE_MEG_REF3: 
		return _T("MEG_REF3");
		break;

	case CHNL_TYPE_MEG_SNSR: // MEG sensors located in the helmet: measures // head and background noise
		return _T("MEG_SNSR");
		break;
	case CHNL_TYPE_MEG_SNSR1: 
		return _T("MEG_SNSR1");
		break;
	case CHNL_TYPE_MEG_SNSR2: 
		return _T("MEG_SNSR2");
		break;
	case CHNL_TYPE_MEG_SNSR3: 
		return _T("MEG_SNSR3");
		break;
	case CHNL_TYPE_MEG_RESET: // MEG resets - counts sensor jumps/resets for// cross talk purposes
		return _T("MEG_RESET");
		break;

	case CHNL_TYPE_EEG_REF: // EEG unipolar sensors that are not on the // scalp 
		return _T("EEG_REF");
		break;
	case CHNL_TYPE_EEG_SNSR: // EEG unipolar sensors that are on the scalp 
		return _T("EEG_SNSR");
		break;
	case CHNL_TYPE_EEG_BIPOLAR: // EEG bipolar sensor: that will not be on the// scalp
		return _T("EEG_BIPOLAR");
		break;
	case CHNL_TYPE_EEG_OVER_RANGE_FLAG: // EEG ADC Over range flags
		return _T("EEG_OVER_RANGE_FLAG");
		break;


	case CHNL_TYPE_ADC: 
		return _T("ADC");
		break;
	//case eADCAmpRef://eADCAmpRef = eADCRef: // ADC amp channels from UPI/PIU 
		//nST = CHNL_TYPE_ADC_AMP;
	//	break;
	case CHNL_TYPE_DAC: // DAC channel from UPI or HLU 
		return _T("DAC");
		break;
	case CHNL_TYPE_ADC_VOLT: // ADC volt channels from UPI 
		return _T("ADC_VOLT");
		break;


	case CHNL_TYPE_STIM: // Stimulus channel for MEG41 
		return _T("STIM");
		break;
	case CHNL_TYPE_STIM_ANALYOG: // Analog trigger channels
		return _T("STIM_ANALYOG");
		break;
	case CHNL_TYPE_STIM_DIGITAL: // Digital trigger channels
		return _T("STIM_DIGITAL");
		break;


	case CHNL_TYPE_TIME: // Time ref coming from video channel 
		return _T("TIME");
		break;
	case CHNL_TYPE_TIME_SYSTEM: // System time showing elapsed time since trial // started 
		return _T("TIME_SYSTEM");
		break;

	case CHNL_TYPE_POSITION: // Unused now: could measure position and // orientation of dipole 
		return _T("POSITION");
		break;


	case CHNL_TYPE_HEADLOCATION_ANGLE: // //!< Orientation of head localization field
		return _T("HEADLOCATION_ANGLE");
		break;
	case CHNL_TYPE_HEADLOCATION_EXTRACT: // < Extracted signal from each sensor of field generated by each localization coil
		return _T("HEADLOCATION_EXTRACT");
		break;
	case CHNL_TYPE_HEADLOCATION_FITERROR:// !< Fit error from each head localization head coil
		return _T("HEADLOCATION_FITERROR");
		break;

	case CHNL_TYPE_OTHER: // Any other type of sensor not mentioned:but// is still valid 
		return _T("OTHER");
		break;

	case CHNL_TYPE_INVALID:// An invalid sensor 
		return _T("INVALID");
		break;

	case CHNL_TYPE_DIPOLE_SOURCE: // Dipole source
		return _T("DIPOLE_SOURCE");
		break;
 	case CHNL_TYPE_SAM_SNSR: // SAM channel derived through data analysis
		return _T("SAM_SNSR");
		break;
	case CHNL_TYPE_SAM_SNSR_NORMAL: // Normalized SAM channel derived through// data analysis
		return _T("SAM_SNSR_NORMAL");
		break;
	case CHNL_TYPE_VIRTUAL_MEG_SNSR:// Virtual channel derived by combining 2 or  // more physical channels 
		return _T("VIRTUAL_SNSR");
		break;
	default:
		return _T("Unknown");
	}
	return _T("Non");
}

CString CMEGSensor::getSensorCoilTypeName(void)
{
	switch (m_nHdwMode) {
		case MESNS_HDW_MODE_SQUID:
			if (m_hdwMode.pSquid) {
				switch (m_hdwMode.pSquid->m_megCoilWork[0].m_nCoilShapeType) {
					case COIL_SHAP_CIRCULAR:
						return _T("Circle");
						break;
					case COIL_SHAP_SQUARE:
						return _T("Square");
				}
				return _T("Unknown");
			}
			break;
		case MESNS_HDW_MODE_OPM:
			if (m_hdwMode.pOpm) {
				switch (m_hdwMode.pOpm->m_megOpmWork[0].m_nOpmShapeType) {
					case COIL_SHAP_CIRCULAR:
						return _T("Circle");
						break;
					case COIL_SHAP_SQUARE:
						return _T("Square");
				}
				return _T("Unknown");
			}
		default:
			;
	}

	return _T("None");

}

int CMEGSensor::setHeadLocalizationCoil2work(int nIndex)
{
	if(nIndex < 0) return false;
	if(nIndex >= MAX_GRAD4SNS) return false;
	switch (m_nHdwMode) {
		case MESNS_HDW_MODE_SQUID:
			if (m_hdwMode.pSquid) {
				for (int i = 0; i < MAX_GRAD4SNS; i++) {
					m_hdwMode.pSquid->m_megCoilWork[i] = m_hdwMode.pSquid->m_megCoilHead[i];
					m_hdwMode.pSquid->m_megCoilWork[i].orient2DirXYZW_VctXYRD();
				}
			}
			break;
		case MESNS_HDW_MODE_OPM:
			if (m_hdwMode.pOpm) {
				for (int i = 0; i < MAX_GRAD4SNS; i++) {
					m_hdwMode.pOpm->m_megOpmWork[i] = m_hdwMode.pOpm->m_megOpmHead[i];
					m_hdwMode.pOpm->m_megOpmWork[i].orient2DirXYZW_VctXYRD();
				}
			}
		default:
			;
	}


	return true;

}

int CMEGSensor::setCoilsHead2work()
{
	switch (m_nHdwMode) {
		case MESNS_HDW_MODE_SQUID:
			if (m_hdwMode.pSquid) {
				for (int i = 0; i < MAX_GRAD4SNS; i++) {
					m_hdwMode.pSquid->m_megCoilWork[i] = m_hdwMode.pSquid->m_megCoilHead[i];
					m_hdwMode.pSquid->m_megCoilWork[i].orient2DirXYZW_VctXYRD();//mainly coil orientation or direction;
					m_hdwMode.pSquid->m_megCoilWork[i].getMagApha();             //areas and turn;
				}
			}
			break;
		case MESNS_HDW_MODE_OPM:
			if (m_hdwMode.pOpm) {
				for (int i = 0; i < MAX_GRAD4SNS; i++) {
					m_hdwMode.pOpm->m_megOpmWork[i] = m_hdwMode.pOpm->m_megOpmHead[i];
					m_hdwMode.pOpm->m_megOpmWork[i].orient2DirXYZW_VctXYRD();//mainly coil orientation or direction;
					m_hdwMode.pOpm->m_megOpmWork[i].getMagApha();             //areas and turn;
				}
			}
		default:
			ASSERT(false);
			AfxMessageBox(_T("Sensor hardware type is unknown: SQUID or OPM?")) ;
	}
  	return true;
 
}
 
int CMEGSensor::setCoilsDewar2work(void)
{
	switch (m_nHdwMode) {
		case MESNS_HDW_MODE_SQUID:
			if (m_hdwMode.pSquid) {
				for (int i = 0; i < MAX_GRAD4SNS; i++) {
					m_hdwMode.pSquid->m_megCoilWork[i] = m_hdwMode.pSquid->m_megCoilDewa[i];
					m_hdwMode.pSquid->m_megCoilWork[i].orient2DirXYZW_VctXYRD();//mainly coil orientation or direction;
					m_hdwMode.pSquid->m_megCoilWork[i].getMagApha();             //areas and turn;
				}
			}
			break;
		case MESNS_HDW_MODE_OPM:
			if (m_hdwMode.pOpm) {
				for (int i = 0; i < MAX_GRAD4SNS; i++) {
					m_hdwMode.pOpm->m_megOpmWork[i] = m_hdwMode.pOpm->m_megOpmDewa[i];
					m_hdwMode.pOpm->m_megOpmWork[i].orient2DirXYZW_VctXYRD();//mainly coil orientation or direction;
					m_hdwMode.pOpm->m_megOpmWork[i].getMagApha();             //areas and turn;
				}
			}
		default:
			;
	}

 	return true;
}


int CMEGSensor::getGradOrderNo(void)
{
	switch (m_nHdwMode) {
		case MESNS_HDW_MODE_SQUID:
			if (m_hdwMode.pSquid) {
				return m_hdwMode.pSquid->m_nGradOrderNo;
			}
			break;
		case MESNS_HDW_MODE_OPM:
			if (m_hdwMode.pOpm) {
				return m_hdwMode.pOpm->m_nGradOrderNo;
			}
		default:
			;
	}
	return 0;// this->m_nGradOrderNo;
}

int CMEGSensor::setGradOrderNo(int nGradOrderNo)
{
	switch (m_nHdwMode) {
		case MESNS_HDW_MODE_SQUID:
			if (m_hdwMode.pSquid) {
				int nOld = m_hdwMode.pSquid->m_nGradOrderNo;
				m_hdwMode.pSquid->m_nGradOrderNo = nGradOrderNo;

				return nOld;
			}
			break;
		case MESNS_HDW_MODE_OPM:
			if (m_hdwMode.pOpm) {
				int nOld = m_hdwMode.pOpm->m_nGradOrderNo;
				m_hdwMode.pOpm->m_nGradOrderNo = nGradOrderNo;

				return nOld;
			}
		default:
			;
	}

	return 0;//
	//int nOld = this->m_nGradOrderNo;
	//this->m_nGradOrderNo = nGradOrderNo;

	//return nOld;
}

CString CMEGSensor::getSensorName(void)
{
	return this->m_sNameShow;
}

int CMEGSensor::setRealIdealCoefMode(bool bRealCoef)
{
	switch (m_nHdwMode) {
		case MESNS_HDW_MODE_SQUID:
			if (m_hdwMode.pSquid) {
				bool bOld = m_hdwMode.pSquid->m_bRealCoefficient;
				m_hdwMode.pSquid->m_bRealCoefficient = bRealCoef;
				return bOld;
			}
			break;
		case MESNS_HDW_MODE_OPM:
			if (m_hdwMode.pOpm) {
				bool bOld = m_hdwMode.pOpm->m_bRealCoefficient;
				m_hdwMode.pOpm->m_bRealCoefficient = bRealCoef;
				return bOld;
			}
		default:
			;
	}

	return true;
}

bool CMEGSensor::getRealIdealCoefMode(void)
{
	switch (m_nHdwMode) {
		case MESNS_HDW_MODE_SQUID:
			if (m_hdwMode.pSquid) {
 				return m_hdwMode.pSquid->m_bRealCoefficient;
 			}
			break;
		case MESNS_HDW_MODE_OPM:
			if (m_hdwMode.pOpm) {
				return m_hdwMode.pOpm->m_bRealCoefficient;
			}
		default:
			;
	}
	return true;
}

bool CMEGSensor::getAdaptiveBalance(void)
{
	switch (m_nHdwMode) {
		case MESNS_HDW_MODE_SQUID:
			if (m_hdwMode.pSquid) {
				return m_hdwMode.pSquid->m_bAdaptiveBalance;
			}
			break;
		case MESNS_HDW_MODE_OPM:
			if (m_hdwMode.pOpm) {
				return m_hdwMode.pOpm->m_bAdaptiveBalance;
			}
		default:
			;
	}
	return true;

}

int CMEGSensor::setAdaptiveBalance(bool bAdaptiveBalance)
{
	switch (m_nHdwMode) {
		case MESNS_HDW_MODE_SQUID:
			if (m_hdwMode.pSquid) {
				bool bOld = m_hdwMode.pSquid->m_bAdaptiveBalance;
				m_hdwMode.pSquid->m_bAdaptiveBalance = bAdaptiveBalance;

				return bOld;
			}
			break;
		case MESNS_HDW_MODE_OPM:
			if (m_hdwMode.pOpm) {
				bool bOld = m_hdwMode.pOpm->m_bAdaptiveBalance;
				m_hdwMode.pOpm->m_bAdaptiveBalance = bAdaptiveBalance;

				return bOld;
			}
		default:
			;
	}
	return true;
}

double* CMEGSensor::getLocSphP(void)
{
	return this->m_dLocalSphere4;
}

int CMEGSensor::setSnsPos(int nSnsHdwType, int nGrd, double dPosX, double dPosY, double dPosZ)
{
	//check 
	if (-1 == nSnsHdwType) {
		nSnsHdwType = m_nHdwMode;
	} else {
		m_nHdwMode = nSnsHdwType;
	}


	switch (m_nHdwMode) {
		case MESNS_HDW_MODE_SQUID:
			if (!m_hdwMode.pSquid) {
				m_hdwMode.pSquid = new CMegSquidxj();
				if (!m_hdwMode.pSquid) return false;
			}
			if (m_hdwMode.pSquid) {
				if (-1 == nGrd) {
					nGrd = m_hdwMode.pSquid->m_nCurrentCoils;
				}
				if ((nGrd < 0) || (nGrd >= MAX_GRAD4SNS)) {
					nGrd = 0;
				}			
				this->m_hdwMode.pSquid->m_megCoilWork[nGrd].m_dPositionA4[0] = dPosX;
				this->m_hdwMode.pSquid->m_megCoilWork[nGrd].m_dPositionA4[1] = dPosY;
				this->m_hdwMode.pSquid->m_megCoilWork[nGrd].m_dPositionA4[2] = dPosZ;
				m_hdwMode.pSquid->m_nCurrentCoils = nGrd;
			}
			break;
		case MESNS_HDW_MODE_OPM:
			if (!m_hdwMode.pOpm) {
				m_hdwMode.pOpm = new CMegOpmxj();
				if (!m_hdwMode.pOpm) return false;
			}
			if (m_hdwMode.pOpm) {
				if (-1 == nGrd) {
					nGrd = m_hdwMode.pOpm->m_nCurrentOpm;
				}
				if ((nGrd < 0) || (nGrd >= MAX_GRAD4SNS)) {
					nGrd = 0;
				}	
				this->m_hdwMode.pOpm->m_megOpmWork[nGrd].m_dPositionA4[0] = dPosX;
				this->m_hdwMode.pOpm->m_megOpmWork[nGrd].m_dPositionA4[1] = dPosY;
				this->m_hdwMode.pOpm->m_megOpmWork[nGrd].m_dPositionA4[2] = dPosZ;
				m_hdwMode.pOpm->m_nCurrentOpm = nGrd;
			}
		default:
			;
	}

	return true;
}

int CMEGSensor::setSnsOrn(int nSnsHdwType, int nGrd, double dOrnX, double dOrnY, double dOrnZ)
{
	//check 
	if (-1 == nSnsHdwType) {
		nSnsHdwType = m_nHdwMode;
	} else {
		m_nHdwMode = nSnsHdwType;
	}

	switch (m_nHdwMode) {
		case MESNS_HDW_MODE_SQUID:
			if (!m_hdwMode.pSquid) {
				m_hdwMode.pSquid = new CMegSquidxj();
				if (!m_hdwMode.pSquid) return false;
			}
			if (m_hdwMode.pSquid) {
				if (-1 == nGrd) {
					nGrd = m_hdwMode.pSquid->m_nCurrentCoils;
				}
				if ((nGrd < 0) || (nGrd >= MAX_GRAD4SNS)) {
					nGrd = 0;
				}
				this->m_hdwMode.pSquid->m_megCoilWork[nGrd].m_dOrientA4[0] = dOrnX;
				this->m_hdwMode.pSquid->m_megCoilWork[nGrd].m_dOrientA4[1] = dOrnY;
				this->m_hdwMode.pSquid->m_megCoilWork[nGrd].m_dOrientA4[2] = dOrnZ;
				m_hdwMode.pSquid->m_nCurrentCoils = nGrd;

			}
			break;
		case MESNS_HDW_MODE_OPM:
			if (!m_hdwMode.pOpm) {
				m_hdwMode.pOpm = new CMegOpmxj();
				if (!m_hdwMode.pOpm) return false;
			}
			if (m_hdwMode.pOpm) {
				if (-1 == nGrd) {
					nGrd = m_hdwMode.pOpm->m_nCurrentOpm;
				}
				if ((nGrd < 0) || (nGrd >= MAX_GRAD4SNS)) {
					nGrd = 0;
				}
				this->m_hdwMode.pOpm->m_megOpmWork[nGrd].m_dOrientA4[0] = dOrnX;
				this->m_hdwMode.pOpm->m_megOpmWork[nGrd].m_dOrientA4[1] = dOrnY;
				this->m_hdwMode.pOpm->m_megOpmWork[nGrd].m_dOrientA4[2] = dOrnZ;
				m_hdwMode.pOpm->m_nCurrentOpm = nGrd;

			}
		default:
			;
	}

	return true;
}

int CMEGSensor::getSnsPos(int nSnsHdwType, int nGrd, double &dPosX, double &dPosY, double &dPosZ)
{
	//check 
	if (-1 == nSnsHdwType) {
		nSnsHdwType = m_nHdwMode;
	} else {
		m_nHdwMode = nSnsHdwType;
	}

	switch (m_nHdwMode) {
		case MESNS_HDW_MODE_SQUID:
			if (!m_hdwMode.pSquid) {
				m_hdwMode.pSquid = new CMegSquidxj();
				if (!m_hdwMode.pSquid) return false;
			}
			if (m_hdwMode.pSquid) {
				if (-1 == nGrd) {
					nGrd = m_hdwMode.pSquid->m_nCurrentCoils;
				}
				if ((nGrd < 0) || (nGrd >= MAX_GRAD4SNS)) {
					nGrd = 0;
				}
				dPosX = this->m_hdwMode.pSquid->m_megCoilWork[nGrd].m_dPositionA4[0];
				dPosY = this->m_hdwMode.pSquid->m_megCoilWork[nGrd].m_dPositionA4[1];
				dPosZ = this->m_hdwMode.pSquid->m_megCoilWork[nGrd].m_dPositionA4[2];
			}
			break;
		case MESNS_HDW_MODE_OPM:
			if (!m_hdwMode.pOpm) {
				m_hdwMode.pOpm = new CMegOpmxj();
				if (!m_hdwMode.pOpm) return false;
			}
			if (m_hdwMode.pOpm) {
				if (-1 == nGrd) {
					nGrd = m_hdwMode.pOpm->m_nCurrentOpm;
				}
				if ((nGrd < 0) || (nGrd >= MAX_GRAD4SNS)) {
					nGrd = 0;
				}
				dPosX = this->m_hdwMode.pOpm->m_megOpmWork[nGrd].m_dPositionA4[0];
				dPosY = this->m_hdwMode.pOpm->m_megOpmWork[nGrd].m_dPositionA4[1];
				dPosZ = this->m_hdwMode.pOpm->m_megOpmWork[nGrd].m_dPositionA4[2];

			}
		default:
			;
	}

	return true;
}

int CMEGSensor::getSnsOrn(int nSnsHdwType, int nGrd, double &dDirX, double &dDirY, double &dDirZ)
{
	//check 
	if (-1 == nSnsHdwType) {
		nSnsHdwType = m_nHdwMode;
	} else {
		m_nHdwMode = nSnsHdwType;
	}

	switch (m_nHdwMode) {
		case MESNS_HDW_MODE_SQUID:
			if (!m_hdwMode.pSquid) {
				m_hdwMode.pSquid = new CMegSquidxj();
				if (!m_hdwMode.pSquid) return false;
			}
			if (m_hdwMode.pSquid) {
				if (-1 == nGrd) {
					nGrd = m_hdwMode.pSquid->m_nCurrentCoils;
				}
				if ((nGrd < 0) || (nGrd >= MAX_GRAD4SNS)) {
					nGrd = 0;
				}
				dDirX = this->m_hdwMode.pSquid->m_megCoilWork[nGrd].m_dOrientA4[0];
				dDirY = this->m_hdwMode.pSquid->m_megCoilWork[nGrd].m_dOrientA4[1];
				dDirZ = this->m_hdwMode.pSquid->m_megCoilWork[nGrd].m_dOrientA4[2];
			}
			break;
		case MESNS_HDW_MODE_OPM:
			if (!m_hdwMode.pOpm) {
				m_hdwMode.pOpm = new CMegOpmxj();
				if (!m_hdwMode.pOpm) return false;
			}
			if (m_hdwMode.pOpm) {
				if (-1 == nGrd) {
					nGrd = m_hdwMode.pOpm->m_nCurrentOpm;
				}
				if ((nGrd < 0) || (nGrd >= MAX_GRAD4SNS)) {
					nGrd = 0;
				}
				dDirX = this->m_hdwMode.pOpm->m_megOpmWork[nGrd].m_dOrientA4[0];
				dDirY = this->m_hdwMode.pOpm->m_megOpmWork[nGrd].m_dOrientA4[1];
				dDirZ = this->m_hdwMode.pOpm->m_megOpmWork[nGrd].m_dOrientA4[2];

			}
		default:
			;
	}

	return true;
}

int CMEGSensor::getSnsNmlDir(int nSnsHdwType, int nGrd, double &dDirX, double &dDirY, double &dDirZ)
{
	//check 
	if (-1 == nSnsHdwType) {
		nSnsHdwType = m_nHdwMode;
	} else {
		m_nHdwMode = nSnsHdwType;
	}
	if ((nGrd < 0) || (nGrd >= MAX_GRAD4SNS)) {
		nGrd = 0;
	}

	switch (m_nHdwMode) {
		case MESNS_HDW_MODE_SQUID:
			if (!m_hdwMode.pSquid) {
				m_hdwMode.pSquid = new CMegSquidxj();
				if (!m_hdwMode.pSquid) return false;
			}
			if (m_hdwMode.pSquid) {
 				this->m_hdwMode.pSquid->m_megCoilWork[nGrd].getNmlDirXYZ(dDirX, dDirY, dDirZ);
			}
			break;
		case MESNS_HDW_MODE_OPM:
			if (!m_hdwMode.pOpm) {
				m_hdwMode.pOpm = new CMegOpmxj();
				if (!m_hdwMode.pOpm) return false;
			}
			if (m_hdwMode.pOpm) {
				this->m_hdwMode.pOpm->m_megOpmWork[nGrd].getNmlDirXYZ(dDirX, dDirY, dDirZ);
			}
		default:
			;
	}

	return true;
}


double CMEGSensor::getSnsGainCtf()
{
	switch (m_nHdwMode) {
		case MESNS_HDW_MODE_SQUID:
			if (m_hdwMode.pSquid) {
				double signM = fabs(m_hdwMode.pSquid->m_dProperGain) / m_hdwMode.pSquid->m_dProperGain;
				ASSERT((fabs(signM) > 0.01));

				return signM;
			}
			break;
		case MESNS_HDW_MODE_OPM:
			if (m_hdwMode.pOpm) {
 				return 1.0;
			}
		default:
			;
	}
	return 1.0;
}


int CMEGSensor::isAxialGrad()
{
	switch (m_nHdwMode) {
		case MESNS_HDW_MODE_SQUID:
			if (m_hdwMode.pSquid) {

				// An axial gradiometer has exactly 2 coils. The coil orientation and the baseline vector
				// parallel to each other. Assume both coils have same orientation.

				if (getTotalCoils() != 2) {
					return false;
				}

				//1. get vector of the two coils;
				double bv[3];
				const double* cb = m_hdwMode.pSquid->m_megCoilDewa[0].getPosP4();
				const double* ce = m_hdwMode.pSquid->m_megCoilDewa[1].getPosP4();
				for (int i = 0; i < 3; i++) {
					bv[i] = ce[i] - cb[i];
				}

				//2. get unit vector 
				double m = sqrt(bv[0] * bv[0] + bv[1] * bv[1] + bv[2] * bv[2]);
				if (fabs(m) > 0.0) {
					for (int i = 0; i < 3; i++) {
						bv[i] = bv[i] / m;
					}
				}

				//3. compute the dot of the position vector and orientation;
				double* ori = m_hdwMode.pSquid->m_megCoilDewa[0].getOriP4();
				double dot = bv[0] * ori[0] + bv[1] * ori[1] + bv[2] * ori[2];

				return (fabs(1.0 - fabs(dot)) < 0.00001 ? true : false);
			}
			break;
		case MESNS_HDW_MODE_OPM:
			if (m_hdwMode.pOpm) {
				return true;
			}
		default:
			;
	}
	return false;
}


double CMEGSensor::getCoilBaseLine()
{
	switch (m_nHdwMode) {
		case MESNS_HDW_MODE_SQUID:
			if (m_hdwMode.pSquid) {
				if (getTotalCoils() != 2) {
					return 0.0;
				}

				//1. get vector of the two coils;
				double bv[3];
				const double* cb = m_hdwMode.pSquid->m_megCoilDewa[0].getPosP4();
				const double* ce = m_hdwMode.pSquid->m_megCoilDewa[1].getPosP4();
				for (int i = 0; i < 3; i++) {
					bv[i] = ce[i] - cb[i];
				}

				//2. get actualBaseline  
				double actualBaseline = sqrt(bv[0] * bv[0] + bv[1] * bv[1] + bv[2] * bv[2]);

				return actualBaseline;
 			}
			break;
		case MESNS_HDW_MODE_OPM:
			if (m_hdwMode.pOpm) {
				return 1.0;
			}
		default:
			;
	}
	return 1.0;
}

int CMEGSensor::isW12Evaluate()
{
	return m_bW12Evaluat;

	//switch (m_nHdwMode) {
	//	case MESNS_HDW_MODE_SQUID:
	//		if (m_hdwMode.pSquid) {
	//			return m_hdwMode.pSquid->m_bW12Evaluat;
	//		}
	//		break;
	//	case MESNS_HDW_MODE_OPM:
	//		if (m_hdwMode.pOpm) {
	//			return m_hdwMode.pOpm->m_bW12Evaluat;
	//		}
	//	default:
	//		;
	//}
	//return true;
}

int CMEGSensor::setAcqSnsParam(int nSnsHdwType, int nGrd, MEG_OPM_NAME_POS_TYPE* pPox, BOOL bStd, BOOL bHead, BOOL bWork, BOOL bSns)
{
	ASSERT(pPox);

	//check 
	if (-1 == nSnsHdwType) {
		nSnsHdwType = m_nHdwMode;
	} else {
		m_nHdwMode = nSnsHdwType;
	}
	if ((nGrd < 0) || (nGrd >= MAX_GRAD4SNS)) {
		nGrd = 0;
	}

	m_sNameRaw = m_sNameShow = pPox->sName;

	switch (m_nHdwMode) {
		case MESNS_HDW_MODE_SQUID:
			if (!m_hdwMode.pSquid) {
				m_hdwMode.pSquid = new CMegSquidxj();
				if (!m_hdwMode.pSquid) return false;
			}
			if (m_hdwMode.pSquid) {
				if (bStd) {
					this->m_hdwMode.pSquid->m_megCoilDewa[nGrd].m_dPositionA4[0] = pPox->dPosX;
					this->m_hdwMode.pSquid->m_megCoilDewa[nGrd].m_dPositionA4[1] = pPox->dPosY;
					this->m_hdwMode.pSquid->m_megCoilDewa[nGrd].m_dPositionA4[2] = pPox->dPosZ;
					this->m_hdwMode.pSquid->m_megCoilDewa[nGrd].m_dOrientA4[0] = pPox->dOrnX;
					this->m_hdwMode.pSquid->m_megCoilDewa[nGrd].m_dOrientA4[1] = pPox->dOrnY;
					this->m_hdwMode.pSquid->m_megCoilDewa[nGrd].m_dOrientA4[2] = pPox->dOrnZ;
				}
				if (bHead) {
					this->m_hdwMode.pSquid->m_megCoilHead[nGrd].m_dPositionA4[0] = pPox->dPosX;
					this->m_hdwMode.pSquid->m_megCoilHead[nGrd].m_dPositionA4[1] = pPox->dPosY;
					this->m_hdwMode.pSquid->m_megCoilHead[nGrd].m_dPositionA4[2] = pPox->dPosZ;
					this->m_hdwMode.pSquid->m_megCoilHead[nGrd].m_dOrientA4[0] = pPox->dOrnX;
					this->m_hdwMode.pSquid->m_megCoilHead[nGrd].m_dOrientA4[1] = pPox->dOrnY;
					this->m_hdwMode.pSquid->m_megCoilHead[nGrd].m_dOrientA4[2] = pPox->dOrnZ;
				}
				if (bWork) {
					this->m_hdwMode.pSquid->m_megCoilWork[nGrd].m_dPositionA4[0] = pPox->dPosX;
					this->m_hdwMode.pSquid->m_megCoilWork[nGrd].m_dPositionA4[1] = pPox->dPosY;
					this->m_hdwMode.pSquid->m_megCoilWork[nGrd].m_dPositionA4[2] = pPox->dPosZ;
					this->m_hdwMode.pSquid->m_megCoilWork[nGrd].m_dOrientA4[0] = pPox->dOrnX;
					this->m_hdwMode.pSquid->m_megCoilWork[nGrd].m_dOrientA4[1] = pPox->dOrnY;
					this->m_hdwMode.pSquid->m_megCoilWork[nGrd].m_dOrientA4[2] = pPox->dOrnZ;
				}

			}
			break;
		case MESNS_HDW_MODE_OPM:
			if (!m_hdwMode.pOpm) {
				m_hdwMode.pOpm = new CMegOpmxj();
				if (!m_hdwMode.pOpm) return false;
			}
			if (m_hdwMode.pOpm) {
				if (bStd) {
					this->m_hdwMode.pOpm->m_megOpmDewa[nGrd].m_dPositionA4[0] = pPox->dPosX;
					this->m_hdwMode.pOpm->m_megOpmDewa[nGrd].m_dPositionA4[1] = pPox->dPosY;
					this->m_hdwMode.pOpm->m_megOpmDewa[nGrd].m_dPositionA4[2] = pPox->dPosZ;
					this->m_hdwMode.pOpm->m_megOpmDewa[nGrd].m_dOrientA4[0] = pPox->dOrnX;
					this->m_hdwMode.pOpm->m_megOpmDewa[nGrd].m_dOrientA4[1] = pPox->dOrnY;
					this->m_hdwMode.pOpm->m_megOpmDewa[nGrd].m_dOrientA4[2] = pPox->dOrnZ;
				}
				if (bHead) {
					this->m_hdwMode.pOpm->m_megOpmHead[nGrd].m_dPositionA4[0] = pPox->dPosX;
					this->m_hdwMode.pOpm->m_megOpmHead[nGrd].m_dPositionA4[1] = pPox->dPosY;
					this->m_hdwMode.pOpm->m_megOpmHead[nGrd].m_dPositionA4[2] = pPox->dPosZ;
					this->m_hdwMode.pOpm->m_megOpmHead[nGrd].m_dOrientA4[0] = pPox->dOrnX;
					this->m_hdwMode.pOpm->m_megOpmHead[nGrd].m_dOrientA4[1] = pPox->dOrnY;
					this->m_hdwMode.pOpm->m_megOpmHead[nGrd].m_dOrientA4[2] = pPox->dOrnZ;
				}
				if (bWork) {
					this->m_hdwMode.pOpm->m_megOpmWork[nGrd].m_dPositionA4[0] = pPox->dPosX;
					this->m_hdwMode.pOpm->m_megOpmWork[nGrd].m_dPositionA4[1] = pPox->dPosY;
					this->m_hdwMode.pOpm->m_megOpmWork[nGrd].m_dPositionA4[2] = pPox->dPosZ;
					this->m_hdwMode.pOpm->m_megOpmWork[nGrd].m_dOrientA4[0] = pPox->dOrnX;
					this->m_hdwMode.pOpm->m_megOpmWork[nGrd].m_dOrientA4[1] = pPox->dOrnY;
					this->m_hdwMode.pOpm->m_megOpmWork[nGrd].m_dOrientA4[2] = pPox->dOrnZ;
				}

			}
		default:
			;
	}

	if (bSns) {
		m_dPos4[0] = pPox->dPosX;
		m_dPos4[1] = pPox->dPosY;
		m_dPos4[2] = pPox->dPosZ;
		m_dOrn4[0] = pPox->dOrnX;
		m_dOrn4[1] = pPox->dOrnY;
		m_dOrn4[2] = pPox->dOrnZ;
	}
	return true;

}
