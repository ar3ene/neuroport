#pragma once
#include "Geomxj.h"

//accelerator
enum  ACCLT_DIR {
	ACCLT_DIR_NONE =0,
	ACCLT_DIR_LEFT = 1,
	ACCLT_DIR_UP=2,
	ACCLT_DIR_FORWARD=3
};// Acclt_dir;

class AFX_EXT_CLASS CSensorAccelerator : public CGeomxj {
public:
	CSensorAccelerator();
	~CSensorAccelerator();
public:
 	int m_nAccDir;
	int m_nChnltype;

	CString m_sName;
	CString m_sInfo;
};

