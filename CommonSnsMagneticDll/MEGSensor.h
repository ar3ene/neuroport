#pragma once
#include "../CommonDIDllxj/Fiducialxj.h"	// Added by ClassView
#include "..\CommonDIDllxj\DefineMegEegData.h"

#include "MegSquidxj.h"
#include "MegOpmxj.h"


union MESNS_HDW_MODE {
	CMegSquidxj*  pSquid;	// MEG SQUID geometry structure
	CMegOpmxj*    pOpm;	    // MEG OPM geometry, including balance coefficients
};// m_Geom;

class  AFX_EXT_CLASS CMEGSensor : public CGeomxj
{
public:
	CMEGSensor(void);
	~CMEGSensor(void);

public:
	int m_nBkup;
	CString m_sNameRaw;
	CString m_sNameShow;
	CString m_sNameType;//_typeName;

	int m_nSnsrIndex;      //type id;
	int m_nChannelType;   //MEG_EEG_CHNL_TYPE (2020-11-1?) For sanity check, this type includes the sub-items in the follolwoing;
 	int  m_nSnsrType;     //MSNS_HDW_USE_TYPE (2020 11-1?) //grade 1, position, etc;//coil type in coil or  SensorClass, overlapping with coil?
	int m_nHdwMode;	//Magnetic Sensor hardware mode, SQUID, OPM....;
	MESNS_HDW_MODE m_hdwMode;

	double m_dPos4[4];     //sensor location is allocated for use;
	double m_dOrn4[4];     //sensor orientation is allocated for use;
	double m_dLocalSphere4[4];	// local sphere origin for sensor for source estimation;


	BOOL    m_bW12Evaluat;        //weights for forward compute;
	int     m_nIntOrder;         //integration order for forward compute;
	int     m_nW12Pts;            //integration points for forward compute;
	double  m_dW12[12];           //weights for forward compute;


public:
	int cleanHardwareType();

	int setCoilsHead2work();
	int setCoilsDewar2work(void);
	int resetSensors(void);
	int initSensorBasic(int nSnsHdwType, CString sNameRaw, CString sNameShow, int nNumCoils, int nNumTurns[3], double dArea[3], double dPos1[3], double dPos2[3], double dOrn1[3]);
	int initSensorInfo(int nSnsHdwType, int nSnsrTypeIndex, int nOriginalRunNum, int nGradOrderNo, double dProperGain, double dQGain, double dIoGain, double dIoOffset);
	int setBackup(void);
	CMegGrdBscxj* getBscSns();//CMagCoilxj* getCoil(int nCoilID)
	CBscMagSnsxj* getCoil(int nCoilID);//CMagCoilxj* getCoil(int nCoilID)
	CBscMagSnsxj* getCoilWkHdDw(int nW0H1D2, int nCoilID);//CMagCoilxj* getCoil(int nCoilID)
	int getTotalCoils(void);
	int getCurrentCoilID(void);
	int setCurrentCoilID(int nGrd);
	double sensorGain(void);
	double sensorNeuromag2Ctf(BOOL bIsPlanarGrad);
	CString getSensorTypeName(void);
	CString getSensorCoilTypeName(void);
	int setHeadLocalizationCoil2work(int nIndex);

	int getGradOrderNo(void);
	int setGradOrderNo(int nGradOrderNo);
	double getSensorGain(void);
	CString getSensorName(void);
	int setRealIdealCoefMode(bool bRealCoef);
	bool getRealIdealCoefMode(void);
	bool getAdaptiveBalance(void);
	int setAdaptiveBalance(bool bAdaptiveBalance);
	double* getLocSphP(void);
	double getSnsGainCtf();
	int isAxialGrad();
	double getCoilBaseLine();
	int isW12Evaluate();
	int setSnsPos(int nSnsHdwType, int nGrd, double dPosX, double dPosY, double dPosZ);
	int setSnsOrn(int nSnsHdwType, int nGrd, double dOrnX, double dOrnY, double dOrnZ);
	int getSnsPos(int nSnsHdwType, int nGrd, double &dPosX, double &dPosY, double &dPosZ);
	int getSnsOrn(int nSnsHdwType, int nGrd, double &dDirX, double &dDirY, double &dDirZ);
	int getSnsNmlDir(int nSnsHdwType, int nGrd, double &dDirX, double &dDirY, double &dDirZ);
	int setAcqSnsParam(int nSnsHdwType, int nGrd, MEG_OPM_NAME_POS_TYPE* pPox, BOOL bStd, BOOL bHead, BOOL bWork, BOOL bSns);
};

//public:
	//	friend class CNeuromagLoadEvok09Raw;
	//	friend class CNeuromagLoadEvok;
	//	friend class CNeuromagLoadEvokxj;
	//	friend class CForwardSnsCoils;
	//	friend class CMDataForward;
	//	friend class CMDataForward02PreFwdProcess;
	//	friend class CMDataForward03PostFwdProcess;
	//	//friend class CStaticModelDx02Comput;
	//
	//	friend class CMForward;
	//	friend class CMForward03Snsr01Bpo;
	//	friend class CMForward03Snsr02LfAxl;
	//	friend class CMForward03Snsr03XYZ;
	//	friend class CMForward03Snsr04Lf1Opt;
	//	friend class CMForward03Snsr04LfOpt;
	//	friend class CMForward03Snsr06LfOpt;
	//	friend class CMForward06Dewar01MeaSns;
	//	friend class CMForward06Dewar06MeaRefSns;
	//	friend class CMForward08Grid03XYZ;
	//
	//	friend class CMDChannel;
	//	friend class CMBSam01Basic;
	//	friend class CDlgMegDipoleFit;
	//	friend class CMagneticLeadingField;
	//	friend class CDlgFilterRemeze;
	//	friend class CAccumulate;
	//	friend class CDlgOffSetTrendRemove;
	//	friend class CMEGFilter01;
	//	friend class CMEGFilter02;
	//	friend class CNormalize;
	//	friend class CDlgMEGSourceLocalizationxj;
	//	//friend class CMDTrial6Classify;
	//	friend class CShow3DCntMapxj;
	//	friend class CMDTrial1Source;
	//	friend class CMDTrial0SensorInfo;
	//	friend class CMDTrial;
	//	friend class CMDChannelxj;
	//	friend class CMDChannel0SensorInfo;
	//	friend class CDlgMEGSensorSetup;
	//	friend class CDlgMEGChannelManager;
	//	friend class CAtmDta2DRnd2FidCnt03Snsr;
	//	friend class CEegSourceAnalyzeFace;
	//	friend class CDlgEegDipoleFit;
	//	friend class CShow3DCntMap;
	//	friend class CStaticContMap;
	//	friend class CStaticContourMap01Field;
	//	friend class CStaticContourMapxj;
	//	friend class CStaticSpctmContourMap;
	//	friend class CStaticMEGSrcLct3D;
	//	friend class CStaticMEGSrcScn3D;
	//	friend class CStaticMEGSrcScn3DGL;
	//	friend class CDlgMegDipoleFit00;
	//	friend class CDlgAverager;
	//	friend class CMEGDraw;
	//	friend class CDlgGroupSelection;
	//	friend class CMegSourceProcesFace;
	//	friend class CMEGDraw3Column;
	//	friend class CMEGSpctmDraw6OneChnl;
	//	friend class CMEGSpctmDraw7MColumns;
	//	friend class CCTF2006MEGRead2Resources;
	//	friend class CMDChannel9File;
	//	friend class CMDChannel7ProcessX;
	//	friend class CMDTrial4SpctmProcess;
	//	friend class CMEGDraw2Overlay;
	//	friend class CMusicSrcScan;
	//	friend class CMBSam06Src;
	//	friend class CMDTrial2Process;
	//
	//	friend class CMultiModalUtility02Meg02;
	//	friend class CMultiModalUtility02Meg01;
	//	friend class CDlgRotateTranslateFI;
	//	
	//	friend class CBiomag4DRead06ChnlData;
	//	friend class CCardioMag36ChnlRead03Info;
	//	friend class CGenetesisMcg03Info;
	//	friend class CQuspinMagSns03Info;
	//
	//private:
//int CMEGSensor::getWkCoilPosition(int nID, double& dX, double& dY, double& dZ)
//{
//	dX = 0;dY = 0; dZ = 0;
//	if(-1 == nID){
//		nID = this->m_nCurrentCoils;
//	}
//	if(nID < 0) return false;
//	if(nID >= MAX_COILS4SQUIDSNS) return false;
//	 dX = this->m_megCoilWork[nID].m_dPositionA4[0];
//	 dY = this->m_megCoilWork[nID].m_dPositionA4[1];
//	 dZ = this->m_megCoilWork[nID].m_dPositionA4[2];
//
//	  return true;
//}
//
//int CMEGSensor::getWkCoilOrientation(int nID, double& dX, double& dY, double& dZ)
//{
//	dX = 0;dY = 0; dZ = 0;
//	if(-1 == nID){
//		nID = this->m_nCurrentCoils;
//	}
//	if(nID < 0) return false;
//	if(nID >= MAX_COILS4SQUIDSNS) return false;
//	 dX = this->m_megCoilWork[nID].m_dNmlDirXYZ[0];
//	 dY = this->m_megCoilWork[nID].m_dNmlDirXYZ[1];
//	 dZ = this->m_megCoilWork[nID].m_dNmlDirXYZ[2];
// 
//	  return true;
//}
//
//int CMEGSensor::setWKSensorCoilPosition(int nID, double fX, double fY, double fZ)
//{
//	if(-1 == nID){
//		nID = this->m_nCurrentCoils;
//	}
//	if(nID < 0) return false;
//	if(nID >= MAX_COILS4SQUIDSNS) return false;
//	 this->m_megCoilWork[nID].m_dPositionA4[0] = fX;
//	 this->m_megCoilWork[nID].m_dPositionA4[1] = fY;
//	 this->m_megCoilWork[nID].m_dPositionA4[2] = fZ;
//
//	  return true;
//}
////
////int CMEGSensor::getWkCoilPositionf(int nID, double& fX, double& fY, double& fZ)
//{
//
//	fX = 0;fY = 0; fZ = 0;
//	if(-1 == nID){
//		nID = this->m_nCurrentCoils;
//	}
//	if(nID < 0) return false;
//	if(nID >= MAX_COILS4SQUIDSNS) return false;
//	 fX = this->m_megCoilWork[nID].m_dPositionA4[0];
//	 fY = this->m_megCoilWork[nID].m_dPositionA4[1];
//	 fZ = this->m_megCoilWork[nID].m_dPositionA4[2];
//
//	  return true;
//}
//
//int CMEGSensor::getRawHDCoilPositionf(int nID, double& fX, double& fY, double& fZ)
//{
//	fX = 0;fY = 0; fZ = 0;
//	if(-1 == nID){
//		nID = this->m_nCurrentCoils;
//	}
//	if(nID < 0) return false;
//	if(nID >= MAX_COILS4SQUIDSNS) return false;
//	
//	 fX = this->m_megCoilHead[nID].m_dPositionA4[0];
//	 fY = this->m_megCoilHead[nID].m_dPositionA4[1];
//	 fZ = this->m_megCoilHead[nID].m_dPositionA4[2];
///*	
//	 fX = this->m_megCoilDewa[nID].m_dPositionA4[0];
//	 fY = this->m_megCoilDewa[nID].m_dPositionA4[1];
//	 fZ = this->m_megCoilDewa[nID].m_dPositionA4[2];
//*/
//	  return true;
//}
