#pragma once
#include "ListBrainAreaPoint.h"

class CListBrainAreaPointxj : public CListBrainAreaPoint
{
	DECLARE_DYNAMIC(CListBrainAreaPointxj)

public:
	CListBrainAreaPointxj();
	virtual ~CListBrainAreaPointxj();

protected:
	DECLARE_MESSAGE_MAP()
public:
public:
	int updateListBalFileItem();
	int removeAllBalFiles();

};


