#pragma once
#include "MeMulticast02Operation.h"

class AFX_EXT_CLASS CMeMulticastxj : public CMeMulticast02Operation
{
public:
	CMeMulticastxj();
	~CMeMulticastxj();
public:


public:
	int winSocket();
	int findWifiShieldOpenBci();
	int findWifiShieldOpenBcix();
	int ssdp();

	int reliableMulticastSender();
	int reliableMulticastReceiver();
};

/*
HTTP/1.1 200 OK
EXT:
CACHE-CONTROL: max-age=1200
SERVER: Arduino/1.0 UPNP/1.1 PTW-0001-C92A/929000226503
USN: uuid:38323636-4558-4dda-9188-cda0e645c92a
ST: urn:schemas-upnp-org:device:Basic:1
LOCATION: http://0.0.0.0:80/description.xml


*/
