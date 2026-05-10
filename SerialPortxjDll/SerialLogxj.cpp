// StimLogxj.cpp: implementation of the CSerialLogxj class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SerialLogxj.h"



CSerialLogxj::CSerialLogxj()
{
	this->m_strLogFileName = "VisualAuditoryStimuliLog.txt";
}

CSerialLogxj::~CSerialLogxj()
{

}

int CSerialLogxj::recordDate()
{
	CTime t = CTime::GetCurrentTime();
	CString s;
	s.Format(_T("\n***Visual and Auditory Stimuli***\n Date:%d %d, %d; %d :%d :%d\n"),
				t.GetMonth(), t.GetDay(),t.GetYear(),t.GetHour(),t.GetMinute(), t.GetSecond());
	this->m_strStimLog += s;

	return true;
}

int CSerialLogxj::addTime(const DWORD time)
{
	CString s;
	s.Format(_T("\n%d"),time);
	this->m_strStimLog += s;
	return true;
}

int CSerialLogxj::saveLog()
{
	CStdioFile fLog;
	TRY{
	   fLog.Open((LPCTSTR)m_strLogFileName,CFile::modeCreate | CFile::modeWrite | CFile::typeText );
	}CATCH( CFileException, e ){
		TRACE(_T("Making log CFile err\n"));
		return false;
	}
	END_CATCH

	TRY{
		fLog.WriteString(this->m_strStimLog);
		fLog.Flush();
		fLog.Close();
	}CATCH(CFileException,e){
		TRACE(_T("Save MVAS err:%d\n"), ::GetLastError());
		fLog.Abort();
		return false;
	}
	END_CATCH
	return true;
}

int CSerialLogxj::addInfo(const CString info)
{
	CString s;
	s.Format(_T("\n%s"), info);
	this->m_strStimLog += s;
	return true;
}

int CSerialLogxj::saveAs()
{
	TCHAR szFilter[] = _T("Text Files(*.TXT)|*.TXT|All Files(*.*)|*.*||");

	CFileDialog FileDlg( FALSE, NULL, NULL, OFN_OVERWRITEPROMPT|OFN_HIDEREADONLY , szFilter );
	if( FileDlg.DoModal() == IDOK ){
		CString PathName = FileDlg.GetPathName();

		CStdioFile fLog;
		TRY{
		   fLog.Open((LPCTSTR)PathName,CFile::modeCreate | CFile::modeWrite | CFile::typeText );
		}CATCH( CFileException, e ){
			TRACE(_T("Making log CFile err\n"));
		return false;
		}END_CATCH

		TRY{
			fLog.WriteString(this->m_strStimLog);
			fLog.Flush();
			fLog.Close();
		}CATCH(CFileException,e){
			TRACE(_T("Save MVAS err:%d\n"), ::GetLastError());
			fLog.Abort();
			return false;
		}END_CATCH
			this->m_strLogFileName = PathName;
			return true;
	}
	return false;
}

int CSerialLogxj::empty()
{
	 this->m_strStimLog.Empty();
	 return true;
}

int CSerialLogxj::setFileName(const CString &fileName)
{
	this->m_strLogFileName = fileName;
	return true;
}

int CSerialLogxj::recordStimBegin()
{
	CTime t = CTime::GetCurrentTime();
	CString s;
	s.Format(_T("***Visual and Auditory Stimuli***\n Date:%d %d, %d; %d :%d :%d\n"),
				t.GetMonth(), t.GetDay(),t.GetYear(),t.GetHour(),t.GetMinute(), t.GetSecond());
	this->m_strStimLog += s;
	return true;
}

int CSerialLogxj::stimBegin(CString info)
{
	CTime t = CTime::GetCurrentTime();
	CString s;
	s.Format(_T("\n***%s***\n Begin Date: %d %d, %d; %d::%d::%d \n\n"),
				info,t.GetMonth(), t.GetDay(),t.GetYear(),t.GetHour(),t.GetMinute(), t.GetSecond());
	this->m_strStimLog += s;
	return true;
}

int CSerialLogxj::stimEnd(CString info)
{
	CTime t = CTime::GetCurrentTime();
	CString s;
	s.Format(_T("\n\n***%s***\n End Date: %d %d, %d; %d::%d::%d\n"),
				info,t.GetMonth(), t.GetDay(),t.GetYear(),t.GetHour(),t.GetMinute(), t.GetSecond());
	this->m_strStimLog += s;

	return true;
}
