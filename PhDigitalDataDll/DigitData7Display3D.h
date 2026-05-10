#pragma once

#include "../CommonUIDll/3DSelectxj.h" //jing
#include "DigitData7Display2D.h"

//shape points;
#define D4D_DM_POINT 0
#define D4D_DM_CUBE 1
#define D4D_DM_SPHERE 2

//Tracker shape;
#define DIGIT_GUID_TRACK_1PARROW 0
#define DIGIT_GUID_TRACK_POINT 1
#define DIGIT_GUID_TRACK_PNTCS 2
#define DIGIT_GUID_TRACK_PNTLN 3
#define DIGIT_GUID_TRACK_2PARROW 4
#define DIGIT_GUID_TRACK_3FARRAW 5

//Arrow option;
#define DIGIT_GUID_PROBE_TO 0
#define DIGIT_GUID_PROBE_FRM 1
#define DIGIT_GUID_PROBE_BTH 2


class AFX_EXT_CLASS CDigitData7Display3D : public CDigitData7Display2D  
{
public:
	CDigitData7Display3D();
	virtual ~CDigitData7Display3D();
public:
	BOOL m_bShowAllDigitizedData;
	int m_nDisplayMode;
	int    m_nTrackShape;
	int m_nProbeOption;
	double m_dTrackArrowLength;
	double m_dTrackArrowSize;
	double m_dTrackSize;
	double m_dTrackLineSize;
	double m_dFiducialSize;
	double m_dSensorSize;
	double m_dShapeSize;

	friend class CListDigitTrackxj;
	friend class CListDigitTrack00;
	friend class CAtmDta2DRnd2FidCnt01Digit;
	friend class CDlgDigitDisplayOption;
public:
	int getTrackArrowSizeLength(double& dSize, double& dLength);
	int setTrackArrowSizeLength(double dSize, double dLength);
	double getTrackSize(void);
	int setTrackSize(double dSize);
	int isDigitDataShow() const;
	int setDataShow(bool bShow);
	int toggleShowDigitalData();
};
 