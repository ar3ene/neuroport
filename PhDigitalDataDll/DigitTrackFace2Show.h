#pragma once
#include "digittrackface1process.h"

class  AFX_EXT_CLASS CDigitTrackFace2Show :
	public CDigitTrackFace1Process
{
public:
	CDigitTrackFace2Show(void);
	~CDigitTrackFace2Show(void);

public:
	int showDigitData(void);
	double getTrackSize(bool bAll);
	int setTrackSize(double dSize, bool bAll);
	int getTrackArrowSizeLength(double& dSize, double& dLength, bool bAll);
	int setTrackArrowSizeLength(double dSize, double dLength, bool bAll);
	int toggleShowDigitalData(bool bAll);
	int isDigitDataShow(bool bAll);
	int autoFitDigitalDataIn3DScence(bool bNewView, CWnd* p3DView, bool bAll);
	int setMaterialParameters(CWnd* pViewer, bool bAll);
	int setDigitDataPoints(CWnd* pViewer, bool bAll);
	int setShowAllDigitTrackRecord(bool bShow);
};
