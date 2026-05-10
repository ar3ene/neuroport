#pragma once

#include "../CommonDIDllxj/LxyzRxyz.h" //Added by jing
#include "../CommonUIDll/3DSelectxj.h" //Added by jing
#include "MEMC9Parms.h"	// Added by ClassView
#include "MEMCxyzFA.h"	// Added by ClassView
//#include "PhRxxFloatSet.h"
#include "DigitPtxj.h"

#define DIGITRACK_TYPE_TEST 0
#define DIGITRACK_TYPE_RSCH 1
#define DIGITRACK_TYPE_CLNC 2

#define MAX_FIDUCIAL_PTS  6    
#define MAX_SENSOR_PTS  720
#define MAX_SHAPE_PTS  9000
#define MAX_TRACK_PTS00   90000 //need update in save data;

#define DIGDATA_TYPE_FIDUCI 1
#define DIGDATA_TYPE_SENSOR 2
#define DIGDATA_TYPE_SHAPE  3
#define DIGDATA_TYPE_TRACK  4

#define MAX_CUBE_PT 32

enum DigStg {
    DIGIT_STAGE_PRE=0,
    DIGIT_STAGE_OPENPH,

    DIGIT_STAGE_FIDUCIAL_BEGIN, //must be add one by function;
    DIGIT_STAGE_LEFT,
    DIGIT_STAGE_RIGHT,
    DIGIT_STAGE_FRONT,//frontal;
    DIGIT_STAGE_TOP,   //top;
    DIGIT_STAGE_BACK, //back;
    DIGIT_STAGE_BOTTOM,  //bottom
    DIGIT_STAGE_FIDUCIALDONE,

    DIGIT_STAGE_SENSOR,
    DIGIT_STAGE_SHAPE,
    DIGIT_STAGE_TRACK,

    DIGIT_STAGE_POST,

    DIGIT_STAGE_REST,

    DIGIT_STAGE_CLOSING,
};

class AFX_EXT_CLASS CDigitData  
{
public:
	CDigitData();
	virtual ~CDigitData();
public:

protected:
	int updateFiducialPtDimension();
	int updateSensorPtDimension();
	int updateHeadshapePtDimension();

public:
	//data managementer;
	int m_nListID;
	bool m_bSelected;
	bool m_bReadingData;
	UINT m_uDigitTrackType;
	CString m_sDate;
	CString m_sOperator;
	CString m_sNotes;

	C3DSelectxj* m_p3DSelectxj;
	//

	CDigitPtxj m_trackPts[MAX_TRACK_PTS00];
	CMEMC9Parms m_trackrParms;
	int m_nTrackPoints;
	UINT m_nTrackPtFull;

	CDigitPtxj m_shapePts[MAX_SHAPE_PTS];
	CMEMC9Parms m_shapeParms;
	int m_nShapePt;

	CDigitPtxj m_sensorPts[MAX_SENSOR_PTS];
	CMEMC9Parms m_sensorParms;
	int m_nSensorPt;
	int m_nHdwChnlMax;//maximum channel limited by hardware, 
	BOOL m_nHdwSet;  //hardware is seted;

	CStringArray m_saFiducialInput; 
	CDigitPtxj m_fiducialPts[MAX_FIDUCIAL_PTS];
	CMEMC9Parms m_fiducialParms;
	int m_nFiducialPt;

	int m_nDigitStage;
	BOOL m_bInputFiducialOk;

	bool m_bDigitFirstFiducial;
	bool m_bReverseX;
	bool m_bReverseY;
	bool m_bReverseZ;
	bool m_bX2Y;
	bool m_bX2Z;
	bool m_bY2Z;
	bool m_bAlignCenterRaw;
	bool m_bAlignCenterResults;
	bool m_bRotateResults;
	double m_dAlignRatio;
	CLxyzRxyz m_rotateURdn;
	CLxyzRxyz m_alignCenterRaw;
	CLxyzRxyz m_alignCenter;
	CMEMC9Parms m_allDigitDataParm;

public:
	CWnd* m_pWnd2DView;
	CWnd* m_pWnd3DView;
	int (* m_cfAutoFitData4Rnd)(CWnd *p3DView, BOOL bNewView);

public://for data transer;
	static    CLxyzRxyz s_newPO;//last or new point of acq;
	static 	CLxyzRxyz getNewPo();
	static  int setNewPo(CLxyzRxyz newPO);
public:
	int getFiducialPtDimension(double fdd[3]);
	int resetDigitData();
	int updateAllDigitDataMaxRange();
	float getDigitDataMaxRange();

	int getFiducialRxxfloatData(int i, CString& sFidRxxFormat);
	int showFiducialDataInfo(void);

	CDigitPtxj* getFiducialPts(int& nTotalPts);
	CDigitPtxj* getSensorPts(int& nTotalPts);
	CDigitPtxj* getShapePts(int& nTotalPts);
	CString  getDateTime(void);
	CString getComputerUserName(void);
};


//friend class CDlgDigitDisplayOption;
//friend class CDlgDigitDataTransform;
//friend class CDlgDigitDataAcquirePolhemus;
//friend class CDlgPolhemusUsbCom;
//friend class CDlgDigitCoordinate;
//friend class CDigitTrackADC1PortCtl;
//friend class CDigitTrackFacexj;
//friend class CDlgDigitData2DVeiwer;
//friend class CListDigitTrackxj;
//friend class CDigitTrackADC;
//friend class CDigitTrackFace;

//friend class CDigitDataRnd3D04Shape;

//friend class CAtmDta2DRnd2FidCnt01Digit;
