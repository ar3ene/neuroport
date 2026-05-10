#pragma once
#include "digittrackface.h"

class  AFX_EXT_CLASS CDigitTrackFace1Process :
	public CDigitTrackFace
{
public:
	CDigitTrackFace1Process(void);
	~CDigitTrackFace1Process(void);

public:
	int setRotate(double dRotateX, double dRotateY, double dRotateZ, bool bAll);
	int getRotate(double& dRotateX, double& dRotateY, double& dRotateZ, bool bAll);
	int getAlignCenter(double& x, double& y, double& z,bool bAll);
	int setAlignCenter(double x, double y, double z,bool bAll);
	int processAllRawData2FiducialCnt(bool bAll);
	double getAlignRatio(bool bAll);
	int setAlignRatio(double nr, bool bAll);
};
