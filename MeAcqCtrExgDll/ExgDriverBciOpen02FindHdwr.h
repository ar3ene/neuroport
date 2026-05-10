#pragma once
#include "ExgDriverBciOpen.h"
class   AFX_EXT_CLASS CExgDriverBciOpen02FindHdwr : public CExgDriverBciOpen {
public:
	CExgDriverBciOpen02FindHdwr();
	~CExgDriverBciOpen02FindHdwr();
public:
 	int DetectDevices() ;
	int detectDevice4com(CMegSerialPortxj* pSp);

	int readOpenBciStatusChnl(CMegSerialPortxj* pSp, CAcqChnlGeomxj* pAcGeom);
	int readOpenBciStatus();
};

