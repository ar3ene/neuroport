#pragma once

class  AFX_EXT_CLASS CFilterDcLtSettingxj
{
public:
	CFilterDcLtSettingxj(void);
	~CFilterDcLtSettingxj(void);

public:
	int		m_nFilterAlgorithm;

	BOOL	m_bLowPassFilter;
	BOOL	m_bHighPassFilter;
	BOOL	m_bBandPassFilter;
	BOOL	m_bNotchFilter;      //this is also band reject;
	BOOL	m_bPowerLineNoise;
	double	m_dLowPassFilter;
	double	m_dHighPassFilter;
	double m_dBandPassEdgeLow;
	double m_dBandPassEdgeHigh;
	double	m_dNotchFilterEdgeLow;
	double	m_dNotchFilterEdgeHigh;
	double m_dPowerLineNoiseCenter;
	double m_dPowerLineNoiseWidth;
	int    m_nPowerLineNoiseType;
	int    m_nPowerNoiseHarmonic;

	//this is depending on the algorithsm;
	int m_nFilterOrder;
	int m_nFilterTap;	  //number of coefficients;
	double	m_dBandTransition;
	double	m_dPassBandWeight;
	double	m_dStopBandWeight;

	int m_nGDensity;
	double m_dPassRipple;
	double m_dStopAtten;
	double m_dAGainPass;
	double m_dAGainStop;

	///2011_01_16
	int m_nOrderLP;
	double	m_dLPtran;
	double	m_dLPWtPass;
	double	m_dLPWtStop;

	int m_nOrderHP;
	double	m_dHPtran;
	double	m_dHPWtPass;
	double	m_dHPWtStop;

	int m_nOrderBP;
	double	m_dBPtran;
	double	m_dBPWtPass;
	double	m_dBPWtStop;

	int m_nOrderNF;
	double	m_dNFtran;
	double	m_dNFWtPass;
	double	m_dNFWtStop;

	int m_nOrderPN;
	double	m_dPNtran;
	double	m_dPNWtPass;
	double	m_dPNWtStop;

	///2011_01_16
	int m_nFilterRepetition;
 
	BOOL	m_bDcOffSetBfFlt;//dc offset before filter;
	BOOL	m_bDcOffSetAftFlt;
	BOOL	m_bLinearTrendBfFlt;
	BOOL	m_bLinearTrendAftFlt;
	int		m_nDcTrendDataSelectMode;
	__int64	m_nDcLtDataSelectB;
	__int64	m_nDcLtDataSelectE;

	BOOL m_bFilter2Vc;// filter apply to virtual channel
	BOOL m_bDcLt2Vc;// filter apply to virtual channel
	BOOL m_bLoadRawData;

	//this is for checking if the settings has been set;
	double  m_dSR4data;
	__int64 m_nSz4data;
	__int64	m_nOthers;//not use now;
public:

	CFilterDcLtSettingxj& operator =(const CFilterDcLtSettingxj& fltDcLtSt);
	int serializexj(CArchive& ar);
private:
	int serializexj20090728(CArchive& ar);
	int serializexj20091007(CArchive& ar);
	int serializexj20110116(CArchive& ar);
public:
	double getFilterBandWideHz(void);

};
