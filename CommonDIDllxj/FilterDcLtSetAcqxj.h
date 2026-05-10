#pragma once

#define  FLT_INFRA_SLOW _T("Infra-slow < 0.1 Hz")
#define  FLT_1_SLOW     _T("Slow 0.1-1 Hz")
#define  FLT_DELTA     _T("Delta 1-4 Hz")
#define  FLT_THETA     _T("Theta 4-8 Hz")
#define  FLT_ALPHA     _T("Alpha 8-13 Hz")
#define  FLT_BETA      _T("Beta 13-30 Hz")
#define  FLT_GAMMA     _T("Gamma 30-90 Hz")
#define  FLT_LOW_GAMMA_POWER60     _T("Low GammaP60 30-55 Hz")
#define  FLT_High_GAMMA_POWER60    _T("High GammaP60 65-90 Hz")
#define  FLT_LOW_GAMMA_POWER50     _T("Low GammaP50 30-45 Hz")
#define  FLT_High_GAMMA_POWER50    _T("High GammaP50 55-90 Hz")
#define  FLT_SPIKE                 _T("Spike 14-70 Hz")
#define  FLT_RIPPLE                 _T("Ripple 80-250 Hz")
#define  FLT_FAST_RIPPLE           _T("Fast Ripple 250-500 Hz")
#define  FLT_HFO				   _T("HFOs 80-600 Hz")
#define  FLT_VHFO				   _T("VHFOs > 600 Hz")

//define filter class  or kind of algorithm or class such as Butterworth, averaging, etc.
//use kind of class (KC to different from fourier transform
#define KA_FILT_ALGRM_UNKNOWN 	-1
#define KA_MOVING_AVERAGE		0
#define KA_BUTTERWORTH      	1
#define KA_BIQUAD      			2
#define KA_REMEZE           	3
#define KA_KAISER           	4
#define KA_CHEBYSHEV           	5
#define KA_FOURIER           	6

//define filter type or kind of filter such as low, high, etc.
//use kind of filter (KF to different from fourier transform
#define KF_UNKNOWN		    -1
#define KF_LOWPASS		    0
#define KF_HIGHPASS	        1
#define KF_BANDPASS	        2
#define KF_BANDREJECT	    3 //KF_BANDSTOP
#define KF_NOTCH	        3   //notch is band stop or band reject filter in narrow bands
#define KF_BANDPASS_0DG	    4
#define KF_BANDPASS_SQG	    5
#define KF_ALLPASS          6   /* all pass filter        */
#define KF_PKBANDEQ         7   /* Peaking band EQ filter */
#define KF_LOWSHELF         8   /* Low shelf filter       */
#define KF_HIGHSHELF        9  /* High shelf filter      */
#define KF_REMEZ_DIFFERENTIATOR   10  //mainly remez
#define KF_HILBERT          11  //mainly remez

#define FILTER_ORDER_MIN	    1 //MAXORDER	20
#define FILTER_ORDER_EVEN_MIN	2
#define FILTER_ORDER_DEFAULT	4
#define FILTER_ORDER_MAX	    20 //MAXORDER	20


//#define NOTCH_FILTER_MAX 6
typedef struct	FilterIirSpecX{
	int	bEnable;		/* 1=enable filter, 0=disable filter */
	int	nAlgrm;		/* filter algorithms or class */
	int	nType;		/* filter type, kind */
	double	dFrqHi;		/* high edge filter frequency (Hz) */
	double	dFrqLw;		/* low edge filter frequency (Hz) */
	double	dFrqBw;	/*  or bwn, noise bandwidth, band reject  width (Hz) or notch filter width */
	double	dSr;		/* sample rate (Hz) */

	int	    nOrder;	/* filter order */
	int 	nNCoef;		/* number of coefficient pairs */
	double	*pNum;	/* m_denominator iir coefficients [FILTER_ORDER_MAX]*/
	double	*pDen;	/* denominator iir coefficients [FILTER_ORDER_MAX]*/

	FilterIirSpecX()
	{
		bEnable = false;
		nAlgrm = KA_FILT_ALGRM_UNKNOWN;
		nType = KF_UNKNOWN;
		dFrqHi = 0.0;
		dFrqLw = 0.0;
		dFrqBw = 0.0;
		dSr = 0.0;
		nOrder = 0;
		nNCoef = 0;
		pNum = NULL;
		pDen = NULL;
	}

	~FilterIirSpecX()
	{
		clean();
	}

	int clean()
	{
		if (pNum) {
			delete pNum;
			pNum = NULL;
		}
		if (pDen) {
			delete pDen;
			pDen = NULL;
		}
		nNCoef = 0;
		return true;
	}

}FILTER_IIRSPECX;

#define NOTCH_FILTER_MAX 6

class   AFX_EXT_CLASS CFilterDcLtSetAcqxj {
public:
	CFilterDcLtSetAcqxj();
	~CFilterDcLtSetAcqxj();
public:
	int		m_nFilterAlgorithm;

	int m_nOrderLPHP;
	int m_nFilterTap;	  //number of coefficients;

 	BOOL	m_bHighPassFilter;
	double	m_dHighPassFilter;

	BOOL	m_bLowPassFilter;
	double	m_dLowPassFilter;

	BOOL	m_bNotchFilter[NOTCH_FILTER_MAX];      //this is also band reject/STOP;
	double	m_dNotchFilterEdgeLow[NOTCH_FILTER_MAX];
	double	m_dNotchFilterEdgeHigh[NOTCH_FILTER_MAX];

 	BOOL	m_bPowerLineNoise;
 	double m_dPowerLineNoiseCenter;
	double m_dPowerLineNoiseWidth;
	int    m_nPowerLineNoiseType;
	int    m_nPowerNoiseHarmonic;

  	BOOL	m_bBandpassFA;
 	double m_dBandpassFaEdgeLow;
	double m_dBandpassFaEdgeHigh;

  	BOOL	m_bBandpassB;
 	double m_dBandpassBedgeLow;
	double m_dBandpassBedgeHigh;

   	BOOL	m_bPeakQ;
    BOOL	m_bAllpass;
	double m_dAllpassPeakQ;

   	BOOL	m_bLowshelf;
 	double m_dLowshelf;
    BOOL	m_bHighshelf;
 	double m_dHighshelf;

	double m_dBiquadQ;
	double m_dBiquadGain;
	double m_dBiquadSlop;

	CPtrArray m_pAryFltSpc; //
  
 	BOOL	m_bDcOffSetAftFlt;
 	BOOL	m_bLinearTrendAftFlt;
	int		m_nDcTrendDataSelectMode;
	__int64	m_nDcLtDataSelectB;
	__int64	m_nDcLtDataSelectE;
 
	//this is for checking if the settings has been set;
	double  m_dSR4data;
	__int64 m_nSz4data;

	BOOL	m_bLoadRawData;
 	__int64	m_nOthers;//not use now;
public:

	CFilterDcLtSetAcqxj& operator =(const CFilterDcLtSetAcqxj& fltDcLtSt);
	int serializexj(CArchive& ar);
private:
	int serializexj20200409(CArchive& ar);
public:
	double getFilterBandWideHz(void);

	int cleanFilterSpec();
	int initFilterStd();
	int initFilterBsc();
	int getTotalFltBanks();
	int getDesinFlt();
};

/*
specifically for Butterworth filter;

*/
