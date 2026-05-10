#include "stdafx.h"
#include "ProcessCall4exe.h"


CProcessCall4exe::CProcessCall4exe()
{
}


CProcessCall4exe::~CProcessCall4exe()
{
}


size_t CProcessCall4exe::executeProcess(std::wstring FullPathToExe, std::wstring Parameters, size_t SecondsToWait)
{
	size_t iMyCounter = 0, iReturnVal = 0, iPos = 0;
	DWORD dwExitCode = 0;
	std::wstring sTempStr = L"";

	/* - NOTE - You should check here to see if the exe even exists */

	/* Add a space to the beginning of the Parameters */
	if (Parameters.size() != 0) {
		if (Parameters[0] != L' ') {
			Parameters.insert(0, L" ");
		}
	}

	/* The first parameter needs to be the exe itself */
	sTempStr = FullPathToExe;
	iPos = sTempStr.find_last_of(L"\\");
	sTempStr.erase(0, iPos + 1);
	Parameters = sTempStr.append(Parameters);

	/* CreateProcessW can modify Parameters thus we allocate needed memory */
	wchar_t * pwszParam = new wchar_t[Parameters.size() + 1];
	if (pwszParam == 0) {
		return 1;
	}
	const wchar_t* pchrTemp = Parameters.c_str();
	wcscpy_s(pwszParam, Parameters.size() + 1, pchrTemp);

	/* CreateProcess API initialization */
	STARTUPINFOW siStartupInfo;
	PROCESS_INFORMATION piProcessInfo;
	memset(&siStartupInfo, 0, sizeof(siStartupInfo));
	memset(&piProcessInfo, 0, sizeof(piProcessInfo));
	siStartupInfo.cb = sizeof(siStartupInfo);

	if (CreateProcessW(const_cast<LPCWSTR>(FullPathToExe.c_str()),
		pwszParam, 0, 0, false,
		CREATE_DEFAULT_ERROR_MODE, 0, 0,
		&siStartupInfo, &piProcessInfo) != false) {
		/* Watch the process. */
		dwExitCode = WaitForSingleObject(piProcessInfo.hProcess, (SecondsToWait * 1000));
	} else {
		/* CreateProcess failed */
		iReturnVal = GetLastError();
	}

	/* Free memory */
	delete[]pwszParam;
	pwszParam = 0;

	/* Release handles */
	CloseHandle(piProcessInfo.hProcess);
	CloseHandle(piProcessInfo.hThread);

	return iReturnVal;
}


PROCESS_INFORMATION CProcessCall4exe::launchProcess(std::string app, std::string arg)
{

	// Prepare handles.
	STARTUPINFO si;
	PROCESS_INFORMATION pi; // The function returns this
	ZeroMemory(&si, sizeof(si));
	si.cb = sizeof(si);
	ZeroMemory(&pi, sizeof(pi));

	//Prepare CreateProcess args
	std::wstring app_w(app.length(), L' '); // Make room for characters
	std::copy(app.begin(), app.end(), app_w.begin()); // Copy string to wstring.

	std::wstring arg_w(arg.length(), L' '); // Make room for characters
	std::copy(arg.begin(), arg.end(), arg_w.begin()); // Copy string to wstring.

	std::wstring input = app_w + L" " + arg_w;
	wchar_t* arg_concat = const_cast<wchar_t*>(input.c_str());
	const wchar_t* app_const = app_w.c_str();

	// Start the child process.
	if (!CreateProcessW(
		app_const,      // app path
		arg_concat,     // Command line (needs to include app path as first argument. args seperated by whitepace)
		NULL,           // Process handle not inheritable
		NULL,           // Thread handle not inheritable
		FALSE,          // Set handle inheritance to FALSE
		0,              // No creation flags
		NULL,           // Use parent's environment block
		NULL,           // Use parent's starting directory
		&si,            // Pointer to STARTUPINFO structure
		&pi)           // Pointer to PROCESS_INFORMATION structure
		) {
		printf("CreateProcess failed (%d).\n", GetLastError());
		throw std::exception("Could not create child process");
	} else {
		//std::cout << "[          ] Successfully launched child process" << std::endl;
	}

	// Return process handle
	return pi;
}

bool CProcessCall4exe::checkIfProcessIsActive(PROCESS_INFORMATION pi)
{
	// Check if handle is closed
	if (pi.hProcess == NULL) {
		printf("Process handle is closed or invalid (%d).\n");
		return FALSE;
	}

	// If handle open, check if process is active
	DWORD lpExitCode = 0;
	if (GetExitCodeProcess(pi.hProcess, &lpExitCode) == 0) {
		printf("Cannot return exit code (%d).\n", GetLastError());
		throw std::exception("Cannot return exit code");
	} else {
		if (lpExitCode == STILL_ACTIVE) {
			return TRUE;
		} else {
			return FALSE;
		}
	}
}

bool CProcessCall4exe::stopProcess(PROCESS_INFORMATION &pi)
{
	// Check if handle is invalid or has allready been closed
	if (pi.hProcess == NULL) {
		printf("Process handle invalid. Possibly allready been closed (%d).\n");
		return 0;
	}

	// Terminate Process
	if (!TerminateProcess(pi.hProcess, 1)) {
		printf("ExitProcess failed (%d).\n", GetLastError());
		return 0;
	}

	// Wait until child process exits.
	if (WaitForSingleObject(pi.hProcess, INFINITE) == WAIT_FAILED) {
		printf("Wait for exit process failed(%d).\n", GetLastError());
		return 0;
	}

	// Close process and thread handles.
	if (!CloseHandle(pi.hProcess)) {
		printf("Cannot close process handle(%d).\n", GetLastError());
		return 0;
	} else {
		pi.hProcess = NULL;
	}

	if (!CloseHandle(pi.hThread)) {
		printf("Cannot close thread handle (%d).\n", GetLastError());
		return 0;
	} else {
		pi.hProcess = NULL;
	}
	return 1;
}

int CProcessCall4exe::openExeShell()
{
	LPITEMIDLIST pidlWinFiles = NULL;
	LPITEMIDLIST pidlItems = NULL;
	IShellFolder *psfWinFiles = NULL;
	IShellFolder *psfDeskTop = NULL;
	LPENUMIDLIST ppenum = NULL;
	STRRET strDispName;
	TCHAR pszParseName[MAX_PATH];
	ULONG celtFetched;
	SHELLEXECUTEINFO ShExecInfo;
	HRESULT hr;
	BOOL fBitmap = FALSE;

	hr = SHGetFolderLocation(NULL, CSIDL_WINDOWS, NULL, NULL, &pidlWinFiles);

	hr = SHGetDesktopFolder(&psfDeskTop);

	hr = psfDeskTop->BindToObject(pidlWinFiles, NULL, IID_IShellFolder, (LPVOID *)&psfWinFiles);
	hr = psfDeskTop->Release();

	hr = psfWinFiles->EnumObjects(NULL, SHCONTF_FOLDERS | SHCONTF_NONFOLDERS, &ppenum);

	while (hr = ppenum->Next(1, &pidlItems, &celtFetched) == S_OK && (celtFetched) == 1) {
		psfWinFiles->GetDisplayNameOf(pidlItems, SHGDN_FORPARSING, &strDispName);
		StrRetToBuf(&strDispName, pidlItems, pszParseName, MAX_PATH);
		CoTaskMemFree(pidlItems);
		if (StrCmpI(PathFindExtension(pszParseName), TEXT(".bmp")) == 0) {
			fBitmap = TRUE;
			break;
		}
	}

	ppenum->Release();

	if (fBitmap) {
		ShExecInfo.cbSize = sizeof(SHELLEXECUTEINFO);
		ShExecInfo.fMask = NULL;
		ShExecInfo.hwnd = NULL;
		ShExecInfo.lpVerb = NULL;
		ShExecInfo.lpFile = pszParseName;
		ShExecInfo.lpParameters = NULL;
		ShExecInfo.lpDirectory = NULL;
		ShExecInfo.nShow = SW_MAXIMIZE;
		ShExecInfo.hInstApp = NULL;

		ShellExecuteEx(&ShExecInfo);
	}

	CoTaskMemFree(pidlWinFiles);
	psfWinFiles->Release();

	return 0;
}
