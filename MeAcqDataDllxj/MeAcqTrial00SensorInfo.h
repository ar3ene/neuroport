#pragma once
#include "MeAcqTrial.h"

class AFX_EXT_CLASS CMeAcqTrial00SensorInfo : public CMeAcqTrial
{
public:
	CMeAcqTrial00SensorInfo();
	~CMeAcqTrial00SensorInfo();

public:
	int getChannelPsnDir(double &fX, double &fY, double &fZ, double &fDx, double &fDy, double &fDz, int nChnl = -1);
	int getChannelPos(int nChnl, double &fX, double &fY, double &fZ);
	int replaceDataChannlName(CString sOld, CString sNew, int nChnl, bool bRaw);

	int getMeasureMegCoilADimension();
	int getMeasureEegElctDimension();

	int getMeasureMegSnsrCntDmn(double& fSnsrCntx, double& fSnsrCnty, double& fSnsrCntz, double& dSnsrDmnX, double& dSnsrDmnY, double&dSnsrDmnZ);
	int getMeasureEegElctCntDmn(double& fSnsrCntx, double& fSnsrCnty, double& fSnsrCntz, double& dSnsrDmnX, double& dSnsrDmnY, double&dSnsrDmnZ);

	CMEGSensorxj* getMEGTrialSensorxj(int nChnl);
	int setMEGSensorParameter(CMEGSensorxj* pMEGSensorxj, int nChnl);
	int setMEGSensorName(CString& sRaw, CString& sShow, int nChnl);
	int setMEGSensorAll(CMEGSensorxj* pMEGSensorxj, int nChnl);
	double getReferenceSensorGain(CString sSnsrName);
	CMeAcgChannelxj* getChannelPt4Name(CString sSnsrName);
	int findSensorGradOrderNo(CString sSensorName);
	CMeAcgChannelxj* findChannel4SensorName(CString sSensorName);
	int getChannelID4Name(CString sSensorName);
	int isMEGChannel(int nID);//, bool bExcludeBadchannel);
	int isEEGChannel(int nID);//, bool bExcludeBadchannel);
	int setEegElectrodePosStd(BOOL bsilent, int nType);

};

