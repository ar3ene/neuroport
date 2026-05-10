#pragma once
#define MYPORT 3589                  

static char MeSsdpMsg[] = "HTTP/1.1 200 OK\r\n"\
"CACHE-CONTROL: max-age=172800\r\n"\
"DATE: Wed Jul 11 05:55:53 2012 GMT\r\n"\
"EXT: \r\n"\
"LOCATION: http://192.168.1.110:8080/udap/api/data?target=smartText.xml\r\n"\
"SERVER: Linux/2.6.18-308.4.1.el5 UDAP/2.0 HP 55UB950V/2.0\r\n"\
"ST: urn:schemas-udap:service:smartText:1\r\n"\
"USN: uuid:33068e81-3306-0633-619b-9b61818e0633::urn:schemas-udap:service:smartText:1\r\n\r\n";

class  AFX_EXT_CLASS CMeSsdpServer
{
public:
	CMeSsdpServer();
	~CMeSsdpServer();
protected:
	BOOL m_bListen2Connect;
public:
	int listen2Connect();
	int bindlisten2();
};

