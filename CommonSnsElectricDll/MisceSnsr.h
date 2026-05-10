#pragma once
#include "Geomxj.h"

class   AFX_EXT_CLASS CMisceSnsr : public CGeomxj {
public:
	CMisceSnsr();
	~CMisceSnsr();
public:
	CString m_sName; //for showinng, short, human readable;
	CString m_sNameRaw; //for raw, complicated, hardare defined 

};

