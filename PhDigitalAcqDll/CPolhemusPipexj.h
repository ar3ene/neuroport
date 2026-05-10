#pragma once

class CPolhemusPipexj  
{
 public:
	CPolhemusPipexj();
	virtual ~CPolhemusPipexj();
public:
	int test(int argc, char* argv[]);
	VOID	ReadPipe(HANDLE hndPipe, HANDLE hndReadEvent);
	VOID	DisplayFrame(PBYTE pBuf, DWORD dwSize);
	VOID	DisplayExpectedFormat(VOID);
	VOID	DisplayG4NativeFrame(PBYTE pBuf, DWORD dwSize);
 };


