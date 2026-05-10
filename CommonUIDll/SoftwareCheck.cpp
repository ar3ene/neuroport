// SoftwareCheck.cpp: implementation of the CSoftwareCheck class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SoftwareCheck.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSoftwareCheck::CSoftwareCheck()
{
	this->m_dwTrials = 0;
}

CSoftwareCheck::~CSoftwareCheck()
{

}

int CSoftwareCheck::saveUserID2system(DWORD userID)
{
	//CString pass;
	TCHAR pass[256];
	::GetSystemDirectory(pass, 256);
	TRACE(_T("Path:%s \n"), pass);
	CString s;
	s.Format(_T("%s"),pass);
	s += _T("\\xjsc.ini");
	CFile f;
	/*if(f.Open(s, CFile::modeWrite)){
		f.Write(&pass,sizeof(userID));
	}
	*/
	CFileException e;

	if( !f.Open( s, CFile::modeCreate | CFile::modeWrite, &e ) )
   {
#ifdef _DEBUG
   afxDump << _T("File could not be opened ") << e.m_cause << "\n";
#endif
   }
	CArchive ar(&f,CArchive::store);
	ar << userID;

	f.Write(&userID,sizeof(userID));
	f.Flush();
	f.Close();


	return true;
}


int CSoftwareCheck::checkDate(DWORD year, DWORD month, DWORD day)
{
	SYSTEMTIME st;
	::GetSystemTime(&st);
	//::GetDateFormat::timeGetTime(
	//::SystemParametersInfo(timeGetSystemTime
	CString si;

	/*
	si.Format("Please report bugs to:\n");
//	si += "   Please contact: \n";
	//si += "Jing Xiang, MD,Ph.D \n";
/*	si += "Researcher and Project Director \n";
	si += "Department of Diagnostic Imaging \n";
	si += "The Hospital for Sick Children \n";
	si += "Toronto, Canada, M5G 1X8\n";
	
	si += "E-mail:webmaster@macromedix.com";*/
	si = _T("Please update your software");
	if(st.wYear > year){
		::AfxMessageBox(si);
		return false;
	}
	else if(st.wYear == year){
		if(st.wMonth > month ){
			::AfxMessageBox(si);
			return false;
		}
	}
	
	return true;
}

int CSoftwareCheck::checkTrialTime(CString name, DWORD dwTrials)
{
	//CString pass;
	TCHAR dir[256];
	::GetSystemDirectory(dir, 256);
	//TRACE("Path:%s \n", dir);
	CString s;
	s.Format(_T("%s"), dir);
	s.TrimLeft();
	s.TrimRight();
	//s += "\\mslxj6481v6.dll";
	s += name;

	//TRACE("vc:%s\n", s);
	//read
	//check if the file exist;
	//try to find if there is file;
	WIN32_FIND_DATA FindFileData;
	HANDLE hFind;
	hFind = ::FindFirstFile(s, &FindFileData);
	if (hFind == INVALID_HANDLE_VALUE) {
		::AfxMessageBox(_T("Thank you for select our software!"));
		return false;
	} else {
		//TRACE ("The first file found is %s\n", FindFileData.cFileName);
		::FindClose(hFind);
	}

	//read the file;
	CFile fr(s, CFile::modeRead | CFile::modeNoTruncate | CFile::modeCreate);
	//check if it is first;
	CFileStatus status;
	fr.GetStatus(status);
	int ch = status.m_ctime.GetMinute();
	int cd = status.m_ctime.GetDay();
	int cm = status.m_ctime.GetMonth();
	int cy = status.m_ctime.GetYear();

	SYSTEMTIME st;
	::GetLocalTime(&st);
	int sh = st.wMinute;
	int sd = st.wDay;
	int sm = st.wMonth;
	int sy = st.wYear;

	if ((cd == sd) && (cm == sm) && (cy == sy)){
		//::AfxMessageBox("Welcome to 
		fr.Close();
	} else{

		CArchive arr(&fr, CArchive::load);
		arr >> this->m_dwTrials;

		arr.Close();
		fr.Close();

		if (this->m_dwTrials > dwTrials){
			CString si(_T("Please update your software"));
			/*
			si.Format("Please report bugs to:\n");
			//	si += "   Please contact: \n";
			si += "Jing Xiang, MD,Ph.D \n";
			//	si += "Researcher and Project Director \n";
			si += "Department of Diagnostic Imaging \n";
			si += "The Hospital for Sick Children \n";
			si += "Toronto, Canada, M5G 1X8\n";
			si += "E-mail:jing6481@yahoo.com";
			*/
			::AfxMessageBox(si);
			return false;
		}
	}

	//not expired;write;
	CFile fs(s, CFile::modeWrite);
	CArchive ars(&fs, CArchive::store);
	this->m_dwTrials++;
	ars << this->m_dwTrials;
	ars.Flush();
	ars.Close();
	fs.Close();

	//TRACE("vc trial:%d \n", this->m_dwTrials);
	return true;
}


int CSoftwareCheck::calculateDays4Month(int nYear, int nMonth)
{
	unsigned int daysPerMonth[] = { 31, (isLeapYear(nYear) ? 29 : 28), 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
	nMonth -= 1;//0 based;
 	if (nMonth < 0) return 0;
	if (nMonth >= 12) return 0;

	return daysPerMonth[nMonth];
}


int CSoftwareCheck::isLeapYear(int year)
{
 	return  ((year % 4) == 0) && (((year % 100) != 0) || ((year % 400) == 0));
}
