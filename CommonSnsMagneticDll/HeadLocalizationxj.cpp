#include "stdafx.h"
#include "HeadLocalizationxj.h"

CHeadLocalizationxj::CHeadLocalizationxj(void)
{
}

CHeadLocalizationxj::~CHeadLocalizationxj(void)
{
}


CHeadLocalizationxj& CHeadLocalizationxj::operator=(const CHeadLocalizationxj& hdLoc)
{
	this->m_nHeadLocalDataType = hdLoc.m_nHeadLocalDataType;   //
	this->m_nHeadLocalRecordType = hdLoc.m_nHeadLocalRecordType;	 //
	this->m_nFidWorkMode = hdLoc.m_nFidWorkMode;
	
	//0. no measurement;
	this->m_stdFidsDewar = hdLoc.m_stdFidsDewar; //standard or nominal fiducial points relative to dewar (mm);// in case there is no measured head position;
	
	//1. one measurement (may be average of multiple measurements for epoch);
	this->m_msrFidsDewar = hdLoc.m_msrFidsDewar; //measured fiducial points relative to dewar
	this->m_msrFidsHead = hdLoc.m_msrFidsHead;  //measured fiducial points relative to head
 
	//2. more than one measurement, for continue (real time?), it needs time information;

	//others;
 	this->m_wkFidsHead = hdLoc.m_wkFidsHead;   //measured fiducial points relative to head


	this->m_fidSnsTran = hdLoc.m_fidSnsTran;//all the translation of sensor and fiducials;
	this->m_fidSnsRota = hdLoc.m_fidSnsRota;//all the rotation of the datasets including all trials;

	return *this;
}
