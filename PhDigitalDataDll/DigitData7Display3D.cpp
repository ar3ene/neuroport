// DigitData7Display3D.cpp: implementation of the CDigitData7Display3D3D class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "DigitData7Display3D.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CDigitData7Display3D::CDigitData7Display3D()
: m_dFiducialSize(4)
, m_dSensorSize(2)
, m_dShapeSize(2)
, m_nTrackShape(DIGIT_GUID_TRACK_1PARROW)
, m_dTrackSize(1)
, m_dTrackArrowSize(4)
, m_dTrackLineSize(4)
, m_dTrackArrowLength(40)
, m_nProbeOption(DIGIT_GUID_PROBE_TO)
{	
	this->m_p3DSelectxj = NULL;
	this->m_nDisplayMode = D4D_DM_SPHERE;
	this->m_bShowAllDigitizedData = true;
}

CDigitData7Display3D::~CDigitData7Display3D()
{

}
int CDigitData7Display3D::getTrackArrowSizeLength(double& dSize, double& dLength)
{
	dSize = this->m_dTrackArrowSize;
	dLength =this->m_dTrackArrowLength;

	return true;
}

int CDigitData7Display3D::setTrackArrowSizeLength(double dSize, double dLength)
{
	this->m_dTrackArrowSize = dSize;
	if(this->m_dTrackArrowSize < 2){
		this->m_dTrackArrowSize = 2;
	}
	this->m_dTrackArrowLength = dLength;
	if(this->m_dTrackArrowLength < 0){
		this->m_dTrackArrowLength = 0;
	}

	return true;
}

double CDigitData7Display3D::getTrackSize(void)
{
	return this->m_dTrackSize;
}

int CDigitData7Display3D::setTrackSize(double dSize)
{
	if(dSize < 0) dSize = 0;
		switch(this->m_nTrackShape){
		 case DIGIT_GUID_TRACK_1PARROW:
			 this->m_dTrackArrowSize = dSize;
			 break;
		 case DIGIT_GUID_TRACK_2PARROW:
			 this->m_dTrackArrowSize = dSize;
			 break;
		 case DIGIT_GUID_TRACK_POINT:
		 case DIGIT_GUID_TRACK_PNTCS:
		 case DIGIT_GUID_TRACK_PNTLN:
			 this->m_dTrackSize = dSize;
 		}

	return m_dTrackSize = dSize;
}

int CDigitData7Display3D::isDigitDataShow() const
{
	return this->m_bShowAllDigitizedData;
}
 int CDigitData7Display3D::setDataShow(bool bShow)
{
	this->m_bShowAllDigitizedData = bShow;
	return m_bShowAllDigitizedData;
}


int CDigitData7Display3D::toggleShowDigitalData()
{
	if(this->m_bShowAllDigitizedData) this->m_bShowAllDigitizedData = false;
	else this->m_bShowAllDigitizedData = true;
	return true;
}