#pragma once

#define X_d  0
#define Y_d  1
#define Z_d  2

#define QV2D  2				 //source vectors = 2;
#define QV3D  3				 //source vectors = 3;

#define SOURCE_ITEMS_MAX 4

#define CurrentDipole_Zero 1.0e-100 // Effective zero. 
#define CurrentDipole_LocationLimit 0.1 // 10 cm.
#define CurrentDipole_OrientLimit 1.57079632679489661923 //M_PI_2; // 90 deg.
#define CurrentDipole_MomentLimit 1.0e-7 // 100 nA-m. 
#define CurrentDipole_DefaultNormAmplitude 1.0e-9 // 1 nA-m.
#define kDefaultMegWhiteNoise 10.0e-15 // 10 fT
#define kDefaultEegWhiteNoise 40.0e-09 // 40 nV
#define kDefaultIntegrationOrder 2 
#define kMu 1.0e-7 

#define kOneNano 1.0e-9 
#define kMinTermsForExpansion 50 
#define kAbsoluteError 1.0e-6 
#define kRelativeError 1.0e-3 
#define kZero 1.0e-100 
#define kMinDistanceFromRefAxis 0.01 
//static const CPoint3Du	kZeroVector(0.0, 0.0, 0.0);
//static const CPoint3Du CurrentDipole_ZeroField(0.0, 0.0, 0.0);

/*
static const double CurrentDipole_Zero = 1.0e-100; // Effective zero. 
static const double CurrentDipole_LocationLimit = 0.1; // 10 cm.
static const double CurrentDipole_OrientLimit = 1.57079632679489661923;//M_PI_2; // 90 deg.
static const double CurrentDipole_MomentLimit = 1.0e-7; // 100 nA-m. 
static const double CurrentDipole_DefaultNormAmplitude = 1.0e-9; // 1 nA-m.
const double kDefaultMegWhiteNoise = 10.0e-15;	// 10 fT
const double kDefaultEegWhiteNoise = 40.0e-09;	// 40 nV
const __int64 kDefaultIntegrationOrder = 2;
static const double 	kMu = 1.0e-7;

static const double 	kOneNano = 1.0e-9;
static const __int64 	kMinTermsForExpansion = 50;
static const double 	kAbsoluteError = 1.0e-6;
static const double 	kRelativeError = 1.0e-3;
static const double 	kZero = 1.0e-100;
static const double		kMinDistanceFromRefAxis = 0.01;
//static const CPoint3Du	kZeroVector(0.0, 0.0, 0.0);
//static const CPoint3Du CurrentDipole_ZeroField(0.0, 0.0, 0.0);
 */


//CMEGVolumLocal02MNL
#define MNE_I     0
#define MNE_II    1
#define DSPM      2
#define SLORETA   3

#define MNL_SUB01  0
#define MNL_SUB02  1


//CBeamFormer00
#define BEAMFORM_TYPE_LCMV      0  //My localization methods
#define BEAMFORM_TYPE_PSEUDZ    1  //My localization methods
#define BEAMFORM_TYPE_PSEUDT    2  //
#define BEAMFORM_TYPE_LtCLinv   3  //	 LCL^-1
#define BEAMFORM_TYPE_LtCLinv_LtLinv   4  //	 LCL^-1
#define BEAMFORM_TYPE_WtCW      5  //	 LCL^-1
#define BEAMFORM_TYPE_RT_HCHCH  6 //
#define BEAMFORM_TYPE_RT_CBBCB  7 //
#define BEAMFORM_TYPE_RT_NUTLCMV  8 //

#define ACTIVEINDEX_TYPE_SUMXYZ      0  //Sum 3 direction and then divide;
#define ACTIVEINDEX_TYPE_DIVIDXYZ    1  //divide 3 direction and then sum;

#define VIRTSNS_TYPE_CB_BCB      0  //Sum 3 direction and then divide;
#define VIRTSNS_TYPE_HCH_HC      1  //divide 3 direction and then sum;

#define ONE_STAT_BASIC  0
#define ONE_STAT_PSEUZ  1

#define TWO_STAT_DIFSRC  0  //Differential source (D0)
#define TWO_STAT_DIFZDV  1  //Differential Z-deviate (D1)
#define TWO_STAT_PSEUDT  2  //Pseudo Student's 'T' statistic (D2)
#define TWO_STAT_PSEUDF  3  //Pseudo F-ratio of active/control source (D3)

#define BEAMFORM_SUB01 0
#define BEAMFORM_SUB02 1
 

class CDefineSourceImaging
{
public:
	CDefineSourceImaging();
	~CDefineSourceImaging();
};

