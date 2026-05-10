#pragma once
#include "fiducial02prcs.h"

class AFX_EXT_CLASS CFiducial03Operator : public CFiducial02Prcs
{
public:
	CFiducial03Operator(void);
	~CFiducial03Operator(void);
public:
 	bool getRightEar(double &x, double &y, double &z);
	bool getLeftEar(double &x, double &y, double &z);
	bool getNasion(double &x, double &y, double &z);
	int setTopf(double x, double y, double z);
	int setBottomf(double x, double y, double z);
	int setInionf(double x, double y, double z);
	int setRightEarf(double x, double y, double z);
	int setLeftEarf(double x, double y, double z);
	int setNasionf(double x, double y, double z);


};
