#include "stdafx.h"
#include "MeAcqTrial09File.h"


CMeAcqTrial09File::CMeAcqTrial09File()
{
}


CMeAcqTrial09File::~CMeAcqTrial09File()
{
}

CString CMeAcqTrial09File::filePath2PathBasic(CString& sPath)
{
	//prepare file name for four type of files: *.meg4;*.res4;*.eeg;*.infods 
	const int nFileExt = sPath.ReverseFind('.');
	//const int nNameLength = nFileExt - nDir;
	CString sPathBasic = sPath.Left(nFileExt); //basic file name;

	return	  sPathBasic;
}
CString CMeAcqTrial09File::filePath2FileName(const CString& sPath)
{
	CString FileName;
	const int nPath = sPath.GetLength();
	const int nDir = sPath.ReverseFind('\\');
	if (nDir < 0) return FileName;
	const int nName = nPath - nDir - 1;//remove the "\"
	FileName = sPath.Right(nName);

	return FileName;
}

CString CMeAcqTrial09File::filePath2FileDirectory(const CString& sPath)
{
	int i = sPath.ReverseFind('\\');
	CString sDirectory = sPath.Left(i + 1);

	return sDirectory;
}

CString CMeAcqTrial09File::fileName2FileTitle(CString sFileName)
{
	CString sTitle;
	int i = sFileName.ReverseFind('.');
	if (-1 == i) {//could not find;
		sTitle = sFileName;
	} else {
		sTitle = sFileName.Left(i);//+1, remove the ".".
	}

	return sTitle;
}
int CMeAcqTrial09File::findFile(const CString& sPath, CString& sFullPath)
{
	CFileFind finder;
	BOOL bWorking = finder.FindFile(sPath);
	CString fp;
	if (bWorking) {
		finder.FindNextFile();
		sFullPath = finder.GetFilePath();//get full path
		return true;
	} else {
		//CString s;
		//s.Format(_T("Find file:%s error \n"), sPath);
		//::AfxMessageBox(s);
		return false;
	}
	return false;
}
CString CMeAcqTrial09File::findFile4FilePath(const CString& sPath, const CDocument* pDoc, CString sMainPath, bool bManualFind)
{
	CString sNewPath;
	//1. Search for the documentation directory if it is passed first, because the entire fold may be copied or moved;
	if (pDoc) {
		CString sDocPath = pDoc->GetPathName();
		CString sDocDir = CMeAcqTrial09File::filePath2FileDirectory(sDocPath);
		CString sFileName = CMeAcqTrial09File::filePath2FileName(sPath);
		CString tmp = sDocDir + sFileName;
		if (findFile(tmp, sNewPath)) {
			return sNewPath;
		}
	}

	if (!sMainPath.IsEmpty()) {
		CString sDocDir = CMeAcqTrial09File::filePath2FileDirectory(sMainPath);
		CString sFileName = CMeAcqTrial09File::filePath2FileName(sPath);
		CString tmp = sDocDir + sFileName;
		if (findFile(tmp, sNewPath)) {
			return sNewPath;
		}
	}

	//1. it may be ok;
	if (findFile(sPath, sNewPath)) {
		//sNewPath = sPath;
		return sNewPath;
	}

	//3. Check the current directory
	TCHAR Buffer[512];
	DWORD dwRet = ::GetCurrentDirectory(512, Buffer);
	if ((dwRet != 0) && (dwRet <= 512)) {//get the directory;
		CString sCurrentDir;
		sCurrentDir.Format(_T("%s"), Buffer);
		CString sFileName = CMeAcqTrial09File::filePath2FileName(sPath);
		CString tmp = sCurrentDir + sFileName;
		if (findFile(tmp, sNewPath)) {
			return sNewPath;
		}
	}
	if (!bManualFind) {
		sNewPath.Empty();
		return sNewPath;
	}

	//4. manually find it;
	CString s;
	s.Format(_T("Would like to find the file%s"), sPath);
	if (IDYES == ::AfxMessageBox(s, MB_YESNO)) {
		static int nFilterIndex = 1;
		static TCHAR szFilter[] = _T("MEG trial files (*.trl)|*.trl|All Files (*.*)|*.*||");

		CFileDialog FileDlg(TRUE, NULL, NULL, OFN_FILEMUSTEXIST, szFilter);
		FileDlg.m_ofn.nFilterIndex = (DWORD)nFilterIndex;

		if (IDOK == FileDlg.DoModal()) {
			nFilterIndex = FileDlg.m_ofn.nFilterIndex;
			sNewPath = FileDlg.GetPathName();
			return sNewPath;
		}
	}

	//nothing here;
	sNewPath.Empty();

	return sNewPath;
}
