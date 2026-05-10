#pragma once
#include "MeAcgChannel.h"

class AFX_EXT_CLASS CMeAcgChannel00SensorInfo : public CMeAcgChannel
{
public:
	CMeAcgChannel00SensorInfo();
	~CMeAcgChannel00SensorInfo();
public:

	CMEGSensorxj* getMEGSensorxj();
	CBscMagSnsxj* getMEGCoilxj(int nCoilID);
	CEEGelectrodexj* getEegElectrode(BOOL bMeasure);

	int setChannelName(CString name, bool bRaw);
	int replaceDataChannlName(CString sOld, CString sNew, bool bRaw);
	CString getSensorTypeName(void);
	int initSensorBasic(int nSnsHdwType, int typ, CString sNameRaw, CString sNameShow, int nNumCoils, int nNumTurns[3], double dArea[3], double dPos1[3], double dPos2[3], double dOrn1[3]);
	int initSensorInfo(int nSnsHdwType, int nSnsrTypeIndex, int nOriginalRunNum, int nGradOrderNo, double dProperGain, double dQGain, double dIoGain, double dIoOffset);

	int isMEGMeasureChannel();//bool bExcludeBad);
	bool isMEGChannel();//bool bExcludeBad);
	bool isMEGReferenceChannel();//bool bExcludeBad);

	int isMKGChannel();//bool bExcludeBad);
	int isMKGMeasureChannel();
	int isMKGReferenceChannel();

	int isEEGChannel();//bool bExcludeBad);
	int isEEGMeasureChannel();
	int isEEGReferenceChannel();

	int isIeegChannel();
	int isSeegChannel();

	int isEKGChannel();

	int isMEG_EEG_Channel();//bool bExcludeBad);
	int isMXG_EXG_Channel();//bool bExcludeBad);

	bool isTriggerChannel(void);
	int isNeuromagQuaternionChnl(void);

	int isAcceleratChnl(void);

	int getGeomType(void);
	int setGeomType(int nType);
 	int getChannelType(void);
	int setChannelType(int nType);

	int getSnsCoilWkCpyXYZ(int nID, double& dXp, double& dYp, double& dZp);

	int setChannelTypeName(CString sTypeName);
	CString getChannelTypeName();
	CString chnlType2Name(int nChnltype);
};

 