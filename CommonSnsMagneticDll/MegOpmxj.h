#pragma once
#include "MegOpm09File.h"
class AFX_EXT_CLASS CMegOpmxj : public CMegOpm09File {
public:
	CMegOpmxj();
	~CMegOpmxj();
public:
	CMegOpmxj& operator=(const CMegOpmxj& meOpm);
};

