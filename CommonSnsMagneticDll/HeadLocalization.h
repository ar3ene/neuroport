#pragma once
#include "../CommonDIDllxj/Fiducialxj.h"	// Added by ClassView
#include "../CommonDIDllxj/CoordinateProcessxj.h"	// Added by ClassView

enum HeadLocalDataType{
	HEADLOCALIZE_DEFAULT=0,			//not measured, use standard;
	HEADLOCALIZE_EPOCH_AVERAGE,	   //average of one or more measurements for a period of time, such as CTF, just one set;
	HEADLOCALIZE_CONTINUE,		   //multiple sets;
};
typedef struct HEADLOCALDATA_CONTINU{
	double	  dTimeB;		// measure start time
	double	  dTimeE;		// measure end time;
	__int64	  nID;	        // for time point or other?
	UINT      uType;        ////HEADLOCALIZE_BEFORE_TEST,/HEADLOCALIZE_AFTER_TEST,   //HEADLOCALIZE_BEFOREAFTER_TEST,
	CFiducialxj	 fids;	//fiducial location
}HEADLOCALDATA_CONTINU;

enum HeadLocalRecordType{
	HEADLOCALRECORD_NONE=0,			//not measured, use standard;
	HEADLOCALRECORD_BEFORETEST,	   //average of one or more measurements for a period of time, such as CTF, just one set;
	HEADLOCALRECORD_AFTERTEST,	   //average of one or more measurements for a period of time, such as CTF, just one set;
	HEADLOCALRECORD_BEFOREAFTERTEST,	   //average of one or more measurements for a period of time, such as CTF, just one set;
	HEADLOCALRECORD_CONTINUE,		   //multiple sets;
}; 
enum FidWorkMode{
	FIDWORK_STD=0,			//not measured, use standard;
	FIDWORK_DEWAR=1,	   //average of one or more measurements for a period of time, such as CTF, just one set;
	FIDWORK_HEAD=2,	       //average of one or more measurements for a period of time, such as CTF, just one set;
};

class  AFX_EXT_CLASS CHeadLocalization
{
public:
	CHeadLocalization(void);
	~CHeadLocalization(void);
public:
	int m_nHeadLocalDataType;   //
	int m_nHeadLocalRecordType;	 //
	int m_nFidWorkMode;
	
	//0. no measurement;
	CFiducialxj         m_stdFidsDewar; //standard or nominal fiducial points relative to dewar (mm);// in case there is no measured head position;
	
	//1. one measurement (may be average of multiple measurements for epoch);
	CFiducialxj         m_msrFidsDewar; //measured fiducial points relative to dewar
	CFiducialxj         m_msrFidsHead;  //measured fiducial points relative to head
 
	//2. more than one measurement, for continue (real time?), it needs time information;
 	CPtrArray m_paFidRealTimeR2Std;      //not measured;
	CPtrArray m_paFidRealTimeR2Dewar;    //add 2005-12-12, relative to the head center
	CPtrArray m_paFidRealTimeR2Head;     //add 2011-2-17, relative to the dewar
	CPtrArray m_paFidRealTimeWork;		 //this is the working copy and can be changed (rotate or shift)
 	int m_nFidRealTimeWorkID;
 	BOOL m_bIsCurntAvrg;

	//others;
 	CFiducialxj         m_wkFidsHead;   //measured fiducial points relative to head


	CSpherexj m_fidSnsTran;//all the translation of sensor and fiducials;
	CSpherexj m_fidSnsRota;//all the rotation of the datasets including all trials;

	//neuromage
	int       m_nCoordFram;
	CSpherexj m_coordTranNMg;//all the rotation of the datasets including all trials;
	CSpherexj m_coordRotaNMg[3];//all the rotation of the datasets including all trials;
	CSpherexj m_coordTranNMgInv;//all the translation of sensor and fiducials;
	CSpherexj m_coordRotaNMgInv[3];//all the translation of sensor and fiducials;

	double m_dSensorAlign;
	CString m_sHeadLocalNote;          //
  	CStringArray m_sAChnlRawName;

public:
	static int getStdCTFheadCnt(double &x, double &y, double &z);
	int cleanFiducialPARaw(void);
	int cleanFiducialPA(void);
	int cleanFiducialPt(void);
	int initSensorFiducial2HeadCenter(void);
	int initDefaultHeadLocalParams();
	int setActiveFiducialxj(CFiducialxj* pFiducialxj);
	int setHeadLocalizeTime(int i);
	int getHeadLocalizeTime(void);
	int registerMEGFiducial2MRIFiducialPts(CFiducialxj* pMiFiducailxj,bool bRotate, CSpherexj* pMriSphere, int nW, int nH, int nD, double fMSX, double fMSY, double fMSZ);
	CFiducialxj* getCurntFiducailPts(void);
	int getSensorLocation(double& x, double& y, double& z);
	int getSensorRotation(double& x, double& y, double& z);
	int setSensorLocation(double x, double y, double z);
	int setSensorRotation(double x, double y, double z);
	int resetSensorFdcPosDir(void);
	CFiducialxj* getAverageFiducialPts(void);
	int resetSensorPosDirName(void);


};
//
//	static int convertCTF2XJcoordinate(double& x, double& y, double& z);
	//static int convertCTF2XJcoordinateF(double &x, double  &y, double &z);

//int CHeadLocalization::convertCTF2XJcoordinate(double& x, double& y, double& z)
//{
//	double nx = x*(-1.0);//from openGL->D3D (z is reversed, 2011.2.9)
//	double ny = y;
//	double nz = z;
//	
//	//This is same as dipole;
//	//x->z, y->x, z->y;
//	
//	x = ny;
//	y = nz;
//	z = nx;
//
//	return true;
//}
//
//int CHeadLocalization::convertCTF2XJcoordinateF(double &x, double &y, double &z)
//{
//	double nx = x;
//	double ny = y;
//	double nz = z;
//	
//	//This is same as dipole;
//	//x->z, y->x, z->y;
//	
//	x = ny;
//	y = nz;
//	z = nx;
//	return true;
///*	x = nx;
//	y = nz;
//	z = ny;*/
//}
//
//
// 	//CFiducialxj* m_pFidRealTimeWork;     //averageone for before and after, and real-time head localization;
//   
//	//this->m_hms.fXc = 0;
//	//this->m_hms.fYc = 0;
//	//this->m_hms.fZc = 5;
//	//this->m_hms.fRd[0] = 0.088;
//	//this->m_hms.fRd[1] = 0.090;
//	//this->m_hms.fRd[2] = 0.095;
//	//this->m_hms.fRd[3] = 0.10;
//	//this->m_hms.fCnd[0] = 1;
//	//this->m_hms.fCnd[1] = 1;
//	//this->m_hms.fCnd[2] = 1;
//	//this->m_hms.fCnd[3] = 1;
//
//public:
//	friend class CHeadLocalizationxj;
//	friend class CNeuromagLoadEvok;
//	friend class CNeuromagLoadEvokxj;
//
//	friend class CCTF2005MEGRead2HeadPosition;
//	friend class CCTF2006MEGRead3HeadPosition;
//	friend class CCTF2005MEGRead1read;
//	friend class CMEGData1Localization01Meg;
//	friend class CMDTrial0SensorInfo;
//
//	friend class CDlgRotateTranslateFI;
//	friend class CMultiModalUtility02Meg02;
//
//	friend class CMEGData1Localization02Eeg;
//	friend class CBiomag4DRead;