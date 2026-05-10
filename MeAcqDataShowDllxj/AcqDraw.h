#pragma once

#include "..\CommonDIDllxj\DefineMegEegData.h"
#include "..\MeAcqDataDllxj\MeAcqDataxj.h"

#define DEFAULT_CHNL4COLUMN 60
#define SHOW_COLUMN_MIN 1
#define SHOW_COLUMN_MAX 7

#define ACQDRAW_MODE_SMOOTH   0
#define ACQDRAW_MODE_STANDARD 1
#define ACQDRAW_MODE_FAST     2

#define DRAW_VALUE_SIZEX_MIN 50 
#define DRAW_VALUE_SPACE_MIN 6 

#define DRAW_TRIAL_NAME_MAX  12 


struct PtDrawx {
	int x;
	int y;
	int bDraw;
	__int64 nPt;
	PtDrawx()
	{
		x = 0;
		y = 0;
		bDraw = false;
		nPt = 0;
	}
	int reset()
	{
		x = 0;
		y = 0;
		bDraw = false;
		nPt = 0;
		return true;
	}
 };

class AFX_EXT_CLASS CAcqDraw {
public:
	CAcqDraw(); 
	~CAcqDraw();
public:
	CMeAcqDataxj* m_pMegData;
	CMeAcqTrialxj* m_pMDTrial;

	BOOL m_bAutoFitView;
	UINT m_uDisplayMode;
	UINT m_uDisplayModeSpctm;

	//drawing pen and colors;
	CPen m_penWvFmSlct;  //high light channel;	    (red)
	CPen m_penWvFmGood;  //non-highlight channel;	(black);
	CPen m_penWvFmBad;    //non-highlight channel;	(violetred)
	CPen m_penBsln;       //base line;
	CPen m_penGridLineSmall;
	CPen m_penGridLineLarge;
	CPen m_penSelectLine;
	CPen m_penXYbar;
	COLORREF m_cBackGround;

	COLORREF m_cTextBk;
	COLORREF m_cText;
	CFont m_fontTxt;// m_pFontText;

	//the show channel can be physical channel or virtual channel;
	int m_nTotalShowChnl;
	int m_nCrntShowChnl;

	CRect m_rShowRect;		  //equal to the viewer rect;
	CRect m_rDrawRect;        //equal to the view rect - (offset + end);
	int m_bFirstOverlapView;

	//backgroud;
	BOOL m_bDrawTimeDmnScaleBarX;
	BOOL m_bDrawTimeDmnScaleBarY;
	__int64 m_nGridLineSmall;
	__int64 m_nGridLineLarge;

	BOOL m_bDrawBaseLine;
	BOOL m_bShowTrialInfo;

	BOOL m_bShowMarkLine;

	__int64 m_nSelectB;
	__int64 m_nSelectE;
	__int64 m_nEndOffX;
	__int64 m_nEndOffY;

	__int64 m_nBaseLineY;

	double m_fTimeScaleX; //should small enough to show data in the time domain

	//show columns;
	BOOL m_bShowColumnChnlName;
	BOOL m_bShowColumnValue;
	__int64 m_nColumnOffSetX;
	__int64 m_nColumnOffSetY;
	SIZE m_szColumnChnlName;
	SIZE m_szColumnValue;

	int m_nDrawColumnOffY;
	int m_nDrawColumnNo;
	int m_nColumnBlockC;
	int m_nColumnBlockW;
	int m_nColumnBlockH;


	//overlay sub-type;
	int m_nOverlayType;

	//channel group;
	int m_nChnlGroup;

	// "L" style scale note;
	CPen m_penScaleNote;
	int m_bShowScaleNote;
	int m_nScalNoteX;
	int m_nScaleNoteY;

	int m_bShowSelectTimeWndPeaks;
	int m_bFirstDrawAll;

	int m_nAcqDrawMode;
	int m_bDrawFast4DenseSample;

	//show data points;
	__int64 m_nDrwAbl2ViewSiz; //the maximum data point can be draw for the viewer
	__int64 m_nDrwBgnSmpXTime;// data point end actually drawn
	__int64 m_nDrwEndSmpXTime;//data point end actually drawn

	int m_bShowOverlayName;
	int m_bShowOverlayValue;
	SIZE m_szOverlayName;
	SIZE m_szOverlayValue;
	CRect m_rOverlayTimeBarX;


	//Acq specific
	__int64 m_nAcqRepeat4Draw; //data acqusition points ( should > 0, < maximum)
	__int64 m_nAcqPrcsPt; //data acqusition points ( should > 0, < maximum)
	__int64 m_nAcqDrawPt; //data acqusition points ( should > 0, < maximum)
	int m_nAcqDrawXold[SHOW_COLUMN_MAX];
	int m_nAcqDrawXnew[SHOW_COLUMN_MAX];

	//Acq draw fast parameter;
	int   m_nChnlOld;
	PtDrawx *m_pXyOld;

public:
	int setupFont(void);
	int showChannel(CString sChanlName);
	int getCurrentDrawChannelNo();
	int setNewChannelName(CString *pName);
	int setDrawMEGData(CMeAcqDataxj* pAryMeds);

	int updateMEGData(void);
	int getDisplayColumn(void);
	int setDisplayColumn(int nClmn);

	int getOverlayType(void);
	int setOverlayType(int nClmn);

	int setDisplayMode(UINT uMode);
	int setDrawBeginSampleIDX(__int64 id);
	int getDrawBeginSampleIDX();

	__int64 addDrawBeginSampleIDXTime(__int64 id);
	__int64 addBaseLineY(__int64 nNewY);
	COLORREF colorHalf(const COLORREF color);
	COLORREF colorHalfS(const COLORREF color);
	int halfPenColor(CPen& pen, CPen& hP);
	int checkInitColumn4Chnl(int nChnl);

 	int setChannelNameOffSet(CDC* pDC, CRect r);
	int setDataValueLength(CDC* pDC, CRect r);
	int checkDrawParam4SmpRateViewRect(double dSr, CRect r);

	int acqReady4draw();
	int acqResetDrawPts(int nX, int bOffset, CRect r);
	int acqEnDdraw();
};

//int m_nFontSize;
//LOGFONT m_lf;
//	this->m_pFontText = new CFont();;
//memset(&this->m_lf, 0, sizeof(LOGFONT)); // zero out structure
//m_lf.lfHeight = 12;                      // request a 12-pixel-height font
//wcscpy_s(m_lf.lfFaceName, _T("Arial"));        // request a face name "Arial"
//VERIFY(m_pFontText->CreateFontIndirect(&m_lf));  // create the font
//this->m_nFontSize = 120;
//, m_pFontText(NULL)
//BOOL m_bHasOldDraw;

