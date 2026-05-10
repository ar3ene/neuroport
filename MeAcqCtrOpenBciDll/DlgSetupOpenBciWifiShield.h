#pragma once

#include "..\MeAcqCtrExgDll\ExgDriverBciOpenxj.h"
#include "..\WifixjDll\MeSsdpServerxj.h"
#include "..\WifixjDll\MeMulticastxj.h"

#include "FaceBoardShim09Acq.h"
#include "Resource.h"
#include "afxwin.h"

#define MONITOR_OPENBCI_DEVICE 200
#define MAX_NTADRS_FLAGNAME 14

static int cmb2NtAdrsFlag[] =	//copied from ws2def.h
{
	AI_PASSIVE, // 0x00000100 Socket address will be used in bind() call
	AI_CANONNAME,//                0x00000002  // Return canonical name in first ai_canonname
	AI_NUMERICHOST,//               0x00000004  // Nodename must be a numeric address string
	AI_NUMERICSERV,//               0x00000008  // Servicename must be a numeric port number

	AI_ALL,//                      0x00000100  // Query both IP6 and IP4 with AI_V4MAPPED
	AI_ADDRCONFIG,//               0x00000400  // Resolution only if global address configured
	AI_V4MAPPED,//                 0x00000800  // On v6 failure, query v4 and convert to V4MAPPED format

	AI_NON_AUTHORITATIVE,//        0x00004000  // LUP_NON_AUTHORITATIVE
	AI_SECURE,//                   0x00008000  // LUP_SECURE
	AI_RETURN_PREFERRED_NAMES,//   0x00010000  // LUP_RETURN_PREFERRED_NAMES

	AI_FQDN,//                     0x00020000  // Return the FQDN in ai_canonname
	AI_FILESERVER,//               0x00040000  // Resolving fileserver name resolution
	AI_DISABLE_IDN_ENCODING,//     0x00080000  // Disable Internationalized Domain Names handling
	AI_EXTENDED,//                 0x80000000      // Indicates this is extended ADDRINFOEX(2/..) struct

};
static CStringA cmb2NtAdrsFlagName[] =	//copied from ws2def.h
{
	"AI_PASSIVE", // 0x00000100 Socket address will be used in bind() call
	"AI_CANONNAME",//                0x00000002  // Return canonical name in first ai_canonname
	"AI_NUMERICHOST",//               0x00000004  // Nodename must be a numeric address string
	"AI_NUMERICSERV",//               0x00000008  // Servicename must be a numeric port number

	"AI_ALL",//                      0x00000100  // Query both IP6 and IP4 with AI_V4MAPPED
	"AI_ADDRCONFIG",//               0x00000400  // Resolution only if global address configured
	"AI_V4MAPPED", //                 0x00000800  // On v6 failure, query v4 and convert to V4MAPPED format

	"AI_NON_AUTHORITATIVE", //        0x00004000  // LUP_NON_AUTHORITATIVE
	"AI_SECURE", //                   0x00008000  // LUP_SECURE
	"AI_RETURN_PREFERRED_NAMES", //   0x00010000  // LUP_RETURN_PREFERRED_NAMES

	"AI_FQDN", //                     0x00020000  // Return the FQDN in ai_canonname
	"AI_FILESERVER", //               0x00040000  // Resolving fileserver name resolution
	"AI_DISABLE_IDN_ENCODING", //     0x00080000  // Disable Internationalized Domain Names handling
	"AI_EXTENDED", //                 0x80000000      // Indicates this is extended ADDRINFOEX(2/..) struct

};

#define MAX_NTADRS_FAMILNAME 35
static int cmb2NtAdrsFamily[] =	  //copy from ws2def.h
{
	AF_UNSPEC,//      0               // unspecified
	AF_UNIX,//         1               // local to host (pipes, portals)
	AF_INET,//         2               // internetwork: UDP, TCP, etc.
	AF_IMPLINK,//      3               // arpanet imp addresses
	AF_PUP,//          4               // pup protocols: e.g. BSP
	AF_CHAOS,//        5               // mit CHAOS protocols
	AF_NS,//           6               // XEROX NS protocols
	AF_IPX,//          AF_NS           // IPX protocols: IPX, SPX, etc.
	AF_ISO,//          7               // ISO protocols
	AF_OSI,//          AF_ISO          // OSI is ISO
	AF_ECMA,//         8               // european computer manufacturers
	AF_DATAKIT,//      9               // datakit protocols
	AF_CCITT,//T        10              // CCITT protocols, X.25 etc
	AF_SNA,//          11              // IBM SNA
	AF_DECnet,//       12              // DECnet
	AF_DLI,//          13              // Direct data link interface
	AF_LAT,//          14              // LAT
	AF_HYLINK,//       15              // NSC Hyperchannel
	AF_APPLETALK,//    16              // AppleTalk
	AF_NETBIOS,//      17              // NetBios-style addresses
	AF_VOICEVIEW,//    18              // VoiceView
	AF_FIREFOX,//      19              // Protocols from Firefox
	AF_UNKNOWN1,//     20              // Somebody is using this!
	AF_BAN,//          21              // Banyan
	AF_ATM,//          22              // Native ATM Services
	AF_INET6,//        23              // Internetwork Version 6
	AF_CLUSTER,//      24              // Microsoft Wolfpack
	AF_12844,//        25              // IEEE 1284.4 WG AF
	AF_IRDA,//         26              // IrDA
	AF_NETDES,//       28              // Network Designers OSI & gateway

	AF_TCNPROCESS,//   29
	AF_TCNMESSAGE,//   30
	AF_ICLFXBM,//      31

	AF_BTH,//          32              // Bluetooth RFCOMM/L2CAP protocols

	AF_LINK,//         33
	AF_MAX,//          34

};

static CString cmb2NtAdrsFamilyName[] =	  //copy from ws2def.h
{
	_T("AF_UNSPEC"),//       0               // unspecified
	_T("AF_UNIX"),//         1               // local to host (pipes, portals)
	_T("AF_INET"),//         2               // internetwork: UDP, TCP, etc.
	_T("AF_IMPLINK"),//      3               // arpanet imp addresses
	_T("AF_PUP"),//          4               // pup protocols: e.g. BSP
	_T("AF_CHAOS"),//        5               // mit CHAOS protocols
	_T("AF_NS"),//           6               // XEROX NS protocols
	_T("AF_IPX"),//          AF_NS           // IPX protocols: IPX, SPX, etc.
	_T("AF_ISO"),//          7               // ISO protocols
	_T("AF_OSI"),//          AF_ISO          // OSI is ISO
	_T("AF_ECMA"),//         8               // european computer manufacturers
	_T("AF_DATAKIT"),//      9               // datakit protocols
	_T("AF_CCITT"),//        10              // CCITT protocols, X.25 etc
	_T("AF_SNA"),//          11              // IBM SNA
	_T("AF_DECnet"),//       12              // DECnet
	_T("AF_DLI"),//          13              // Direct data link interface
	_T("AF_LAT"),//          14              // LAT
	_T("AF_HYLINK"),//       15              // NSC Hyperchannel
	_T("AF_APPLETALK"),//    16              // AppleTalk
	_T("AF_NETBIOS"),//      17              // NetBios-style addresses
	_T("AF_VOICEVIEW"),//    18              // VoiceView
	_T("AF_FIREFOX"),//      19              // Protocols from Firefox
	_T("AF_UNKNOWN1"),//     20              // Somebody is using this!
	_T("AF_BAN"),//          21              // Banyan
	_T("AF_ATM"),//          22              // Native ATM Services
	_T("AF_INET6"),//        23              // Internetwork Version 6
	_T("AF_CLUSTER"),//      24              // Microsoft Wolfpack
	_T("AF_12844"),//        25              // IEEE 1284.4 WG AF
	_T("AF_IRDA"),//         26              // IrDA
	_T("AF_NETDES"),//       28              // Network Designers OSI & gateway

	_T("AF_TCNPROCESS"),//   29
	_T("AF_TCNMESSAGE"),//   30
	_T("AF_ICLFXBM"),//      31

	_T("AF_BTH"),//          32              // Bluetooth RFCOMM/L2CAP protocols

	_T("AF_LINK"),//         33
	_T("AF_MAX"),//          34


};


#define MAX_NTADRS_SOCKTYPE 5
static int cmb2NtAdrsSockType[] =	  //copy from ws2def.h
{
	SOCK_STREAM,//     1               /* stream socket */
	SOCK_DGRAM,//      2               /* datagram socket */
	SOCK_RAW,//        3               /* raw-protocol interface */
	SOCK_RDM,//        4               /* reliably-delivered message */
	SOCK_SEQPACKET,//  5               /* sequenced packet stream */

};

static CString cmb2NtAdrsSocktypeName[] =
{
	_T("SOCK_STREAM"),//     1               /* stream socket */
	_T("SOCK_DGRAM"),//       2               /* datagram socket */
	_T("SOCK_RAW"),//         3               /* raw-protocol interface */
	_T("SOCK_RDM"),//         4               /* reliably-delivered message */
	_T("SOCK_SEQPACKET"),//   5               /* sequenced packet stream */

};

#define MAX_NTADRS_PROTOCOL 29
static int cmb2NtAdrsProtocol[] =	  //copy from ws2def.h
{

	IPPROTO_HOPOPTS,//= 0,  // IPv6 Hop-by-Hop options

	IPPROTO_ICMP,//= 1,
	IPPROTO_IGMP,//= 2,
	IPPROTO_GGP,//= 3,

	IPPROTO_IPV4,//= 4,

	IPPROTO_ST,//= 5,

	IPPROTO_TCP,//= 6,

	IPPROTO_CBT,//= 7,
	IPPROTO_EGP,//= 8,
	IPPROTO_IGP,//= 9,

	IPPROTO_PUP,//= 12,
	IPPROTO_UDP,//= 17,
	IPPROTO_IDP,//= 22,

	IPPROTO_RDP,//= 27,



	IPPROTO_IPV6,//= 41, // IPv6 header
	IPPROTO_ROUTING,//= 43, // IPv6 Routing header
	IPPROTO_FRAGMENT,//= 44, // IPv6 fragmentation header
	IPPROTO_ESP,//= 50, // encapsulating security payload
	IPPROTO_AH,//= 51, // authentication header
	IPPROTO_ICMPV6,//= 58, // ICMPv6
	IPPROTO_NONE,//= 59, // IPv6 no next header
	IPPROTO_DSTOPTS,//= 60, // IPv6 Destination options


	IPPROTO_ND,//= 77,

	IPPROTO_ICLFXBM,//= 78,

	IPPROTO_PIM,//= 103,
	IPPROTO_PGM,//= 113,
	IPPROTO_L2TP,//= 115,
	IPPROTO_SCTP,//= 132,

	IPPROTO_RAW,//= 255,

	IPPROTO_MAX,//= 256,
	//
	//  These are reserved for internal use by Windows.
	//
	IPPROTO_RESERVED_RAW,//= 257,
	IPPROTO_RESERVED_IPSEC,//= 258,
	IPPROTO_RESERVED_IPSECOFFLOAD,//= 259,
	IPPROTO_RESERVED_WNV,//= 260,
	IPPROTO_RESERVED_MAX,//= 261
};

static CString cmb2NtAdrsProtocolName[] =
{
	_T("IPPROTO_HOPOPTS"), //= 0,  // IPv6 Hop-by-Hop options

	_T("IPPROTO_ICMP"), //= 1,
	_T("IPPROTO_IGMP"), //= 2,
	_T("IPPROTO_GGP"), //= 3,

	_T("IPPROTO_IPV4"), //= 4,

	_T("IPPROTO_ST"), //= 5,

	_T("IPPROTO_TCP"), //= 6,

	_T("IPPROTO_CBT"), //= 7,
	_T("IPPROTO_EGP"), //= 8,
	_T("IPPROTO_IGP"), //= 9,

	_T("IPPROTO_PUP"), //= 12,
	_T("IPPROTO_UDP"), //= 17,
	_T("IPPROTO_IDP"), //= 22,

	_T("IPPROTO_RDP"), //= 27,



	_T("IPPROTO_IPV6"), //= 41, // IPv6 header
	_T("IPPROTO_ROUTING"), //= 43, // IPv6 Routing header
	_T("IPPROTO_FRAGMENT"), //= 44, // IPv6 fragmentation header
	_T("IPPROTO_ESP"), //= 50, // encapsulating security payload
	_T("IPPROTO_AH"), //= 51, // authentication header
	_T("IPPROTO_ICMPV6"), //= 58, // ICMPv6
	_T("IPPROTO_NONE"), //= 59, // IPv6 no next header
	_T("IPPROTO_DSTOPTS"), //= 60, // IPv6 Destination options


	_T("IPPROTO_ND"), //= 77,

	_T("IPPROTO_ICLFXBM"), //= 78,

	_T("IPPROTO_PIM"), //= 103,
	_T("IPPROTO_PGM"), //= 113,
	_T("IPPROTO_L2TP"), //= 115,
	_T("IPPROTO_SCTP"), //= 132,

	_T("IPPROTO_RAW"), //= 255,

	_T("IPPROTO_MAX"), //= 256,
	//
	//  These are reserved for internal use by Windows.
	_T("IPPROTO_RESERVED_RAW"), //= 257,
	_T("IPPROTO_RESERVED_IPSEC"), //= 258,
	_T("IPPROTO_RESERVED_IPSECOFFLOAD"), //= 259,
	_T("IPPROTO_RESERVED_WNV"), //= 260,
	_T("IPPROTO_RESERVED_MAX"), //= 261
};

#define MAX_FINDWIFISHIELD_TYPE 4
static CString cmb2FindWifishieldType[] =
{
	_T("Find Wifi Standard"),
	_T("Find Wifi Professional"),//#define FIND_WIFISHIELDTYPE_PRO 1
	_T("Find Wifi TCP"),//#define FIND_WIFISHIELDTYPE_TCP 2
	_T("Find Wifi UDP"),//#define FIND_WIFISHIELDTYPE_UDP 3
};

#define MAX_STREAMSOCK_TYPE 6
static CString cmb2StreamSockType[] =
{
	_T("Stream Socket Standard"),
	_T("Stream Socket Professional"), 
	_T("Stream Socket TCP client"), 
	_T("Stream Socket TCP server"), 
	_T("Stream Socket UDP client"), 
	_T("Stream Socket UDP server"), 
};



class CDlgSetupOpenBciWifiShield : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgSetupOpenBciWifiShield)

public:
	CDlgSetupOpenBciWifiShield(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgSetupOpenBciWifiShield();

// Dialog Data
	enum { IDD = IDD_SETUPOPENBCIWIFISHIELD };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CFaceBoardShim09Acq* m_pFaceBoardShim;
	CExgDriverBciOpenxj* m_pExgDriver;
	CWifiUtilityxj* m_pWifiUtility;
	CMeSsdpServerxj* m_pSsdp;
 	CMeMulticastxj* m_pMulticast;

	CComboBox m_cmbWifiAdaptor;
	CComboBox m_cmbWifiNetwork;
	CComboBox m_cmbAddressTcp;
	CComboBox m_cmbAddressUdp;
	CComboBox m_cmbNtwkAdrsHintFlag;
	CComboBox m_cmbNtwkAdrsHintFamily;
 	CComboBox m_cmbAddressAll;
	CComboBox m_cmbNtwkHintSocketType;
	CComboBox m_cmbNtwkHintProtocol;
	CComboBox m_cmbFindWifishieldType;
	CComboBox m_cmbSockStreamType;

	CString m_sNodeNameAll;
	CString m_sServiceNameAll;

	int m_nIndexAdrsHintFlag;
	int m_nIndexAdrsHintFamily;
	int m_nIndexSocketType;
	int m_nIndexProtocol;
	CString m_sWifiInfo;

	LONGLONG m_nAcqBufSize;
	UINT m_nMonitUpdateTime;
	UINT_PTR m_uMonitorTimeID;

private:
	afx_msg void OnBnClickedBtnFindWifiAddressAll_old();

public:
 	int data2dlg();
	int dlg2data();

public:
	virtual BOOL OnInitDialog();

public:
	afx_msg void OnBnClickedBtnFindWifi();
 	afx_msg void OnCbnSelchangeCmbWifiAdaptor();
	afx_msg void OnCbnSelchangeCmbWifiNetwork();
	afx_msg void OnCbnSelchangeCmbWifiAddressTcp();
	afx_msg void OnCbnSelchangeCmbWifiAddressUdp();
	afx_msg void OnBnClickedBtnFindWifiAddressTcp();
	afx_msg void OnBnClickedBtnFindWifiAddressUdp();
	afx_msg void OnCbnSelchangeCmbWifiAdrsHintFlag();
	afx_msg void OnCbnSelchangeCmbWifiAdrsHintFamily();
	afx_msg void OnBnClickedBtnFindWifiAddressAll();
	afx_msg void OnCbnSelchangeCmbWifiAddressAll();
	afx_msg void OnBnClickedBtnListIpaddress();
	afx_msg void OnBnClickedBtnReset();
	afx_msg void OnBnClickedBtnLocalIp();
	afx_msg void OnCbnSelchangeCmbWifiAdrsHintSocketType();
	afx_msg void OnCbnSelchangeCmbWifiAdrsHintProtocol();
	afx_msg void OnBnClickedBtnFindWifiShieldOpenbci();
	afx_msg void OnBnClickedBtnPrepareSession();
	afx_msg void OnBnClickedBtnStreamStart();
	afx_msg void OnBnClickedBtnStreamStop();
	afx_msg void OnBnClickedBtnReleaseSession();
	afx_msg void OnEnChangeRicheditInfo();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnCbnSelchangeCmbFindWifishieldType();
	afx_msg void OnCbnSelchangeCmbSockstreamType();
};

//	CString m_sNodeNameTcp;
//	CString m_sServiceName;
//	CString m_sNodeNameUdp;
//	CString m_sServiceNameUdp;
//afx_msg void OnEnChangeEditNtnodenameTcp();
//afx_msg void OnEnChangeEditNtservicenameTcp();
//afx_msg void OnEnChangeEditNtnodenameUdp();
//afx_msg void OnEnChangeEditNtservicenameUdp();