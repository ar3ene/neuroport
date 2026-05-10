#pragma once
#include "QuSpinDriver02FindHdwr.h"
class   AFX_EXT_CLASS  CQuSpinDriver03Setup : public CQuSpinDriver02FindHdwr {
public:
	CQuSpinDriver03Setup();
	~CQuSpinDriver03Setup();
private:
	CStringA querySerialNumber(BOOL bAll, BOOL bReadRspns);//not implemented

public:
	CStringA getFirwareVersion(int nChnl, int bAll, int bReadMsg);
	CStringA reboot(int nChnl, int bAll, int bReadMsg);
	CStringA autoStart(int nChnl, BOOL bAll, BOOL bReadRspns);
	CStringA FieldZeroON(int nChnl, int bAll, int bReadMsg);
	CStringA FieldZeroOff(int nChnl, int bAll, int bReadMsg);
	CStringA calibrate(int nChnl, int bAll, int bReadMsg);
	CStringA fieldZeroXYZaxes(int nChnl, int bAll, int bReadMsg);
	CStringA fieldZeroYZaxes(int nChnl, int bAll, int bReadMsg);
	CStringA fieldReset(int nChnl, int bAll, int bReadMsg);
	CStringA sensitiveAxisZ(int nChnl, int bAll, int bReadMsg);
	CStringA sensitiveAxisY(int nChnl, int bAll, int bReadMsg);
	CStringA sensitiveAxisYZ(int nChnl, int bAll, int bReadMsg);
	CStringA setAnalogOutGain(int nGainType, int nChnl, int bAll, int bReadMsg);
	CStringA configMasterSlave(int bMaster, int nChnl, int bAll, int bReadMsg);

	CStringA streamStart(int nChnl, int bAll, int bReadMsg);
	CStringA streamStop(int nChnl, int bAll, int bReadMsg);
};

