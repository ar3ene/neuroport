#include "stdafx.h"
#include "CoordinateProcess09File.h"


CCoordinateProcess09File::CCoordinateProcess09File()
{
}


CCoordinateProcess09File::~CCoordinateProcess09File()
{
}

int CCoordinateProcess09File::openBrainAreaLabelMe()
{
	return m_area2LabelMe.openBrainPointLabel();

	//CWaitCursor wc;
	//static TCHAR szFilter[] = _T("Brain Area Label(*.bal)|*.bal|All Files(*.*)|*.*||");
	//static int nIndex = 1;
	//CFileDialog FileDlg(TRUE, NULL, NULL, OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST, szFilter);
	//FileDlg.m_ofn.nFilterIndex = (DWORD)nIndex;
	//if (FileDlg.DoModal() != IDOK) return false;
	//CString sPath = FileDlg.GetPathName();

	//CFile file;//(path, CFile::modeCreate | CFile::modeWrite );
	//if (!file.Open(sPath, CFile::modeRead)) {
	//	return false;
	//}
	//CArchive ar(&file, CArchive::load);

	////this->serializeBAL(ar, m_area2LabelMe,m_nAreaSelectMe);
	//m_area2LabelMe.s

	//file.Close();

	//return true;
}

int CCoordinateProcess09File::openBrainAreaLabelTal()
{
	return m_area2LabelTal.openBrainPointLabel();

	//CWaitCursor wc;
	//static TCHAR szFilter[] = _T("Brain Area Label(*.bal)|*.bal|All Files(*.*)|*.*||");
	//static int nIndex = 1;
	//CFileDialog FileDlg(TRUE, NULL, NULL, OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST, szFilter);
	//FileDlg.m_ofn.nFilterIndex = (DWORD)nIndex;
	//if (FileDlg.DoModal() != IDOK) return false;
	//CString sPath = FileDlg.GetPathName();

	//CFile file;//(path, CFile::modeCreate | CFile::modeWrite );
	//if (!file.Open(sPath, CFile::modeRead)) {
	//	return false;
	//}
	//CArchive ar(&file, CArchive::load);

	//this->serializeBAL(ar, m_area2LabelTal,m_nAreaSelectTal);

	//file.Close();

	//return true;
}

int CCoordinateProcess09File::openBrainAreaLabelMni()
{
	return m_area2LabelMni.openBrainPointLabel();

	//CWaitCursor wc;
	//static TCHAR szFilter[] = _T("Brain Area Label(*.bal)|*.bal|All Files(*.*)|*.*||");
	//static int nIndex = 1;
	//CFileDialog FileDlg(TRUE, NULL, NULL, OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST, szFilter);
	//FileDlg.m_ofn.nFilterIndex = (DWORD)nIndex;
	//if (FileDlg.DoModal() != IDOK) return false;
	//CString sPath = FileDlg.GetPathName();

	//CFile file;//(path, CFile::modeCreate | CFile::modeWrite );
	//if (!file.Open(sPath, CFile::modeRead)) {
	//	return false;
	//}
	//CArchive ar(&file, CArchive::load);

	//this->serializeBAL(ar, m_area2LabelMni,m_nAreaSelectMni);

	//file.Close();

	//return true;
}

int CCoordinateProcess09File::saveBrainAreaLabelMe()
{
	return m_area2LabelMe.saveBrainPointLabel();

	////open a save file;
	//static TCHAR szFilter[] = _T("Brain Area Label(*.bal)|*.bal|All Files(*.*)|*.*||");
	//static int nIndex = 1;
	//CString m_sVIName = _T("BrainAreaLabel.bal");
	//CFileDialog FileDlg(FALSE, NULL, m_sVIName, OFN_OVERWRITEPROMPT, szFilter);
	//FileDlg.m_ofn.nFilterIndex = (DWORD)nIndex;
	//if (FileDlg.DoModal() != IDOK) return false;
	////check path, in case not file extension;
	//CString path = FileDlg.GetPathName();
	//if (-1 == path.Find(_T(".bal"))) {
	//	path += _T(".bal");
	//}
	//CFile file;//(path, CFile::modeCreate | CFile::modeWrite );
	//if (!file.Open(path, CFile::modeCreate | CFile::modeWrite)) {
	//	return false;
	//}
	//CArchive ar(&file, CArchive::store);

	//if (!this->serializeBAL(ar, m_area2LabelMe, m_nAreaSelectMe)) return false;

	//ar.Flush();
	//file.Flush();
	//file.Close();

	//return true;
}

int CCoordinateProcess09File::saveBrainAreaLabelTal()
{
	return m_area2LabelTal.saveBrainPointLabel();

	////open a save file;
	//static TCHAR szFilter[] = _T("Brain Area Label(*.bal)|*.bal|All Files(*.*)|*.*||");
	//static int nIndex = 1;
	//CString m_sVIName = _T("BrainAreaLabel.bal");
	//CFileDialog FileDlg(FALSE, NULL, m_sVIName, OFN_OVERWRITEPROMPT, szFilter);
	//FileDlg.m_ofn.nFilterIndex = (DWORD)nIndex;
	//if (FileDlg.DoModal() != IDOK) return false;
	////check path, in case not file extension;
	//CString path = FileDlg.GetPathName();
	//if (-1 == path.Find(_T(".bal"))) {
	//	path += _T(".bal");
	//}
	//CFile file;//(path, CFile::modeCreate | CFile::modeWrite );
	//if (!file.Open(path, CFile::modeCreate | CFile::modeWrite)) {
	//	return false;
	//}
	//CArchive ar(&file, CArchive::store);

	//if (!this->serializeBAL(ar, m_area2LabelTal, m_nAreaSelectTal)) return false;

	//ar.Flush();
	//file.Flush();
	//file.Close();

	//return true;
}

int CCoordinateProcess09File::saveBrainAreaLabelMni()
{
	return m_area2LabelMni.saveBrainPointLabel();

	////open a save file;
	//static TCHAR szFilter[] = _T("Brain Area Label(*.bal)|*.bal|All Files(*.*)|*.*||");
	//static int nIndex = 1;
	//CString m_sVIName = _T("BrainAreaLabel.bal");
	//CFileDialog FileDlg(FALSE, NULL, m_sVIName, OFN_OVERWRITEPROMPT, szFilter);
	//FileDlg.m_ofn.nFilterIndex = (DWORD)nIndex;
	//if (FileDlg.DoModal() != IDOK) return false;
	////check path, in case not file extension;
	//CString path = FileDlg.GetPathName();
	//if (-1 == path.Find(_T(".bal"))) {
	//	path += _T(".bal");
	//}
	//CFile file;//(path, CFile::modeCreate | CFile::modeWrite );
	//if (!file.Open(path, CFile::modeCreate | CFile::modeWrite)) {
	//	return false;
	//}
	//CArchive ar(&file, CArchive::store);

	//if (!this->serializeBAL(ar, m_area2LabelMni, m_nAreaSelectMni)) return false;

	//ar.Flush();
	//file.Flush();
	//file.Close();

	//return true;
}
