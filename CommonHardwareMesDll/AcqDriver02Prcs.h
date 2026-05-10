#pragma once
#include "AcqDriver.h"
class    AFX_EXT_CLASS CAcqDriver02Prcs : public CAcqDriver {
public:
	CAcqDriver02Prcs();
	~CAcqDriver02Prcs();
public:
 	static int showError();
	static int showStatus();
	static int showData();

public:
	static int addInfoErr(CString sError);
	static int setInfoErr(CString sError);
	static int addInfoStatus(CString sInfo);
	static int setInfoStatus(CString sInfo);
	static int addSnsData(CString sData);
	static int setSnsData(CString sData);

	static int postStatus(CString sStatus);
	static int postSnsData(CString sData);
	static int postError(CString sError);
	static int setSearchHdwr2Bkgrnd(int bSearchHdwrBkgrnd);
	static int isSearchHdwrBkgrnd();
};

