#pragma once
#include "HardwareDeviceDefinexj.h"

class AFX_EXT_CLASS CAcqChnlGeom
{
public:
	CAcqChnlGeom();
	~CAcqChnlGeom();
public:
	int nVersion;
	int nGeoType;
	CHNL_GEOM01 geom;
	int bEnable;

	int bBad;
	int bShow;
	int nListID;

	int nExType;  //ACQ_DRIVER_TYP
	int nExSize;
	void *pExData;

public:
	int clean();
	CString getGeomName();
	int geomSetup();
	int setPosOrn(double* pdLxyzOxyz);
	int getPosOrn(double* pdLxyzOxyz);
	int getGradient();
};

