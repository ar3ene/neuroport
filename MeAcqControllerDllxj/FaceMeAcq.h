#pragma once
#include "..\MeAcqDataDllxj\MeAcqDataxj.h"
#include "..\CommonHardwareMesDll\HardWareInfoxj.h"
#include "..\MeAcqCtrExgDll\ExgDriverBciOpenxj.h"
#include "..\MeAcqCtrOpenBciDll\FaceBoardShimxj.h"
#include "..\MeAcqCtrMxgDll\QuSpinDriverxj.h"
#include "..\MeAcqCtrCNbDllxj\NbciboDriverxj.h"
#include "..\MeAcqCtrNiDacxDll\MeNicDaq9171Driverxj.h"

#include "..\MeAcqCtrSimulateDllxj\VirtMeSystemxj.h"
 

class AFX_EXT_CLASS CFaceMeAcq {
public:
	CFaceMeAcq();
	~CFaceMeAcq();
public:
	ACQ_DRIVER_TYP m_nAcqDriverType;

	CDriverVirtualxj* m_pVirtMeSystem;
	CExgDriverBciOpenxj* m_pBciOpenCom;
	CFaceBoardShimxj* m_pBciOpenWifi;
	CQuSpinDriverxj* m_pQuSpinDriver;
	CNbciboDriverxj* m_pNbciboDriver;
	CMeNicDaq9171Driverxj* m_pNIcDaqDriver;


public:
	int manageAcqInitInfo(int nKeep);
	int cleanHdwr();
	int clearDevices();
	CNeuromoreArray<CAcqChnlGeomxj*>* getHdwrAcg();
	CAcqDriverxj* getDeviceDriver();
	CHardWareInfoxj* getHdwrDevice();
};

