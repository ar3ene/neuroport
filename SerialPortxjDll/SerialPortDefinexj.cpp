#include "stdafx.h"
#include "serialportdefinexj.h"
#include "io.h"


/***************************************************************************
Name:               uASCIIToHex

Input Values:
	char
		szStr[]				:String of ASCII characters that make up a hex
							 integer value to be converted.
							 Note that the string may NOT be null-terminated.
	int
		nLen				:Length of input string.

Output Values:
	None.

Returned Value:
	unsigned int			:Integer equivalent of input array.

Description:
	This routine translates a character ASCII array which is
	hex to its equivalent integer value.

***************************************************************************/
unsigned int uASCIIToHex( char szStr[], int nLen )
{
	char
		chTemp;
	unsigned int
		uVal;
	int
		nCnt;

	uVal = 0;
	for ( nCnt = 0; nCnt < nLen; ++nCnt )
	{
		chTemp = szStr[nCnt];
		/*
		 * Convert hex ASCII digits to values to add to total value.
		 */
		if ( (chTemp >= '0') && (chTemp <= '9') )
		{
			chTemp -= '0';
		} /* if */
		else if ( (chTemp >= 'A') && (chTemp <= 'F') )
		{
			chTemp = 0x0000000a + (chTemp - 'A');
		} /* else if */
		else if ( (chTemp >= 'a') && (chTemp <= 'f') )
		{
			chTemp = 0x0000000a + (chTemp - 'a');
		} /* else if */
		else
		{
			/*
			 * We've hit a non-hex character.
			 */
			return( 0 );
		} /* else */

		/*
		 * Shift result into position of total value.
		 */
		uVal |= (chTemp << (4 * (nLen - 1 - nCnt)));
	} /* for */

	return( uVal );
} /* uASCIIToHex */
/*****************************************************************
Routine:    bExtractValue

Inputs:	pszVal - value to be extracted, uLen - length of value
		fDivisor - how to break up information, pfValue - data

Returns:

Description: This routine breaks up the transformation into
			 there individual components

*****************************************************************/
bool bExtractValue( char *pszVal, unsigned uLen,
					float fDivisor, float *pfValue )
{
    unsigned
        i;
    char
        szBuff[ 10 ];

    *pfValue = BAD_FLOAT;

    /*
     * Make sure that the first character is either a + or -.
     */
    if( *pszVal != '-' && *pszVal != '+' )
	{
      return false;
	} /* if */

    /*
     * Copy the + or - character to the buffer
     */
    szBuff[0] = *pszVal;

    /*
     * Copy the rest of the value.  Make sure that the remainder of
     * the value string contains only digits 0 - 9.
     */
    for( i = 1; i < uLen; i++ )
    {
        if( pszVal[i] < '0' || pszVal[i] > '9' )
		{
             return false;
		} /* if */

        szBuff[i] = pszVal[i];
    } /* for */

    /*
     * Null terminate the string.
     */
    szBuff[i] = '\0';

    *pfValue = float(atof( szBuff ) / fDivisor);
    
    return true;
} /* bExtractValue */
/*****************************************************************
Routine:   nGetHex1

Inputs:		char *sz - the buffer that contains the 2 hex chars
			of information to be decoded
	
Returns:	int u - the decimal value of the decoding
	
Description:
	Converts two (2) hex characters to its decimal equivialent

*****************************************************************/
int nGetHex1(char *sz)
{
    unsigned int u;

    u=sz[0] & 0xff;

    return u;
} /* nGetHex1 */
/*****************************************************************
Routine:   nGetHex2

Inputs:		char *sz - the buffer that contains the 2 hex chars
			of information to be decoded
	
Returns:	int u - the decimal value of the decoding
	
Description:
	Converts two (2) hex characters to its decimal equivialent

*****************************************************************/
int nGetHex2(char *sz)
{
    unsigned int u;

    u=sz[0] & 0xff;
    u|=((sz[1] & 0xFF) << 8);

    return u;
} /* nGetHex2 */
/*****************************************************************
Routine:   nGetHex4

Inputs:		char *sz - the buffer that contains the 4 hex chars
			of information to be decoded
	
Returns:	int u - the decimal value of the decoding
	
Description:
	Converts two (4) hex characters to its decimal equivialent

*****************************************************************/
int nGetHex4(char *sz)
{
    unsigned int u;

    u=sz[0] & 0xff;
    u|=((sz[1] & 0xFF) << 8);
    u|=((sz[2] & 0xFF) << 16);
    u|=((sz[3] & 0xFF) << 24);

    return (int) u;
} /* nGetHex4 */
/*****************************************************************
Routine:   fGetFloat

Inputs:		char *sz - the buffer that contains the 2 hex chars
			of information to be decoded
	
Returns:	int f - the float value of the decoding
	
Description:
	Converts two (2) hex characters to its float equivialent

*****************************************************************/
float fGetFloat(char *sz)
{
    float f;
    unsigned int *pu;

    pu =((unsigned int *)&f);

    (*pu)=sz[0] & 0xff;
    (*pu)|=((sz[1] & 0xFF) << 8);
    (*pu)|=((sz[2] & 0xFF) << 16);
    (*pu)|=((sz[3] & 0xFF) << 24);

    return f;
} /* fGetFloat */


/*****************************************************************
Project Files Included
*****************************************************************/

/*****************************************************************
Defines
*****************************************************************/

/*****************************************************************
Global Variables
*****************************************************************/
char
	pszStringValue[256];
char
	pszFileName[MAX_PATH];
void GetINIFileName();


/*****************************************************************
Name:				GetINIFileName

Inputs:
	None.

Return Value:
	None.

Description:    This routine gets the name of the ini file and stores
				it in the pszFileName variable.
*****************************************************************/
void GetINIFileName()
{
	//char
	//	cExecPath[MAX_PATH];
	//char 
	//	*pszPathofFile;

	///*
	// * Get the path of the program executable since this is where the ini
	// * files are stored
	// */
	// 
	//if(GetModuleFileName( (HMODULE)AfxGetInstanceHandle(),  cExecPath, sizeof(cExecPath)))
	//{	
	//	pszPathofFile = strrchr(cExecPath, '\\'); /* remove the current EXE name from the path */
	//	if(pszPathofFile)
	//	{		
	//		*(pszPathofFile + 1) = '\0';		
	//	} /* if */
	//} /* if */

	//sprintf( pszFileName, "%sCombinedAPISample.ini", cExecPath );
	//if ( _access( pszFileName , 02 ) == -1 )
	//{
	//	/*
	//	 * because we can't write to the INI file (i.e. if the executable is on a CD)
	//	 * we will use the Windows default, else we use the executable's path as our
	//	 * INI file directory.
	//	 */
	//	sprintf( pszFileName, "CombinedAPISample.ini" );
	//} /* if */
} /* GetINIFileName */
/*****************************************************************
Name:				ReadINIParm

Inputs:
	char * pszSection - the section of the ini file to read info from
	char * pszVariableName - the variable name to read into from
	char * pszDefaultValue - the default value for the variable
	int nSize - the size of the buffer to be written to
	int * nValue - the int value that is read

Return Value:
	None.

Description:   This routine read a int value from the ini file
				under the specified header and the specified variable
*****************************************************************/
void ReadINIParm( char * pszSection,
				  char * pszVariableName,
				  char * pszDefaultValue,
				  int nSize,
				  int * nValue )
{
	//GetINIFileName();
	//GetPrivateProfileString( pszSection, pszVariableName, pszDefaultValue, pszStringValue, 
	//						 nSize, pszFileName);
	//*nValue = atoi( pszStringValue );
} /* ReadINIParm */
/*****************************************************************
Name:				ReadINIParm

Inputs:
	char * pszSection - the section of the ini file to read info from
	char * pszVariableName - the variable name to read into from
	char * pszDefaultValue - the default value for the variable
	int nSize - the size of the buffer to be written to
	bool * bValue - the boolean value that is read

Return Value:
	None.

Description:   This routine reads a boolean value from the ini file
				under the specified header and the specified variable
*****************************************************************/
void ReadINIParm( char * pszSection,
				  char * pszVariableName,
				  char * pszDefaultValue,
				  int nSize,
				  bool * bValue )
{
	//int
	//	nValue;
	//GetINIFileName();
	//GetPrivateProfileString( pszSection, pszVariableName, pszDefaultValue, pszStringValue, 
	//						 nSize, pszFileName);
	//nValue = atoi( pszStringValue );
	//*bValue = ( nValue == 1 ? TRUE : FALSE );
} /* ReadINIParm */
/*****************************************************************
Name:				ReadINIParm

Inputs:
	char * pszSection - the section of the ini file to read info from
	char * pszVariableName - the variable name to read into from
	char * pszDefaultValue - the default value for the variable
	int nSize - the size of the buffer to be written to
	char * pszValue - the char * value that is read

Return Value:
	None.

Description:   This routine read a char * value from the ini file
				under the specified header and the specified variable
*****************************************************************/
void ReadINIParm( char * pszSection,
				  char * pszVariableName,
				  char * pszDefaultValue,
				  int nSize,
				  char * pszValue )
{
	//GetINIFileName();
	//GetPrivateProfileString( pszSection, pszVariableName, pszDefaultValue, pszValue, 
	//						 nSize, pszFileName);
} /* ReadINIParm */
/*****************************************************************
Name:				WriteINIParm

Inputs:
	char * pszSection - the section of the ini file to write info to
	char * pszVariableName - the variable name to write into to
	char * pszValue - the value to be written

Return Value:
	None.

Description:   This routine writes an char * value to the ini file
				under the specified header and the specified variable
*****************************************************************/
void WriteINIParm( char * pszSection,
				   char * pszVariableName,
				   char * pszValue )
{
	//GetINIFileName();
	//WritePrivateProfileString(pszSection, pszVariableName, pszValue, pszFileName);
} /* WriteINIParm */
/*****************************************************************
Name:				WriteINIParm

Inputs:
	char * pszSection - the section of the ini file to write info to
	char * pszVariableName - the variable name to write into to
	int nValue - the value to be written

Return Value:
	None.

Description:   This routine writes an integer value to the ini file
				under the specified header and the specified variable
*****************************************************************/
void WriteINIParm( char * pszSection,
				   char * pszVariableName,
				   int nValue )
{
	//GetINIFileName();
	//sprintf( pszStringValue, "%d", nValue );
	//WritePrivateProfileString(pszSection, pszVariableName, pszStringValue, pszFileName);
} /* WriteINIParm */
/*****************************************************************

Name:					GetErrorResponse

Input Values:		
				char
					*pszReply - the error message reply to extract
								the error number from		
Output Values:

Return Value:
				char * pszErrorMsg - the error string found for the
									 corresponding error code.

Description:		
					This routine takes the error message which is in
					form (ERRORXX) pasrses out the XX and finds the
					corresponding error message.
*****************************************************************/
void GetErrorResponse( char * pszReply, char * pszErrorMsg )
{
	//char
	//	chErrorToSearchFor[8],
	//	chReturnedMsg[256],
	//	cExecPath[MAX_PATH],
	//	*pszPathofFile;

	///* 
	// * get the programs executable's path 
	// * this is also the path that will contain the ini files
	// * for this project
	// */

	//if(GetModuleFileName( (HMODULE)AfxGetInstanceHandle(),  cExecPath, sizeof(cExecPath)))
	//{	
	//	pszPathofFile = strrchr(cExecPath, '\\'); /* remove the current EXE name from the path */
	//	if(pszPathofFile)
	//	{		
	//		*(pszPathofFile + 1) = '\0';		
	//	} /* if */
	//} /* if */

	///* search for the specified error message */
	//sprintf( pszFileName, "%sCombinedAPIErrors.ini", cExecPath );
	//
	//if (!strnicmp(pszReply, "ERROR",5))
	//{
	//	pszReply += 5;
	//	sprintf( chErrorToSearchFor, "0x%c%c", pszReply[0], pszReply[1] );
	//	GetPrivateProfileString( "Error Messages", chErrorToSearchFor, "Unknown Error", 
	//							 chReturnedMsg, sizeof( chReturnedMsg ), pszFileName );
	//} /* if */
	//else
	//	sprintf( chReturnedMsg, "Unknown Error response" );

	//sprintf( pszErrorMsg, chReturnedMsg );
} /* GetErrorResponse */











CSerialPortDefinexj::CSerialPortDefinexj(void)
{
}

CSerialPortDefinexj::~CSerialPortDefinexj(void)
{
}
