#pragma once

#include <Windows.h>
#include <atlstr.h>
#include <string.h>

// no unicode!
inline bool get_dll_path(char *res)
{
	CString this_path = _T("");
	WCHAR path[MAX_PATH];
	HMODULE hm;
	if (GetModuleHandleExW(
		GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
		(LPWSTR)&get_dll_path, &hm)) {
		GetModuleFileNameW(hm, path, sizeof(path));
		PathRemoveFileSpecW(path);
		this_path = CStringW(path);
		if (!this_path.IsEmpty() && this_path.GetAt(this_path.GetLength() - 1) != '\\')
			this_path += "\\";
	} else {
		return false;
	}
	//char *buf = NULL;
	LPTSTR buf = this_path.GetBuffer(this_path.GetLength());
	this_path.ReleaseBuffer();
	//_tcscpy_s(res, this_path.GetLength(), buf);// strcpy_s(res, buf);

	return true;
}
inline CString getDllPath()
{
	CString this_path = _T("");
	WCHAR path[MAX_PATH];
	HMODULE hm;
	if (GetModuleHandleExW(
		GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
		(LPWSTR)&get_dll_path, &hm)) {
		GetModuleFileNameW(hm, path, sizeof(path));
		PathRemoveFileSpecW(path);
		this_path = CStringW(path);
		if (!this_path.IsEmpty() && this_path.GetAt(this_path.GetLength() - 1) != '\\')
			this_path += "\\";
	} else {
		return false;
	}

	return this_path;
	////char *buf = NULL;
	//LPTSTR buf = this_path.GetBuffer(this_path.GetLength());
	//this_path.ReleaseBuffer();
	//_tcscpy_s(res, this_path.GetLength(), buf);// strcpy_s(res, buf);

	//return true;
}

class AFX_EXT_CLASS  CGetDllPath
{
public:
	CGetDllPath();
	~CGetDllPath();
};

