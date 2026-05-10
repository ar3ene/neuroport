// DigitData.cpp: implementation of the CDigitData class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "DigitData.h"
#include "../CommonUIDll/DlgRichInfoxj.h"

 
 CLxyzRxyz CDigitData::s_newPO;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
CDigitData::CDigitData()
	: m_bDigitFirstFiducial(true)
	, m_nTrackPtFull(false)
	, m_bAlignCenterRaw(true)
	, m_bAlignCenterResults(true)
	, m_bRotateResults(true)
	, m_bReverseX(false)
	, m_bReverseY(false)
	, m_bReverseZ(false)
	, m_bX2Y(false)
	, m_bX2Z(false)
	, m_bY2Z(false)
	, m_nHdwChnlMax(MAX_SENSOR_PTS)
	, m_nHdwSet(false)
{
	this->m_sensorParms.reset();
	this->m_fiducialParms.reset();
	this->m_shapeParms.reset();
	this->m_nFiducialPt = -1;
	this->m_nSensorPt = -1;
	this->m_nShapePt = -1;
	this->m_nTrackPoints = -1;

	this->m_allDigitDataParm.reset();

	this->m_bReadingData = false;
	this->m_bSelected = false;
	this->m_uDigitTrackType = DIGITRACK_TYPE_TEST;
	this->m_sDate = _T("Unknown");
	this->m_sOperator = _T("Macromedix");
	this->m_sNotes = _T("MSL");
	this->m_nListID = -1;

	this->m_cfAutoFitData4Rnd = NULL;

}

CDigitData::~CDigitData()
{

}
CLxyzRxyz CDigitData::getNewPo()
{
	return s_newPO;
}

int  CDigitData::setNewPo(CLxyzRxyz newPO)
{
	 s_newPO = newPO;
	 return true;
}


int CDigitData::updateFiducialPtDimension()
{
	if(this->m_nFiducialPt < 5){
		TRACE(_T("Not enough fiducial points"));
		return false;
	}
	this->m_fiducialParms.maxX = this->m_fiducialParms.minX = m_fiducialPts[0].m_ptA.m_fLX;
	this->m_fiducialParms.maxY = this->m_fiducialParms.minY = m_fiducialPts[0].m_ptA.m_fLY;
	this->m_fiducialParms.maxZ = this->m_fiducialParms.minZ = m_fiducialPts[0].m_ptA.m_fLZ;
	m_fiducialParms.ranX = 0;
	m_fiducialParms.ranY = 0;
	m_fiducialParms.ranZ = 0;

	for(int i=1; i<=this->m_nFiducialPt; i++){
		//find m_shapeParms.max;
		this->m_fiducialParms.updateRange(m_fiducialPts[i].m_ptA.m_fLX,m_fiducialPts[i].m_ptA.m_fLY, m_fiducialPts[i].m_ptA.m_fLZ);
	}
	//this->m_fiducialParms.updateRange();
	return true;
}

int CDigitData::updateHeadshapePtDimension()
{
	if(this->m_nShapePt < 1){
		TRACE(_T("Not enough head shape points"));
		return false;
	}
	this->m_shapeParms.maxX = this->m_shapeParms.minX = m_shapePts[0].m_ptA.m_fLX;
	this->m_shapeParms.maxY = this->m_shapeParms.minY = m_shapePts[0].m_ptA.m_fLY;
	this->m_shapeParms.maxZ = this->m_shapeParms.minZ = m_shapePts[0].m_ptA.m_fLZ;
	this->m_shapeParms.ranX = 0;
	this->m_shapeParms.ranY = 0;
	this->m_shapeParms.ranZ = 0;

	for(int i=1; i<  this->m_nShapePt; i++){
		//find m_shapeParms.max;
		this->m_shapeParms.updateRange(m_shapePts[i].m_ptA.m_fLX,m_shapePts[i].m_ptA.m_fLY, m_shapePts[i].m_ptA.m_fLZ);
	}

	return true;

}

int CDigitData::updateSensorPtDimension()
{
	if(this->m_nSensorPt < 1){
		//TRACE(_T("Not enough electrodes points"));
		return false;
	}
	this->m_sensorParms.maxX = this->m_sensorParms.minX = this->m_sensorPts[0].m_ptA.m_fLX;//m_sensorPts[0].m_ptA.m_fLX;
	this->m_sensorParms.maxY = this->m_sensorParms.minY = m_sensorPts[0].m_ptA.m_fLY;
	this->m_sensorParms.maxZ = this->m_sensorParms.minZ = m_sensorPts[0].m_ptA.m_fLZ;
	m_sensorParms.ranX = 0;
	m_sensorParms.ranY = 0;
	m_sensorParms.ranZ = 0;

	for(int i=1; i< this->m_nSensorPt; i++){
		//find m_sensorParms.max;
		this->m_sensorParms.updateRange(m_sensorPts[i].m_ptA.m_fLX,m_sensorPts[i].m_ptA.m_fLY, m_sensorPts[i].m_ptA.m_fLZ);
	}
	return true;
}

float CDigitData::getDigitDataMaxRange()
{
	float mr = this->m_allDigitDataParm.ranX;
	if(this->m_allDigitDataParm.ranY > mr) mr = this->m_allDigitDataParm.ranY;
	if(this->m_allDigitDataParm.ranZ > mr) mr = this->m_allDigitDataParm.ranZ;
	return  mr;
}

int CDigitData::updateAllDigitDataMaxRange()
{
	this->m_allDigitDataParm.reset();

	
	if(updateFiducialPtDimension()){
		this->m_allDigitDataParm.maxX = this->m_fiducialParms.maxX; 
		this->m_allDigitDataParm.minX = this->m_fiducialParms.minX;
		
		this->m_allDigitDataParm.maxY = this->m_fiducialParms.maxY;
		this->m_allDigitDataParm.minY = this->m_fiducialParms.minY;
		
		this->m_allDigitDataParm.maxZ = this->m_fiducialParms.maxZ;
		this->m_allDigitDataParm.minZ = this->m_fiducialParms.minZ;
		
		this->m_allDigitDataParm.ranX = this->m_fiducialParms.ranX;
		this->m_allDigitDataParm.ranY = this->m_fiducialParms.ranY;
		this->m_allDigitDataParm.ranZ = this->m_fiducialParms.ranZ;
	}else{
		::AfxMessageBox(_T("Please define fiducial points first"));
	}

	if(updateSensorPtDimension()){
		this->m_allDigitDataParm.updateRange(this->m_sensorParms.maxX, this->m_sensorParms.maxY,this->m_sensorParms.maxZ);
		this->m_allDigitDataParm.updateRange(this->m_sensorParms.minX, this->m_sensorParms.minY,this->m_sensorParms.minZ);
	}
	if(updateHeadshapePtDimension()){
		this->m_allDigitDataParm.updateRange(this->m_shapeParms.maxX, this->m_shapeParms.maxY,this->m_shapeParms.maxZ);
		this->m_allDigitDataParm.updateRange(this->m_shapeParms.minX, this->m_shapeParms.minY,this->m_shapeParms.minZ);
	}
	/**/
	return true;
}

int CDigitData::resetDigitData()
{
	this->m_allDigitDataParm.reset();
	this->m_sensorParms.reset();
	this->m_fiducialParms.reset();
	this->m_shapeParms.reset();
	this->m_nSensorPt = -1;
	this->m_nFiducialPt = -1;
	this->m_nShapePt = -1;
	return true;
}

int CDigitData::getFiducialPtDimension(double fdd[])
{
	if(this->m_nFiducialPt < 5){
		::AfxMessageBox(_T("Please define at least 6 fiducial points of digital data"));
		return false;
	}
	fdd[0] = this->m_fiducialPts[1].m_ptA.m_fLX - this->m_fiducialPts[0].m_ptA.m_fLX;
	fdd[1] = this->m_fiducialPts[1].m_ptA.m_fLY - this->m_fiducialPts[0].m_ptA.m_fLY;
	fdd[2] = this->m_fiducialPts[1].m_ptA.m_fLZ - this->m_fiducialPts[0].m_ptA.m_fLZ;
	return true;
}

int CDigitData::getFiducialRxxfloatData(int i, CString& sFidRxxFormat)
{
	if( i < 0) return false;
	if(i >= MAX_FIDUCIAL_PTS) return false;

	sFidRxxFormat.Empty();
	CString s;
	s.Format(_T("PRST  %d  %f %f %f \n"),i,this->m_fiducialPts[i].m_RxxFloatSet.m_Rstylus.m_fLX,this->m_fiducialPts[i].m_RxxFloatSet.m_Rstylus.m_fLY,this->m_fiducialPts[i].m_RxxFloatSet.m_Rstylus.m_fLZ);
	sFidRxxFormat += s;
	s.Format(_T("PRFX  %d  %f %f %f \n"),i,this->m_fiducialPts[i].m_RxxFloatSet.m_Rfixed.m_fLX,this->m_fiducialPts[i].m_RxxFloatSet.m_Rfixed.m_fLY,this->m_fiducialPts[i].m_RxxFloatSet.m_Rfixed.m_fLZ);
	sFidRxxFormat += s;
	return true;
}

int CDigitData::showFiducialDataInfo(void)
{
	CDlgRichInfoxj dl;
	int i = this->m_saFiducialInput.GetSize();
	if(i > 0){
		dl.m_sRichInfo.Empty();
		dl.m_sRichInfo = _T("***Digital Input raw for Fiducial Points**\n\n");
		//add all information;
		CString s;
		for(int ii=0; ii < i; ii++){
			s.Format(_T("%s \n"), this->m_saFiducialInput.GetAt(ii));
			dl.m_sRichInfo += s;
		}

		s.Format(_T("\n TFPT %d \n"), this->m_nFiducialPt);
		dl.m_sRichInfo += s;

		for(int i=0; i <= this->m_nFiducialPt;i++){
			dl.m_sRichInfo += _T("\n");

			this->getFiducialRxxfloatData(i,s);
			dl.m_sRichInfo += s;

			s.Format(_T("RSUB  %d  %f %f %f \n"),i, this->m_fiducialPts[i].m_ptARaw.m_fLX,this->m_fiducialPts[i].m_ptARaw.m_fLY,this->m_fiducialPts[i].m_ptARaw.m_fLZ);
			dl.m_sRichInfo += s;

			s.Format(_T("SDAT  %d  %f %f %f \n"),i, this->m_fiducialPts[i].m_ptA.m_fLX,this->m_fiducialPts[i].m_ptA.m_fLY,this->m_fiducialPts[i].m_ptA.m_fLZ);
			dl.m_sRichInfo += s;
		}
	
		s.Format(_T("\n FIDUCIAL PARAM:  %f %f  %f %f  %f %f  \n"),
			this->m_fiducialParms.minX,this->m_fiducialParms.maxX,
			this->m_fiducialParms.minY,this->m_fiducialParms.maxY,
			this->m_fiducialParms.minZ,this->m_fiducialParms.maxZ);
		dl.m_sRichInfo += s;

	}else{
		dl.m_sRichInfo = _T("No input!");
	}
	if(IDOK == dl.DoModal()){
		return true;
	}
	return 0;
}

CDigitPtxj* CDigitData::getFiducialPts(int& nTotalPts)
{
	nTotalPts = this->m_nFiducialPt;
	return &this->m_fiducialPts[0];
}

CDigitPtxj* CDigitData::getSensorPts(int& nTotalPts)
{
	nTotalPts = this->m_nSensorPt;
	return &this->m_sensorPts[0];
}

CDigitPtxj* CDigitData::getShapePts(int& nTotalPts)
{
	nTotalPts = this->m_nShapePt;
	return &this->m_shapePts[0];
}

CString CDigitData::getDateTime(void)
{
	SYSTEMTIME st;
	::GetSystemTime(&st);
	CString s;
	s.Format(_T("%d:%d:%d:%d:%d:%d"), st.wYear,st.wMonth,st.wDay,st.wHour,st.wMinute,st.wSecond);
	return s;
}

CString CDigitData::getComputerUserName(void)
{

	//LPTSTR ;     // pointer to system information string 
	DWORD cchBuff = MAX_COMPUTERNAME_LENGTH;       // size of computer or user name 
	TCHAR lpszSystemInfo[MAX_COMPUTERNAME_LENGTH + 1];  // buffer for concatenated string 
	//DWORD dwResult;  
	// Get and display the user name. 
	if(GetUserName(lpszSystemInfo, &cchBuff)){
		CString s;
		s.Format(_T("%s"), lpszSystemInfo);
		return s;
	}else{
		return _T("GetNameError");
	}

	//return CString();
}
