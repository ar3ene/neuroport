#pragma once

#include "MfcListOpenBciElctSns.h"

class CMfcListOpenBciElctSnsxj : public CMfcListOpenBciElctSns
{
	DECLARE_DYNAMIC(CMfcListOpenBciElctSnsxj)

public:
	CMfcListOpenBciElctSnsxj();
	virtual ~CMfcListOpenBciElctSnsxj();

protected:
	DECLARE_MESSAGE_MAP()
public:
public:
	int setCurrentItemIndex(const int i);
	int removeAllSrPortItms();
	int updateListSrPortItem();
	int updateListData();

};


