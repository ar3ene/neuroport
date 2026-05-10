#pragma once

#pragma warning (disable:4305)	  //warning C4305: 'initializing' : truncation from 'double' to 'const float'
#pragma warning (disable:4267)  // warning c4267: conversion from 'size_t' to 'int', possible loss of data
#pragma warning (disable:4244)    //warning C4244	conversion from 'double' to 'float'


/*
typedef enum {
eMEGReference, // MEG sensors located above the helmet,// measures background noise
eMEGReference1,
eMEGReference2,
eMEGReference3,
eMEGSensor, // MEG sensors located in the helmet, measures
// head and background noise
eMEGSensor1,
eMEGSensor2,
eMEGSensor3,
eEEGRef, // EEG unipolar sensors that are not on the // scalp

eEEGSensor, // EEG unipolar sensors that are on the scalp
eADCRef,
eADCAmpRef = eADCRef, // ADC amp channels from UPI/PIU
eStimRef, // Stimulus channel for MEG41

eTimeRef, // Time ref coming from video channel
ePositionRef, // Unused now, could measure position and
// orientation of dipole
eDACRef, // DAC channel from UPI or HLU
eSAMSensor, // SAM channel derived through data analysis
eVirtualSensor,// Virtual channel derived by combining 2 or
// more physical channels
eSystemTimeRef, // System time showing elapsed time since trial
// started
eADCVoltRef, // ADC volt channels from UPI
eStimAnalog, // Analog trigger channels
eStimDigital, // Digital trigger channels
EEGBipolar, // EEG bipolar sensor, that will not be on the
// scalp
eEEGAflg, // EEG ADC Over range flags
eMEGReset, // MEG resets - counts sensor jumps/resets for
// cross talk purposes
eDipSrc, // Dipole source
eSAMSensorNorm, // Normalized SAM channel derived through
// data analysis
eOtherRef, // Any other type of sensor not mentioned,but
// is still valid
eInvalidType // An invalid sensor

} SensorType;//500;
*/

// 'SENSOR' -- the PHYSICAL MEG sensor data
//typedef struct {
//	FIELD		origin;		// sensor origin vectors
//	COIL		*Coil;		// Coil[] -- coil array for sensor
//	int		NumCoils;	// number of coils in sensor
////	double		gain;		// sensitivity (Tesla/Volt)
//	double		LocalSphere[3];	// local sphere origin for sensor
//} SENSOR;
/*
typedef struct
{
Int16  		sensorTypeIndex;
Int16		originalRunNum;
CoilType	coilShape;
SDouble		properGain; 		/* may be corrected
SDouble		qGain;
SDouble		ioGain;
SDouble		ioOffset;
Int16		numCoils;
Int16 		grad_order_no;
long 		stimPolarity;
CoilRec_ext	coilTbl[MAX_COILS];
CoilRec_ext	HdcoilTbl[MAX_COILS];
} __PACKED__  NewSensorResRec;
//for MEG sensor: 2 coils and one direction;
//the CTF coil orientation of the two coils are just reversed for example; r1=1.0, r2=-1.0;
//CTF sensor may have more than one coil.
*/
// 'PROTO' -- prototype sensor
//typedef struct {
//	int		NumCoils;	// number of coils in sensor
//	double		Offset[4];	// Offset[] -- coil baseline array
//	double		Radius[4];	// Radius[] -- coil radius array
//	int		SenseTurns[4];	// SenseTurns[] -- sense-turn array
//	double		gain;		// sensor gain (T/V)
//} PROTO;


typedef enum
{ //Geoometry type;
	GEOM_NONE = 0,
	GEOM_MEG_SNSR,
	GEOM_EEG_ELTD,
	GEOM_STIM_TRIG, //GEOM_VCM_WTS,  
	GEOM_MSC_INFO, 
	GEOM_SNS_ACC   //Accellation;
}GEOMTYPE;

typedef enum
{ //this contains  channel type; //CTF sensor type and
	CHNL_TYPE_INVALID = -1, // An invalid channel 
	CHNL_TYPE_NONE = 0, // An invalid channel 

	CHNL_TYPE_ALL_MXG_BEGIN = 9, //all type of magnetic channels such as MEG, MCG, etc  
	CHNL_TYPE_MEG_REF = 10, //old is 0? MEG sensors located above the helmet,// measures background noise 
	CHNL_TYPE_MEG_REF1, //Reference 1st-order gradiometer channel
	CHNL_TYPE_MEG_REF2, //Reference 2nd-order gradiometer channel
	CHNL_TYPE_MEG_REF3, //Reference 3rd-order gradiometer channel
	CHNL_TYPE_MCG_REF = 20, // MCG resets - counts sensor jumps/resets for;MEG resets (counts sensor jumps for crosstalk purposes)

	CHNL_TYPE_MEG_SNSR = 100, // MEG sensors located in the helmet, measures head and background noise
	CHNL_TYPE_MEG_SNSR1, //Sensor 1st-order gradiometer channel located in head shell
	CHNL_TYPE_MEG_SNSR2, //Sensor 2nd-order gradiometer channel located in head shell
	CHNL_TYPE_MEG_SNSR3, //Sensor 3rd-order gradiometer channel located in head shell

	CHNL_TYPE_MEG_AVERAGE = 110, //AVERAGE OF ALL measuring sensor;

	CHNL_TYPE_MCG_SNSR = 120, // MCG resets - counts sensor jumps/resets for;MEG resets (counts sensor jumps for crosstalk purposes)
	CHNL_TYPE_MkG_SNSR = CHNL_TYPE_MCG_SNSR, // MCG resets - counts sensor jumps/resets for;MEG resets (counts sensor jumps for crosstalk purposes)
	CHNL_TYPE_MkG_REFE = 140, // MCG resets - counts sensor jumps/resets for;MEG resets (counts sensor jumps for crosstalk purposes)

	CHNL_TYPE_BAD_MEG_SNSR,// = 2000, //don' use it; we use bad or godd for all channels 
	CHNL_TYPE_MEG_RESET = 200, // MEG resets - counts sensor jumps/resets for;MEG resets (counts sensor jumps for crosstalk purposes)
	CHNL_TYPE_ALL_MXG_END = 209, //all type of magnetic channels such as MEG, MCG, etc 


	CHNL_TYPE_ALL_EXG_BEGIN = 299, //All electrical channels, such as scalp EEG, iEEG, SEEG, SEEG, EKG;
	CHNL_TYPE_EEG_REF = 300, // EEG unipolar sensors that are not on the scalp 
	CHNL_TYPE_EEG_GRND,      // EEG ground channel; 
	CHNL_TYPE_EEG_SNSR,        // EEG unipolar sensors that are on the scalp 
	CHNL_TYPE_EEG_BIPOLAR,   // recorded EEG bipolar sensor (such as EMG, etc)  that will not be on the scalp
	CHNL_TYPE_EOG_CH = 310, // Digital  channels
	CHNL_TYPE_EMG_CH = 320, // Digital  channels
	CHNL_TYPE_ECG_CH = 330, // Digital  channels  or EKG?
	CHNL_TYPE_EKG_CH = CHNL_TYPE_ECG_CH, // Digital  channels  or EKG?

	CHNL_TYPE_EEG_INTRACRANIAL = 340, // intracranial EEG
	CHNL_TYPE_IEEG_CH = CHNL_TYPE_EEG_INTRACRANIAL, // intracranial EEG

	CHNL_TYPE_EEG_STEREO = 350, // intracranial EEG
	CHNL_TYPE_SEEG_CH = CHNL_TYPE_EEG_STEREO, // intracranial EEG

	CHNL_TYPE_EEG_AVERAGE = 360, // EEG measuring channels 

	CHNL_TYPE_EEG_FIDUC_Pt, //fiducial points
	CHNL_TYPE_BAD_EEG_SNSR,//don' use it;
	CHNL_TYPE_EEG_OVER_RANGE_FLAG, // EEG ADC Over range flags
	CHNL_TYPE_ALL_EXG_END = 309, //All electrical channels, such as scalp EEG, iEEG, SEEG, SEEG, EKG;


	CHNL_TYPE_ADC = 400,    //ADC amp channels from HLU or PIU (old electronics)
	CHNL_TYPE_ADC_AMP = CHNL_TYPE_ADC, // ADC amp channels from UPI/PIU 
	CHNL_TYPE_DAC,	//DAC channel from UPI or HLU ;//DAC channel from ECC or HLU
	CHNL_TYPE_ADC_VOLT, // ADC volt channels from UPI //ADC volt channels from ECC

	CHNL_TYPE_ANALOG=420, // ADC volt channels from UPI //ADC volt channels from ECC

	CHNL_TYPE_STIM = 600, // Stimulus channel for MEG41 
	CHNL_TYPE_STIM_ANALYOG, // Analog trigger channels
	CHNL_TYPE_STIM_DIGITAL, // Digital trigger channels
	CHNL_TYPE_STIM_KEYBOARD, // Digital trigger channels
	CHNL_TYPE_STIM_MOUSE_DOWN, // Digital trigger channels
	CHNL_TYPE_STIM_MOUSE_UP, // Digital trigger channels

	CHNL_TYPE_TASK, // Digital trigger channels

	CHNL_TYPE_BIO_CH=630, // Analog  channels
	CHNL_TYPE_RESP_CH, // Digital  channels
	CHNL_TYPE_MISC_CH, // Digital  channels

	/** Quaternion channels for head position monitoring*/
	CHNL_TYPE_QUAT_0 = 670, //   700                 /* Quaternion parameter q0; obsolete for unit quaternion */
	CHNL_TYPE_QUAT_1, //   701                 /* Quaternion parameter q1; rotation */
	CHNL_TYPE_QUAT_2, //   702                 /* Quaternion parameter q2; rotation */
	CHNL_TYPE_QUAT_3, //   703                 /* Quaternion parameter q3; rotation */
	CHNL_TYPE_QUAT_4, //   704                 /* Quaternion parameter q4; translation */
	CHNL_TYPE_QUAT_5, //   705                 /* Quaternion parameter q5; translation */
	CHNL_TYPE_QUAT_6, //   706                 /* Quaternion parameter q6; translation */
	CHNL_TYPE_HPI_G, //    707                 /* Goodness-of-fit in continuous hpi */
	CHNL_TYPE_HPI_ERR, //  708                 /* Estimation error in continuous hpi */
	CHNL_TYPE_HPI_MOV, //  709                 /* Estimated head movement speed in continuous hpi */
	/* new channel types introduced in aquarius below */
	CHNL_TYPE_SYST,//_CH, //  900
	CHNL_TYPE_IAS,//_CH, //   910
	CHNL_TYPE_EXCI,//_CH, //  920

	CHNL_TYPE_TIME = 700, // Time ref coming from video channel 
	CHNL_TYPE_TIME_SYSTEM, // System time showing elapsed time since trial started 

	CHNL_TYPE_POSITION = 800, // Unused now, could measure position and orientation of dipole 
	CHNL_TYPE_HEADLOCATION_ANGLE = 1000, //!< Orientation of head localization field
	CHNL_TYPE_HEADLOCATION_EXTRACT, //!< Extracted signal from each sensor of field generated by each localization coil
	CHNL_TYPE_HEADLOCATION_FITERROR, //!< Fit error from each head localization head coil

	CHNL_TYPE_ACCELERAT = 900, //!< Fit error from each head localization head coil
	CHNL_TYPE_ACCELERAT_LEFT, //!< Fit error from each head localization head coil
	CHNL_TYPE_ACCELERAT_UP, //!< Fit error from each head localization head coil
	CHNL_TYPE_ACCELERAT_FORWARD, //!< Fit error from each head localization head coil

	CHNL_TYPE_SUPP_CHNL = 3000, //!< Supplementary channels, MEGReset and EEG_AFLG

	CHNL_TYPE_OTHER = 4000, // Any other type of sensor not mentioned,but is still valid 

	/* source, virtual sensor/electrode are in different data sets;
	we keep them for importing data and back compatible only
	*/

	//CHNL_TYPE_DIPOLE_WAVE_CH, //   1000	   /* Dipole time curve */ =CHNL_TYPE_DIPOLE_SOURCE 
	CHNL_TYPE_GOODNESS_FIT = 5000,//_CH, //  1001	   /* Goodness of fit */

	CHNL_TYPE_DIPOLE_SOURCE, // Dipole source data analysis// cross talk purposes

	CHNL_TYPE_SAM_SNSR = 900, // SAM channel derived through data analysis
	CHNL_TYPE_SAM_SNSR_NORMAL, // Normalized SAM channel derived through// cross talk purposes

	CHNL_TYPE_VIRTUAL_EEG_CHNL,    // Virtual channel derived by combining 2 or  more physical EEG channels 
	CHNL_TYPE_VIRTUAL_MEG_SNSR,    // Virtual channel derived by combining 2 or  more physical MEG channels 
	CHNL_TYPE_VIRTUAL_SRC_SNSR,    // Virtual channel derived by computing source;





}MEG_EEG_CHNL_TYPE;//MEG and EEG channel type //MEGSensorType;//500;, it more like physical type. 

typedef enum
{
	MSNS_COIL_TYPE_INVALID = -1, // MEG sensors located above the helmet,// measures background noise 
	MSNS_COIL_TYPE_NONE = 0,     // MEG sensors located above the helmet,// measures background noise 

	//old Neuromag system
	MSNS_COIL_TYPE_NM_122 = 10,   ///**< Neuromag 122 coils */
	MSNS_COIL_TYPE_NM_24 = 11,        ///**< Old 24 channel system in HUT */ */
	MSNS_COIL_TYPE_NM_MCG_AXIAL = 12,        ///**< Old 24 channel system in HUT 
	MSNS_COIL_TYPE_MCG_42 = 20,  /**< For testing the MCG software */

	//CTF 
	MSNS_COIL_TYPE_MEG_REF = 100, // MEG sensors located above the helmet,// measures background noise 
	MSNS_COIL_TYPE_MEG_REF1, //Reference 1st-order gradiometer channel
	MSNS_COIL_TYPE_MEG_REF2, //Reference 2nd-order gradiometer channel
	MSNS_COIL_TYPE_MEG_REF3, //Reference 3rd-order gradiometer channel
	//this is from the FIFF file;
	MSNS_COIL_TYPE_CTF_REF_MAG, //Sensor 2nd-order gradiometer channel located in head shell
	MSNS_COIL_TYPE_CTF_REF_AXIAL_GRD, //Sensor 3rd-order gradiometer channel located in head shell
	MSNS_COIL_TYPE_CTF_REF_PLANAR_GRD, //Sensor 3rd-order gradiometer channel located in head shell

	MSNS_COIL_TYPE_MEG_GRD = 140, // MEG sensors located in the helmet, measures head and background noise
	MSNS_COIL_TYPE_MEG_GRD1, //Sensor 1st-order gradiometer channel located in head shell
	MSNS_COIL_TYPE_MEG_GRD2, //Sensor 2nd-order gradiometer channel located in head shell
	MSNS_COIL_TYPE_MEG_GRD3, //Sensor 3rd-order gradiometer channel located in head shell


	//neuromag	planar sensor or gradiometer
	MSNS_COIL_TYPE_VV_PLANAR_W = 311,   //#define     3011  /**< VV prototype wirewound planar sensor */
	MSNS_COIL_TYPE_VV_PLANAR_T1 = 312,    //#define    3012  /**< Vectorview SQ20483N planar gradiometer */
	MSNS_COIL_TYPE_VV_PLANAR_T2 = 313,    //#define    3013  /**< Vectorview SQ20483N-A planar gradiometer */
	MSNS_COIL_TYPE_VV_PLANAR_T3 = 314,    //#define       3014  /**< Vectorview SQ20950N planar gradiometer */
	//neuromag magnetometer
	MSNS_COIL_TYPE_VV_MAG_W = 321,  //#define          3021  /**< VV prototype wirewound magnetometer */
	MSNS_COIL_TYPE_VV_MAG_T1 = 322,  //#define        3022  /**< Vectorview SQ20483N magnetometer */
	MSNS_COIL_TYPE_VV_MAG_T2 = 323,  //#define         3023  /**< Vectorview SQ20483-A magnetometer */
	MSNS_COIL_TYPE_VV_MAG_T3 = 324,   //#define        3024  /**< Vectorview SQ20950N magnetometer */

	//BTI ? Biomag?
	MSNS_COIL_TYPE_MAGNES_MAG = 401,  //#define         3023  /**< Vectorview SQ20483-A magnetometer */
	MSNS_COIL_TYPE_MAGNES_GRAD = 402,   //#define        3024  /**< Vectorview SQ20950N magnetometer */

	MSNS_COIL_TYPE_MKG = 600,        ///**< Old 24 channel system in HUT 
	MSNS_COIL_TYPE_MKG_SNS = 610,  /**< For testing the MCG software */
	MSNS_COIL_TYPE_MKG_REFE = 630,  /**< For testing the MCG software */

	//OPM sensor Quspin
	MSNS_OPM_TYPE_SNS = 700,   // 
	//
	MSNS_OPM_TYPE_REF = 800,

}MSNS_HDW_USE_TYPE; // MSNS_COIL_TYPE;//MEG sensory type;

#define MESNS_HDW_MODE_NONE -1
#define MESNS_HDW_MODE_SQUID 0
#define MESNS_HDW_MODE_OPM   1
//typedef enum
//{
//	MSNS_OPM_TYPE_INVALID = -1, // MEG sensors located above the helmet,// measures background noise 
//	MSNS_OPM_TYPE_NONE = 0,     // MEG sensors located above the helmet,// measures background noise 
//
//	//Quspin
//	MSNS_OPM_TYPE_SNS = 10,   // 
//
//	MSNS_OPM_TYPE_REF = 100,        //
// 
//
//}  MSNS_VAPOR_TYPE;//MEG sensory type;
//


typedef enum
{
	ELECTROD_TYPE_EEG_REF = 0, // EEG unipolar sensors that are not on the scalp 
	ELECTROD_TYPE_EEG_GRND,      // EEG ground channel; 
	ELECTROD_TYPE_EEG_SNSR,        // EEG unipolar sensors that are on the scalp 
	ELECTROD_TYPE_EEG_BIPOLAR,   // recorded EEG bipolar sensor (such as EMG, etc)  that will not be on the scalp
	ELECTROD_TYPE_EOG_CH, // Digital  channels
	ELECTROD_TYPE_EMG_CH, // Digital  channels
	ELECTROD_TYPE_ECG_CH, // Digital  channels
	ELECTROD_TYPE_IEEG_CH, // Digital  channels
	ELECTROD_TYPE_SEEG_CH, // Digital  channels
	ELECTROD_EEG_OVER_RANGE_FLAG, // EEG ADC Over range flags
}EEG_ELECTROD;

#define IS_NEUROMAG_W_SNS(c) (int((c)/100) == 3)

typedef enum MEG_CoilShapeType
{
	COIL_SHAP_UNKNOWN = 0,
	COIL_SHAP_CIRCULAR = 1, //1
	COIL_SHAP_SQUARE,     //2
	//CLTP_VOLTMETER = CLTP_CIRCULAR, 
	//CLTP_AMMETER = CLTP_SQUARE 
}MEG_CoilShapeType;//417;

typedef enum MEG_OPMShapeType {
	OPM_SHAP_UNKNOWN = 0,
	OPM_SHAP_CIRCULAR = 1, //1
	OPM_SHAP_SQUARE,     //2 
}MEG_OPMShapeType;//417;

// 'FIELD' -- position & orientation vector (either Cartesian or spherical)
typedef struct MEG_FIELD
{
	double		p[3];		// position vector of field point
	double		o[3];		// orientation vector of field point
}MEG_FIELD;

#define MAX_GRAD4SNS		8 // replace for coil or vapor
#define MAX_COILS4SQUIDSNS		MAX_GRAD4SNS //8	maximum is 3;
#define MAX_OPM4GRDMGSNS		MAX_GRAD4SNS //8	maximum is 3;

#define MEG_ZERO 		(1.0e-100)   //DOUBLE RANGE +/?1.7e308   //metisa



#define RHO_m		0
#define THETA_m		1
#define PHI_m		2


//here is the way to calculate the magnetic field (field vector), flux;
#define FWDM_POINTCOIL_UNKNOW          -1
#define FWDM_POINTCOIL_SAMTNG           0
#define FWDM_POINTCOIL_SAMXJ            1
#define FWDM_POINTCOIL_SARVASCTF        2
#define FWDM_POINTCOIL_SARVASNUT        3
#define FWDM_POINTCOIL_CUFFINFIELDTRIP  4
#define FWDM_POINTCOIL_BIOTSAVART       5
#define FWDM_POINTCOIL_GRYNSZPAN        6

//the mode of forward resolution which simulates the measured data
//this include manufaturer's gain, sensor weights and special factors;
#define MAGFWDMD_SNSR_STD       0
#define MAGFWDMD_SNSR_CTF       1
#define MAGFWDMD_SNSR_BTI       2
#define MAGFWDMD_SNSR_NEUROMAG  3
#define MAGFWDMD_SNSR_YOKOGAWA  4

#define POINT_TANG_0STD   0
#define POINT_TANG_1CTF   1
#define POINT_TANG_2SAM   2
#define POINT_TANG_3NUT   3

#define mu0_4pix 1.0
#define mu0_4pi 1.0e-7
#define CMFS_m_nAm_pT 1.0e-7 //magnetic unit;
#define CMFS_cm_nAm_pT 1.0e-9     //magnetic unit;
#define CMFS_mm_nAm_pT 1.0e-10    //magnetic unit;
#define CMFS_fT2T 1.0e-15  //conversion factor from fT to T

//const double	mu0_4pix = 1.0;
//const double	mu0_4pi = 1.0e-7;
//const double	CMFS_m_nAm_pT = 1.0e-7;     //magnetic unit;
//const double	CMFS_cm_nAm_pT = 1.0e-9;     //magnetic unit;
//const double	CMFS_mm_nAm_pT = 1.0e-10;    //magnetic unit;
//const double	CMFS_fT2T = 1.0e-15;    //conversion factor from fT to T


#define SNS_PICK_TYPE_LFD 0	  //lead field
#define SNS_PICK_TYPE_BCM 1	  //computed magnetic fields;
#define SNS_PICK_TYPE_CXC 2	  //computed magnetic fields based channel-cross-channel;

#define SI_TYPE_PATTNMATCH 0	  //pattern match: correlation, covariance or golf
#define SI_TYPE_SPATIOFILT 1	  //spatiofilter;


//sensor sort type (to a source, only a group of sensor is sensitive, other sensor is sensitive to "noise");
#define	 FWD2INV_SNSBEAM_ALL         0   //use all sensor as beam;
#define	 FWD2INV_SNSBEAM_LFNML       1   //use leadfield normal to sort (select) sensor beam
#define	 FWD2INV_SNSBEAM_LFNMX       2   //use leadfield normal and vector (direction) to sort (select) sensor beam, do our best to find the best sensors;
#define	 FWD2INV_SNSBEAM_LFVCT       3   //use leadfield vector (direction) to sort	(select) sensor beam;
#define	 FWD2INV_SNSBEAM_SRCW        4   //use SOURCE WEIGHT (direction) to sort	(select) sensor beam;
#define	 FWD2INV_SNSBEAM_PROX        5   //use other methods o sort	(select) sensor beam;

#define MTIMSNS_MAX 9			// the maximum number of matrix for time-sensor data; //9 for cells assembling image;

#define INVSMODE_TIM_ILF 0       //inverse leadfield;
#define INVSMODE_TIM_SVD 1       //inverse leadfield;
#define INVSMODE_TIM_LUD 2       //inverse leadfield;
#define INVSMODE_TIM_QRD 3       //inverse leadfield;


//#define PM_SNS_PTS_AMP       0  //the amplitude of sensor data;
//#define PM_SNS_PTS_GRD       1  //the contour or differences between sensor;

#define SRC_SNS_PM_MODE_BEST    0	  //Best Select;
#define SRC_SNS_PM_MODE_1       1	  //Best Select;
#define SRC_SNS_PM_MODE_2       2	  //improved some way FOR CAI
#define SRC_SNS_PM_MODE_3       3
#define SRC_SNS_PM_MODE_4       4
#define SRC_SNS_PM_MODE_5       5
#define SRC_SNS_PM_MODE_6       6
#define SRC_SNS_PM_MODE_7       7

#define CTL_STAT_BUF_SIZE      10
#define MAX_ITM_SRC_SNS_PM      6
#define MIN_KEY_SNS_SRC_PM      3


//from MEG Basic ProcessAmpCxcDllxj
#define MAX_CXC_PRCS  3
#define CXC_PRCS0  0
#define CXC_PRCS1  1
#define CXC_PRCS2  2

#define SRCSCAN_AMPCXC_AMP 0		  //test amp
#define SRCSCAN_AMPCXC_CXC 1		  //test CXC
#define SRCSCAN_AMPCXC_MIX 2		  //test amp and Cxc

#define SRCSCAN_AMPCXC_CXC_SUB 0		  //test each sub-routine
#define SRCSCAN_AMPCXC_CXC_ADD 1		  //test each sub-routine
#define SRCSCAN_AMPCXC_CXC_TIM 2		  //test each sub-routine
#define SRCSCAN_AMPCXC_CXC_COV 3		  //test each sub-routine

#define SRCSCAN_AMPCXC_MIX_AMPSUBADD 0		  //test each sub-routine
#define SRCSCAN_AMPCXC_MIX_AMPSUBTIM 1		  //test each sub-routine
//---------------------------------------

#define DATA_FILTER_NONE		0		// NO FILTER
#define DATA_FILTER_CRNT		1		// CURRENT FILTER
#define DATA_FILTER_MULT		2		// MULTIPLE FILTER one

#define SRC_IMG_LFD_BCM_BEST_MATCH               0  //
#define SRC_IMG_LFD_PICK_AMP_MATCH               1  //
#define SRC_IMG_LFD_PICK_GRD_MATCH               2  // 
#define SRC_IMG_BCM_PICK_AMP_MATCH               3  //
#define SRC_IMG_BCM_PICK_GRD_MATCH               4  //


#define SRC_IMG_ALG_CXC_UNKOWN        -1  //
#define SRC_IMG_ALG_CXC_PTNMAT        0  //pattern match 
#define SRC_IMG_ALG_CAI_BEAMFM        1  //Beamforming



//conventional godness of fit: (1-dDif/Mag)*100 -> 99~20 range is used in the ccgBcmpBea03A;
//#define GOFTYPE_B1D          0	 // (Bc*Bc)/dDif 
//#define GOFTYPE_ErP          1   // ctf style error percentage: dif/mag -> 1~50; 
//#define GOFTYPE_M1D          2	 // mag/dDif: signal strength;
//#define GOFTYPE_M2D          3	 // mag/(dDif^2): signal strength;
//#define GOFTYPE_MBD          4	 // sqrt(Bm*Bc)/(dDif): signal strength;

//
//#define STcgcM_CODETYP_NMLM    0	  //keep the normal in 3Direction;
//#define STcgcM_CODETYP_Acgc    1	  //average CGC for spatial and temporal;

//
//#define PMGRDBUFSZ           4 //buffer size;two measured, two computed;
//
//#define PMGRDBUFFm           0
//#define PMGRDBUFFc           1
//#define PMGRDBUFFms          2
//#define PMGRDBUFFcs          3


//class AFX_EXT_CLASS CSrcSnsSortAmpMatch
	
#define PMGRDBUFSZ           4 //buffer size;two measured, two computed;

#define PMGRDBUFFm           0
#define PMGRDBUFFc           1
#define PMGRDBUFFms          2
#define PMGRDBUFFcs          3

//srcscanbaseicPrcs
#define STATISTIC_VOXEL_TYPE_KURT	 0
#define STATISTIC_VOXEL_TYPE_SKEW	 1
#define STATISTIC_VOXEL_TYPE_STDV	 2

#define SK_SKEW_KURT_NUM       3

//CSrcMomentDirPrcs
#define SRC_IMG_ALG_CAI_WAVUNKNOWN    -1  //
#define SRC_IMG_ALG_CAI_WAV_PM         0  //pattern match 
#define SRC_IMG_ALG_CAI_WAV_MNX        1  //Minimal normal and subtype;

#define SV_MULTI_TRIAL_ACUM_RAW  0 //source-voxel accumulated with raw value (negative or positive);
#define SV_MULTI_TRIAL_ACUM_ABS  1 //source-voxel accumulated with absolute value (all positive);

#define BASIC_PROG_INFO_TIMEDATA_VOLUMSRCSCAN _T("VolumSourceScan(TimeData) ")

#define WMU_VSL_UPDATINFO  (WM_APP+9)   //WMU-> Volumetric source localization update;
#define WMU_VSL_ENDREPORT  (WM_APP+10)  //WMU-> Volumetric source localization end reports;

#define MGOF_ERR_MAX 3.402823466e+38F	//MAXFLOAT;
#define MAX_SRCTIMEWINDOW 12000		    //12 k;
#define MAX_VIRTSNS_SAMPLE 36000		//12 k*3;
#define MAX_ITM4VOX_SI    90		    //12 k;

#define MOM2SRC_RAW  0  //~3 moment as it is
#define MOM2SRC_RMS  1  //Root-mean-squre of the moments;
#define MOM2SRC_DIR  2  //~3 moment/rms;

//CVoxelProduceStore
#define SV_STORE_ACUM_RAW  0 //source-voxel accumulated with raw value (negative or positive);
#define SV_STORE_ACUM_ABS  1 //source-voxel accumulated with absolute value (all positive);

//

//data type;
#define TRIAL_TYPE_NONE     0
#define TRIAL_TYPE_RECORD   1
#define TRIAL_TYPE_AVERAGE  2
#define TRIAL_TYPE_2TRL_SUB 3
#define TRIAL_TYPE_2TRL_ADD 4
#define TRIAL_TYPE_2TRL_TIM 5
#define TRIAL_TYPE_2TRL_DVD 6
#define TRIAL_TYPE_NEW_DROP 7
#define TRIAL_TYPE_VCWAVE2XEEG 8
#define TRIAL_TYPE_AI_PRCS_DATA 9
//Montage, specifically for EEG;

#define MONTAGE_CLASS_COMMON_REF  0 //use a common reference, which is reversible;
#define MONTAGE_CLASS_INDIVID_REF 1	//use special refence for each lead, which is not reversible;


#define ME_MONTAGE_NONE     -1
#define ME_MONTAGE_COM_REF_A1A2      0   //A1 + A2
#define ME_MONTAGE_COM_REF_MASTOID   1   //A1 + A2
#define ME_MONTAGE_COM_REF_CHESTNECK 2  //neck-chest reference to minimize EKG
#define ME_MONTAGE_COM_REF_CZ        3  //neck-chest reference to minimize EKG
#define ME_MONTAGE_COM_REF_NOSE      4  //neck-chest reference to minimize EKG
#define ME_MONTAGE_COM_REF_AVG       5
#define ME_MONTAGE_INDVD_REF_AVG_WTD 6
#define ME_MONTAGE_INDVD_REF_LGTD    7 //LONGITUDINAL bipolar
#define ME_MONTAGE_INDVD_REF_TRSV    8//transverse bipolar bipolar
#define ME_MONTAGE_INDVD_REF_LAPLACIAN   9
#define ME_MONTAGE_CUSTOM_REF       10



#define MEG_DEWAR_ROIPARAM  9

#define MDEWAR_ROISHAPE_RECT  0 //rectangle
#define MDEWAR_ROISHAPE_ARCA  1 //arc of 360 angle (or sphere);
//


#define SAMPLING_RATE_MIN 10e-16 //0.0000000000001		 //for computing latency;

//data type;
#define DATA_TYPE_MEG 1
#define DATA_TYPE_EEG 2
#define DATA_TYPE_BME 3 //both MEG and EEG;
#define DATA_TYPE_EDF  4 //EDF
#define DATA_TYPE_EDFP 5 //EDF PLUS
#define DATA_TYPE_BDF  6 //BIOSEMI
#define DATA_TYPE_BDFP  7 //BIOSEMI


#define MEG_2DATA_SUB	  0
#define MEG_2DATA_ADD     1
#define MEG_2DATA_TIM	  2

#define DRAG_DROP_ALL                0 //all trial
#define DRAG_DROP_SELECT_MATCH_BEGIN 1 //all trial
#define DRAG_DROP_SELECT_MATCH_CENTER 2 //all trial
#define DRAG_DROP_SELECT_MATCH_END    3 //all trial



//edit mode;
#define MSA_MODE_NORMAL          0
#define MSA_MODE_DRW_BGN_SMP_ID  2
#define MSA_MODE_DRW_BASE_LINE   3
#define MSA_MODE_TRIG            4
#define MSA_MODE_MARK            5
#define MSA_MODE_SEGMENT         6
#define MSA_MODE_CLASIFY         7
#define MSA_MODE_THRESHOLD_DETECT 8
#define MSA_MODE_PATTERN_MATCH    9
#define MSA_MODE_SELECT_MOVE      10
#define MSA_MODE_MEASUREMENT      11
#define MSA_MODE_TRIAL_DRAG_DROP  12

#define MSA_MODE_MSI_LINK 20 //View waveform and also the 2D MRI with dipoles;

//here used by draw;
#define BASIC_CHANNEL_GRP 6
#define MAX_CHANNEL_GRP 66

//spatial location for showing MEG
#define SPATIAL_SHOW_ALL       0
#define SPATIAL_SHOW_LEFT      1
#define SPATIAL_SHOW_RIGHT     2
#define SPATIAL_SHOW_MIDDLE    3
#define SPATIAL_SHOW_FRONTAL   4
#define SPATIAL_SHOW_CENTRAL   5
#define SPATIAL_SHOW_PARIETAL  6
#define SPATIAL_SHOW_OCCIPITAL 7
#define SPATIAL_SHOW_TEMPORAL  8

//for EEG, spatial not important, change to this
#define SHOW_ID_ALL     0
#define SHOW_EEG_ID_ALL 1
#define SHOW_EEG_ID_SNS 2
#define SHOW_EEG_ID_REF 3
#define SHOW_EEG_ID_EKG 4
#define SHOW_EEG_ID_iEEG 5
#define SHOW_EEG_ID_SEEG 6

#define SHOW_ALL_CHNL _T("All")
#define SHOW_EEG_ALL _T("All EEG")
#define SHOW_EEG_SNS _T("EEG Sensor")
#define SHOW_EEG_REF _T("EEG Reference")
#define SHOW_EEG_EKG _T("EKG/ECG")
#define SHOW_EEG_IEEG _T("iEEG")
#define SHOW_EEG_SEEG _T("SEEG")

//used by time and frequency domain;
#define SHOW_MODE_OVERLAY  0
#define SHOW_MODE_COLUMN   1
#define SHOW_MODE_OVLY_CLN 2

#define DT1_OVL     _T("Overlay")
#define DT2_CLN     _T("Column")
#define DT3_OVL_CLN _T("Both")

#define SM_OVERLAY_ALLCHNLS      0   //all sensor
#define SM_OVERLAY_LEFTRIGHT     1   //left-right
#define SM_OVERLAY_LFTRITFRNTBCK 2   //four regions;

#define SM_STD_CHNL4COLUMN        60   //show column, max num of column;
#define SM_COLUMN_NUM_MIN         1   //show column, max num of column;
#define SM_COLUMN_NUM_MAX         7   //show column, max num of column;
#define SM_COLUMN_NUM_STD         3   //show column, max num of column;

#define SM_CHNL_GRP_ALL         0   //show All MEG;
#define SM_CHNL_GRP_LFT         1   //show Left;
#define SM_CHNL_GRP_RIT         2   //show column, max num of column;
#define SM_CHNL_GRP_MID         3   //show column, max num of column;
#define SM_CHNL_GRP_FRN         4   //show column, max num of column;
#define SM_CHNL_GRP_CNT         5   //show column, max num of column;
#define SM_CHNL_GRP_PRT         6   //show column, max num of column;
#define SM_CHNL_GRP_OCP         7   //show column, max num of column;
#define SM_CHNL_GRP_TMP         8   //show column, max num of column;

//show channel type;
#define SHOW_CHNL_TYPE_CUSTOM 0
#define SHOW_CHNL_TYPE_MEG    1
#define SHOW_CHNL_TYPE_EEG    2
#define SHOW_CHNL_TYPE_TRIG   3


//used by Spectral map display;
#define SHOW_MODE_SPCT_CHNLALL 3
#define SHOW_MODE_SPCT_CHNLONE 4

#define MOVETIMERFORWARD 101
#define MOVETIMERBCKWARD 102

#define MOUSEPT2DATA_SELECT_LINE 1
#define MOUSEPT2DATA_SELECT_CHNL 2

//define the number of channel for showing to avoid bugs;
#define MIN_NUM_CHANL4DRAWING 1
#define MAX_NUM_CHANL4DRAWING  1000

//define the show data points/window;
#define SHOW_WAVE_FROM_BEGIN       0
#define SHOW_WAVE_MIDDLE_AT_MEDIAN 1
#define SHOW_WAVE_TO_END		   2
#define SHOW_WAVE_POINT2MEDIAN     3
#define SHOW_WAVE_POINT2SELECT     4

#define CORRECTRGB(x) {if(x < 0) x=0; if(x > 255) x= 255;}

#define SHOW_SHRINK_DATA_MIN_SCALE 0.25	   //to increase the performance of dense/shrinked data points for high sampling rate;
#define SHOW_SHRINK_DATA_MIN_WNDPT 4
#define SHOW_SHRINK_DATA_MIN_SIZE  100


typedef struct FWD2INVSNSBEAM {
	int nType;
	int nBeamT;    //total =	nBeamLfN + nBeamLfV;
	int nBeamLfN;  //number based on normal;
	int nBeamLfV;  //number based on vector (direction)
	FWD2INVSNSBEAM() {
		nType = FWD2INV_SNSBEAM_LFNMX;
		nBeamT = 60;
		nBeamLfN = 60;
		nBeamLfV = 0;
	}
}FWD2INVSNSBEAM;


typedef struct SHOW_SHRINK_DATAF {	//to increase the performance of dense/shrinked data points for high sampling rate;
	double *pDataPtr;  //pointing to the data for drawing;
	__int64 nSzData;    //the sample of the original data 
	double dSclSet;

	int bInvalid;  //flag indicating if the data need to be re-calculated;
	double dSclUse;	  //corresponding to the timescalex in draw;
	__int64 nWndPts;     //nWndPts = 1.0/dTimeSclX;
	__int64 nSzDraw; //number of draw point;
	float *pPeak;
	float *pTrouph;

	SHOW_SHRINK_DATAF()
	{
		pDataPtr = 0;	//0 == NULL;
		nSzData = 0;
		dSclSet = 0;
		//pEvent = NULL;

		bInvalid = true;
		dSclUse= 0;// SHOW_SHRINK_DATA_MIN_SCALE;
		nWndPts = 0;// SHOW_SHRINK_DATA_MIN_WNDPT;
		nSzDraw = 0;
		pPeak = 0;
		pTrouph = 0;
	}

	~SHOW_SHRINK_DATAF() {
		cleanData();
	}

	int cleanData()
	{
		if (pPeak) { delete pPeak;  pPeak = 0; }
		if (pTrouph) { delete pTrouph;  pTrouph = 0; }
		nSzData = 0;
		nSzDraw = 0;
	 	bInvalid = true;
		dSclUse = 0;

		pDataPtr = 0;
		//if (pEvent) { delete pEvent; pEvent = NULL; }
	return true;
 	}

	int setData(double* pData, __int64 nSz, double dTimeScl)
	{
		if (!pData) return false;
		if (nSz < SHOW_SHRINK_DATA_MIN_SIZE) return false;
		if (dTimeScl > SHOW_SHRINK_DATA_MIN_SCALE)	return false;

		__int64 nWP = 1.0 / dTimeScl;	if (nWP <= SHOW_SHRINK_DATA_MIN_WNDPT) return false;
		__int64 nDr = nSz / nWP;		 if (nDr <= 1)	return false;

		if ((nSzData != nSz) || (nWndPts != nWP) || (nSzDraw != nDr)) {
			cleanData();
		}
		if (!pPeak) {
			pPeak = new float[nDr];	 if (!pPeak) return false;
		}
		if (!pTrouph) {
			pTrouph = new float[nDr];	 if (!pTrouph) return false;
		}

		__int64 nMs = 0, nD = 0, nSzMax = nSz - nWP;
		for (__int64 s = 0; s < nSzMax; s++) {
			nMs = s + nWP;
			pPeak[nD] = pTrouph[nD] = pData[s];
			for (s++; s < nMs; s++) {
				if (pData[s] < pTrouph[nD])      pTrouph[nD] = pData[s];
				else if (pData[s] > pPeak[nD]) pPeak[nD] = pData[s];
			}
			nD++;
			if (nD >= nDr) break;//should not happen;
		}
		if (nD < (nDr - 1)) {
			for (nD; nD < nDr; nD++) {
				pPeak[nD] = pTrouph[nD] = 0;
			}
			//TRACE("Draw data buffer allocate more space?! \n");
		}

		dSclSet = dTimeScl;
		pDataPtr = pData;
 		nSzData = nSz;

		dSclUse = dTimeScl;
		nWndPts = nWP;
		nSzDraw = nDr;
		bInvalid = false;
	return true;
 	}

	int checkValid(double *pData, __int64 nSz, double dTimeScl)
	{
		if (bInvalid) return false;
		if (pDataPtr != pData) return false;
		if (nSzData != nSz) return false;
 		__int64 nWP = 1.0 / dTimeScl;
		__int64 nDr = nSz / nWP;		 
		if (nWndPts != nWP)	  return false;
		if (nSzDraw != nDr) return false;

		return true;
 	}


}SHOW_SHRINK_DATAF;


//define for multi-frequency analysis

class CDefineMegEegData
{
public:
	CDefineMegEegData();
	~CDefineMegEegData();
};

//
//
//int initData(__int64 nSz, double dTimeScl, BOOL bZero)
//{
//	if (nSz < SHOW_SHRINK_DATA_MIN_SIZE) return false;
//	if (dTimeScl > SHOW_SHRINK_DATA_MIN_SCALE)	return false;
//
//	__int64 nWP = 1.0 / dTimeScl;	if (nWP <= SHOW_SHRINK_DATA_MIN_WNDPT) return false;
//	__int64 nDr = nSz / nWP;		 if (nDr <= 1)	return false;
//
//	if ((nSzData != nSz) || (nWndPts != nWP) || (nSzDraw != nDr)) {
//		cleanData();
//	}
//	if (!pPeak) {
//		pPeak = new float[nDr];	 if (!pPeak) return false;
//		if (bZero) {
//			ZeroMemory(pPeak, sizeof(float)*nDr);
//		}
//	}
//	if (!pTrouph) {
//		pTrouph = new float[nDr];	 if (!pTrouph) return false;
//		if (bZero) {
//			ZeroMemory(pTrouph, sizeof(float)*nDr);
//		}
//	}
//	bInvalid = true;
//	dSclX = dTimeScl;
//	nWndPts = nWP;
//	nSzData = nSz;
//	nSzDraw = nDr;
//
//	return true;
//}
