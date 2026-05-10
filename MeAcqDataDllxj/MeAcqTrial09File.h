#pragma once
#include "MeAcqTrial08Show.h"
class AFX_EXT_CLASS CMeAcqTrial09File : public CMeAcqTrial08Show
{
public:
	CMeAcqTrial09File();
	~CMeAcqTrial09File();
public:
	static int findFile(const CString& sPath, CString& sFullPath);
	static CString filePath2PathBasic(CString& sPath);
	static CString filePath2FileName(const CString& sPath);
	static CString filePath2FileDirectory(const CString& sPath);
	static CString fileName2FileTitle(CString sFileName);
	static CString findFile4FilePath(const CString& sPath, const CDocument* pDoc, CString sMainPath, bool bManualFind);
};

