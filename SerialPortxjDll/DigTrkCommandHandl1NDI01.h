#pragma once
#include "digtrkcommandhandl1ndi.h"
#include "../CommonDIDllxj/LxyzRxyz.h" //Added by jing
#include  "../CommonDIDllxj/PhRxxStrSet.h"
#include  "../CommonDIDllxj/PhRxxFloatSet.h"


class    AFX_EXT_CLASS CDigTrkCommandHandl1NDI01 :
	public CDigTrkCommandHandl1NDI
{
public:
	CDigTrkCommandHandl1NDI01(void);
	~CDigTrkCommandHandl1NDI01(void);

protected:
	int resetNDIsystem(void);
	int readNDI2Rx(CLxyzRxyz& fData,CPhRxxFloatSet& rxxFloatSet);
	int initializeNDISystem(void);
	int activeNDIPorts(void);
};
