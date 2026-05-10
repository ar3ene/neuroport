#pragma once
#include "MeAcqData.h"
class AFX_EXT_CLASS CMeAcqData00sensorInf : public CMeAcqData {
public:
	CMeAcqData00sensorInf();
	~CMeAcqData00sensorInf();
public:
	int getChannelPos(int nTrial, int nChnl, double &fX, double &fY, double &fZ);
	int initSensorInfo(int nSnsHdwType, int chnl, int nSnsrTypeIndex, int nOriginalRunNum, int nGradOrderNo, double dProperGain, double dQGain, double dIoGain, double dIoOffset);
	//int setGradient2NonSlow(void);
	//int setGradientNoiseReductionSlow(int nGradient, bool bRealCoefMode, bool bAdaptiveBalance);
	//friend class CCTF2005MEGRead1read;
public:
	int updateCoilADimension(int nTrial = -1);

	int replaceDataChannlName(CString sOld, CString sNew, int nChnl, bool bRaw);
	CMEGSensorxj* getMEGSensorxj(int nChnl, int nTrial);
	int setMEGSensorAll(CMEGSensorxj* pMEGSensorxj, int nChnl, int nTrial, bool bAllTrials);
	int setMEGSensorParameter(CMEGSensorxj* pMEGSensorxj, int nChnl, int nTrial, bool bAllTrials);
	int setMEGSensorName(CString& sRaw, CString& sShow, int nChnl, int nTrial, bool bAllTrials);
	bool getShow4SensorType01(int nSensorType);
	//int setGradient2Non(void);
	//int setGradientNoiseReduction(int nGradient, bool bRealCoefMode, bool bAdaptiveBalance);
	int findSensorGradOrderNo(CString sSensorName, int nTrial);
	CMeAcgChannelxj* findChannel4SensorName(CString sSensorName, int nTrial);
	BOOL getShowMEGSensor(void);
	BOOL getShowMEGSensorActive(void);
	BOOL getShowSensor2DOverlap(void);
	int getSensorSize2D(void);
	int setShowSensor2DOverlap(bool bOverlap);


	int getSnsDimension(double& Xmin, double& Xmax, double& Ymin, double& Ymax, double& Zmin, double& Zmax, bool bCheck);
	int removeSpaceInChannelName(int bAllTrials);

};

