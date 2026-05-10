#pragma once
#include "MeAcqData09File.h"
class AFX_EXT_CLASS  CMeAcqData09File01E : public CMeAcqData09File {
public:
	CMeAcqData09File01E();
	~CMeAcqData09File01E();


public:

	int serializeElectrodeInfo(CArchive& ar, bool bOpen2AllTrial);
	int serializeElectrodeInfo20170726(CArchive& ar, bool bOpen2AllTrial);

	int serializeSeegInfo(CArchive& ar, int bOpen2AllTrials);
	int serializeSeegInfo20171006(CArchive& ar, int bOpen2AllTrials);

public:
	int saveElectrodesInfo();
	int openElectrodeInfo(bool bOpen2AllTrial);

	int openSeegInfo(int bOpen2AllTrial);
	int saveSeegInfo();

};

