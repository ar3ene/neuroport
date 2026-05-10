#pragma once

#include "..\CommonDIDllxj\ADRindex2Colorxj.h"
#include "..\CommonDIDllxj\MegIndex2Colorxj.h"
#include "..\CommonDIDllxj\DefinesMacromedixxj.h"
#include "..\MeAcqDataDllxj\MeAcqDataxj.h"

#include "DataGridRect4Impedance.h"

#define CONTOURMAP_CHNL_TYPE_MEG_SNS     0
#define CONTOURMAP_CHNL_TYPE_EEG_SNS     1

#define ANIMATE_WAVE_CNT_TIME 100
#define MAX_SNS_DISTANCE 10000  //MILLIMITER;
#define MIN_SNS_DISTANCE 6      //millimeter;

#define CMSNSNAME_RIGHT4  1
#define CMSNSNAME_LEFT4   2
#define CMSNSNAME_ALLNAME 3

#define CNTMAP_WORKMODE_VIEW              1
#define CNTMAP_WORKMODE_SWITCH_SNS_SELECT 2
#define CNTMAP_WORKMODE_SWITCH_SNS_SHOW   3


class CStaticImpedanceMap : public CStatic
{
	DECLARE_DYNAMIC(CStaticImpedanceMap)

public:
	CStaticImpedanceMap();
	virtual ~CStaticImpedanceMap();

protected:
	DECLARE_MESSAGE_MAP()
public:
	CMeAcqDataxj* m_pMegDataxj;
	CMeAcqTrialxj *m_pMDTrial;

	int m_nCntmapChnlType;	//CONTOURMAP_CHNL_TYPE_MEG_SNS or CONTOURMAP_CHNL_TYPE_EEG_SNS
	
	CDataGridRect4Impedance m_dataGridRect;


	BOOL m_bAutoFit;
	BOOL m_bShowSensor;
	BOOL m_bShowLabel;
	BOOL m_bRadiology;
	int m_nSizeSensor;
	int m_bNoseUp;
	int m_bShowHeadShape;

	int m_nPadCntmap4Snsr;
	//int m_nSensorRadius;

	int m_bMapFramSizAutoFit;
	int m_nMapFrameSize;
	double m_dRawSnsrLoc2MapFramScale;
	double m_dCntmap2DrawZoomX;
	double m_dCntmap2DrawZoomY;

	//all drawing are done here 
	CRect m_rMemo;
	CDC* m_pDcMemo;
	CBitmap* m_pBitmapMemo;

	int m_nCntMapBorder;
	int m_nContourMapMod;

	COLORREF m_clTxt;

	int m_nColorScale;//2 (black and white), 512, 768;
	int m_bShowTimeInfo;

	double m_dCntMapLineStep;  //contour line step; //double
	int m_nCntMapLineLevel;    //contour line level;

	double m_dGridDataView;    //field map Threshod ;   we changed it to absolute value;

	//CContourLineMapxj m_contourLineMap;
	//CDataGridRect  m_dataGridRect;

	int m_bCntMapInterpolation;		  //interpolation for smooth;
	int m_nGridDataSmoothWndSz;		 //used for smooth average;
	int m_bcheckSearchRadius4Smooth;
	int m_dSearchRadiusMini4Smooth;

	CPoint m_ptMouseDown;
	int m_nWorkMode;

	int m_nSensorWide;
	int m_nSnsNameSpatialColor;
	int m_nSnsNameLength;
	int m_bShowFieldColorScale;

	//show waveforms
	int m_bShowWaveForm;

	COLORREF m_clBkgrnd;
	COLORREF m_clFrgrnd;

	int m_bAnimating;
	int m_nAnimatSpeed;

	int m_bEllipseClip;

	BOOL m_bWaveFromSensor;
	__int64 m_nSelectB;
	__int64 m_nSelectE;
	double m_dZoomXtime;
	double m_dZoomYamplitude;

	CPen m_penCntWavBkgWhite;
	CPen m_penCntWavBkgBlack;

	CString m_sCurrentChnlName;
	CFont* m_cmFont;
	LOGFONT m_cmLF;
	int m_nCmFontSize;
	bool m_bTextUnderSensor;

	int m_nCheckProjectSns2DPlane;

	CMegIndex2Colorxj m_i2c;

 	CDialog* m_pDlgDevice;
	CWnd* m_pViewer;

public:
	int setMegData(CMeAcqDataxj* pMegData, CMeAcqTrialxj* pTrial);
	int updateMEGdata(void);
	int checkMEGdata(void);

	int isInsideEllipse(double ex, double ey, double w, double h, double px, double py);
	int setSensorSize(int nSize);
	int checkProjectSns2DPlane(int nCntMpChnlType, BOOL bReCmpt);


	int initMapShow();
	int cnt01Flatten3DSnsrLocTo2D(int nCntmapChnlType);
	int cleanGridData();
};

//int m_nCntSnsr2DNumb;
//SnsrLocIndImp* m_pSnsrLocIndx2D;
