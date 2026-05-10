#pragma once
#include "MeAcqData00sensorInf.h"
class AFX_EXT_CLASS CMeAcqData01Localize01Meg : public CMeAcqData00sensorInf {
public:
	CMeAcqData01Localize01Meg();
	~CMeAcqData01Localize01Meg();
public:
	int initDefaultHeadLocalizationParams(void);
	CString headCoilChannelName(int coil, int index);
	CHeadLocalizationxj* getHeadLocationDataset(void);

	CFiducialxj* getFidDewarStd(void);
	CFiducialxj* getFidDewarMsr(void);
	CFiducialxj* getFidHeadMsr(void);
	CFiducialxj* getFidWorkMeg(void);

	int setFidHeadMeasure2work(void);
	int setFidDewarMeasure2work(void);
	int setFidDewarStandard2work(void);

	int setSnsFidDewar2work(int nTrial, bool bAllTril);
	int setSnsFidHead2work(int nTrial, bool bAllTril);
	int setSnsFidDewarStd2work(int nTrial, bool bAllTril);

	int resetROIDewar(void);
	int setROIDewar(double x1, double x2, double y1, double y2, double z1, double z2);
	int getROIDewar(double& x1, double& x2, double& y1, double& y2, double& z1, double& z2);

	int resetSnsFidCoordinate2work(int nTrial, bool bAllTrl);

};

