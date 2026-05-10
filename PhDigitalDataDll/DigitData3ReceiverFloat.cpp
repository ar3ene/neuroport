// DigitData3ReceiverFloat.cpp: implementation of the CDigitData3ReceiverFloat class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "DigitData3ReceiverFloat.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CDigitData3ReceiverFloat::CDigitData3ReceiverFloat()
{

}

CDigitData3ReceiverFloat::~CDigitData3ReceiverFloat()
{

}

int CDigitData3ReceiverFloat::updateRawFiduialData2AlignCenterRaw(void)
{
	if(this->m_nFiducialPt < 5) return false;
	//new align center;
	this->m_alignCenterRaw.m_fLX = (this->m_fiducialPts[0].m_ptARaw.m_fLX + this->m_fiducialPts[1].m_ptARaw.m_fLX)/2.0;
	this->m_alignCenterRaw.m_fLY = (this->m_fiducialPts[0].m_ptARaw.m_fLY + this->m_fiducialPts[1].m_ptARaw.m_fLY)/2.0;
	this->m_alignCenterRaw.m_fLZ = (this->m_fiducialPts[0].m_ptARaw.m_fLZ + this->m_fiducialPts[1].m_ptARaw.m_fLZ)/2.0;
	
	this->processAllRawData2FiducialCnt();

	return true;
}

int CDigitData3ReceiverFloat::updateFiducialData2alignCenter(void)
{
	if(m_nFiducialPt < 5) {
		::AfxMessageBox(_T("Please define fiduciary points first!"));
		return -1;
	}

	this->m_alignCenter.m_fLX = (this->m_fiducialPts[0].m_ptA.m_fLX + this->m_fiducialPts[1].m_ptA.m_fLX)/2.0;
	this->m_alignCenter.m_fLY = (this->m_fiducialPts[0].m_ptA.m_fLY + this->m_fiducialPts[1].m_ptA.m_fLY)/2.0;
	this->m_alignCenter.m_fLZ = (this->m_fiducialPts[0].m_ptA.m_fLZ + this->m_fiducialPts[1].m_ptA.m_fLZ)/2.0;

	this->processAllRawData2FiducialCnt();//also update range;

	return true;
	
}
int CDigitData3ReceiverFloat::updateAllDigitData2alignCenter()
{
	this->updateAllDigitDataMaxRange();

	this->m_alignCenter.m_fLX = (this->m_allDigitDataParm.maxX + this->m_allDigitDataParm.minX)/2;
	this->m_alignCenter.m_fLY = (this->m_allDigitDataParm.maxY + this->m_allDigitDataParm.minY)/2;
	this->m_alignCenter.m_fLZ = (this->m_allDigitDataParm.maxZ + this->m_allDigitDataParm.minZ)/2;

	this->processAllRawData2FiducialCnt();
	return true;
}

int CDigitData3ReceiverFloat::processFiducialRawdata2FiducialPts(void)
{
	

	//use the estimated parameters to process the data;
	for(int i=0; i <= this->m_nFiducialPt; i++){
		this->m_fiducialPts[i].m_ptA = this->m_fiducialPts[i].m_ptARaw;//get the raw data;
		this->_b02processRawDataset(this->m_fiducialPts[i].m_ptA);//process with new transformation parameters;
		//TRACE(_T("i:%d  x:%f y:%f z:%f \n"), i,m_fiducialPts[i].m_ptA.m_fLX,this->m_fiducialPts[i].m_ptA.m_fLY,this->m_fiducialPts[i].m_ptA.m_fLZ);
	}

	this->updateFiducialPtDimension();

	return true;
}

int CDigitData3ReceiverFloat::processSensorRawdata2sensorPts(void)
{
	for(int i=0; i< this->m_nSensorPt; i++){
		m_sensorPts[i].m_ptA = m_sensorPts[i].m_ptARaw;
		this->_b02processRawDataset(m_sensorPts[m_nSensorPt].m_ptA);
	}
	updateSensorPtDimension();

	return true;
}

int CDigitData3ReceiverFloat::processShapeRawdata2ShapePts(void)
{
	for(int i=0; i< this->m_nShapePt; i++){
		this->m_shapePts[i].m_ptA = this->m_shapePts[i].m_ptARaw;
		this->_b02processRawDataset(this->m_shapePts[i].m_ptA);
	}
	updateHeadshapePtDimension();

	return true;	
}

int CDigitData3ReceiverFloat::processTrackRawdata2trakPt(void)
{
	if(this->m_nTrackPoints < 0) return false;
	this->m_trackPts[m_nTrackPoints].m_ptA = this->m_trackPts[this->m_nTrackPoints].m_ptARaw;// this->m_newIGTPointRaw;
	this->_b02processRawDataset(this->m_trackPts[m_nTrackPoints].m_ptA);
	if(this->m_nTrackPtFull > 0){
		for(int i=0; i < MAX_TRACK_PTS00;i++){
			this->m_trackPts[i].m_ptA = m_trackPts[i].m_ptARaw;
			this->_b02processRawDataset(m_trackPts[i].m_ptA);
		}
	}else{
		for(int i=0; i <= this->m_nTrackPoints;i++){
			this->m_trackPts[i].m_ptA = m_trackPts[i].m_ptARaw;
			this->_b02processRawDataset(m_trackPts[i].m_ptA);
		}
	}
	return true;
}

int CDigitData3ReceiverFloat::processAllRawData2FiducialCnt(void)
{
	this->processFiducialRawdata2FiducialPts();
	this->processSensorRawdata2sensorPts();
	this->processShapeRawdata2ShapePts();
	this->processTrackRawdata2trakPt();
	this->updateAllDigitDataMaxRange();

	return true;
}