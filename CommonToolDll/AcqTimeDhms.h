#pragma once

class AFX_EXT_CLASS CAcqTimeDhms {
public:
	CAcqTimeDhms();
	~CAcqTimeDhms();
private:
	tm bt, ct;
private:
	tm start();
	tm current();
	CString monitTime();

public:

	clock_t t1, t2;


public:
	clock_t cStart();
	clock_t cCurrent();
	CString cMonitTime();
};

