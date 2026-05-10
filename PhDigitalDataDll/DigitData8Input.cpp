// DigitData8Input.cpp: implementation of the CDigitData8Input class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "DigitData8Input.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CDigitData8Input::CDigitData8Input()
{
	this->m_fInputHCx = 0;
	this->m_fInputHCy = 0;
	this->m_fInputHCz = 0;
	this->m_bInputFiducialOk = false;
}

CDigitData8Input::~CDigitData8Input()
{
}

int CDigitData8Input::readANSI(CArchive& ar, CString& sFind)
{
#define UNICODE_MFC_READASCII_SZ 2048
	char m_ac[UNICODE_MFC_READASCII_SZ];
 	::ZeroMemory(m_ac,UNICODE_MFC_READASCII_SZ);

	int i=0, endfile=false;
	for(i=0; i < UNICODE_MFC_READASCII_SZ; i++){
		int r = ar.Read(&m_ac[i],1);
		if(r < 1){
			endfile = true;
			break;   //reach the end of file;
		}
		if(m_ac[i] == '\n'){  //new line;
			if(i == 0){
				i--; continue;   //blank line, back one;
			}else{
				m_ac[i] = 0;//remove the newline in our results;
				break;
			}
		}
		if(m_ac[i] == '\r'){//new line;
			if(i == 0){
				i--; continue;   //blank line, back one;
			}else{
				m_ac[i] = 0;//remove the newline in our results;
				break;
			}
		}

	}

	sFind = m_ac;

	if(endfile) return false;//return i+1;
	else return true;
}


int CDigitData8Input::addInputRawData2FiducialPoints(CLxyzRxyz& fData,CPhRxxFloatSet& rxxFloatSet)
{
	switch(this->m_nDigitStage){
		case DIGIT_STAGE_LEFT:
			/*
			if(this->m_saFiducialInput.GetSize() >= 0){
				this->m_saFiducialInput.RemoveAll();
			}*/
			this->m_nFiducialPt = 0;
			break;
		case DIGIT_STAGE_RIGHT:
			this->m_nFiducialPt = 1;
			break;
		case DIGIT_STAGE_FRONT://frontal;
			this->m_nFiducialPt = 2;
			break;
		case DIGIT_STAGE_TOP:   //top;
			this->m_nFiducialPt = 3;
			break;
		case DIGIT_STAGE_BACK: //back;
			this->m_nFiducialPt = 4;
			break;
		case DIGIT_STAGE_BOTTOM:   //bottom is the last one;
			this->m_nFiducialPt = 5;
			break;
		default:
			return false;
	}

	//keep fiducial input first;
	//this->m_saFiducialInput.Add(strRx);
	/*interpret data;
	if(!this->_b01interpretPolhemusData(strRx,this->m_fiducialPts[m_nFiducialPt].m_ptARaw,this->m_fiducialPts[m_nFiducialPt].m_RxxFloatSet)){
		return false;
	}*/
	this->m_nDigitStage++;
	this->m_fiducialPts[m_nFiducialPt].m_RxxFloatSet = rxxFloatSet;
	this->m_fiducialPts[m_nFiducialPt].m_ptA = this->m_fiducialPts[m_nFiducialPt].m_ptARaw=fData;//dataset;
	//process data;
	this->_b02processRawDataset(m_fiducialPts[m_nFiducialPt].m_ptA);//process it;

	if(DIGIT_STAGE_FIDUCIALDONE == m_nDigitStage){
		if(this->m_bDigitFirstFiducial){
			this->updateRawFiduialData2AlignCenterRaw();
			
			this->autoFitData4Rnd();//(this->m_pWnd3DView,true);
			this->m_bDigitFirstFiducial = false;
		}
	}

	return true;

}
int CDigitData8Input::addInputRawData2TrackPoints(CLxyzRxyz& fData,CPhRxxFloatSet& rxxFloatSet)
{
	this->m_nTrackPoints++;
	if(this->m_nTrackPoints >= MAX_TRACK_PTS00){//round
	this->m_nTrackPtFull++;
		this->m_nTrackPoints = 0;
	}
	this->m_trackPts[m_nTrackPoints].m_RxxFloatSet = rxxFloatSet;
	this->m_trackPts[m_nTrackPoints].m_ptA = m_trackPts[m_nTrackPoints].m_ptARaw = fData;//dataset;
	this->_b02processRawDataset(m_trackPts[m_nTrackPoints].m_ptA);//process it;
	//TRACE(_T("add \n"));
	return true;

}

int CDigitData8Input::addInputRawData2ShapePoints(CLxyzRxyz& fData,CPhRxxFloatSet& rxxFloatSet)
{
	this->m_nShapePt++;
	if(m_nShapePt >= MAX_SHAPE_PTS){
		CString s;
		s.Format(_T("The maximum shape points is %d"),MAX_SHAPE_PTS);
		::AfxMessageBox(s);
		return false;
	}
	//if(!this->_b01interpretPolhemusData(strRx,m_shapePts[m_nShapePt].m_ptARaw,m_shapePts[m_nShapePt].m_RxxFloatSet)) return false;
	this->m_shapePts[m_nShapePt].m_RxxFloatSet = rxxFloatSet;
	this->m_shapePts[m_nShapePt].m_ptA = m_shapePts[m_nShapePt].m_ptARaw = fData;
	this->_b02processRawDataset(m_shapePts[m_nShapePt].m_ptA);//
	TRACE(_T("Add shape \n"));
	return true;
}

int CDigitData8Input::addInputRawData2SensorPoints(CLxyzRxyz& fData,CPhRxxFloatSet& rxxFloatSet)
{

	this->m_nSensorPt++;
	if ((m_nHdwSet) && (m_nSensorPt >= m_nHdwChnlMax)) {
		if (m_nSensorPt >= MAX_SENSOR_PTS) {
			this->m_nSensorPt--;
			CString s;
			s.Format(_T("The maximum sensor limitd by hardware is %d, disable it?"), MAX_SHAPE_PTS);
			  AfxMessageBox(s);
			return false;
		}
	} else {
		if (m_nSensorPt >= MAX_SENSOR_PTS) {
			this->m_nSensorPt--;
			CString s;
			s.Format(_T("The maximum sensor points is %d"), MAX_SHAPE_PTS);
			::AfxMessageBox(s);
			return false;
		}
	}

	//if(!this->_b01interpretPolhemusData(strRx,m_sensorPts[m_nSensorPt].m_ptARaw,m_sensorPts[m_nSensorPt].m_RxxFloatSet))return false;//rxxFloatSet)) return false;
	this->m_sensorPts[m_nSensorPt].m_RxxFloatSet = rxxFloatSet;
	this->m_sensorPts[m_nSensorPt].m_ptA = m_sensorPts[m_nSensorPt].m_ptARaw = fData;
	this->_b02processRawDataset(m_sensorPts[m_nSensorPt].m_ptA);

	return true;
}
