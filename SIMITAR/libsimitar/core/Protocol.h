/*
 * Protocol.h
 *
 *  Created on: 5 de abr de 2017
 *      Author: anderson
 */

#ifndef PROTOCOL_H_
#define PROTOCOL_H_
#include <string.h>
#include <iostream>

//#include "Defines.h"
#include "utils/RegressionTests.h"

namespace simitar
{
namespace core
{
using utils::RegressionTests;

//#include "MesserLog.h"
//#define LOG_LEVEL INFO
#define LOG_LEVEL INFO
#define PROTOCOL_STR_SIZE 15

enum protocol_enum
{
	PROTOCOL__NULL,    //!< No valid protocol setted
	// Link layer protocols
	PROTOCOL__ETHERNET,    //!< Ethernet protocol
	//Network layer protocols
	PROTOCOL__IPV4,    //!< IPv4 network protocol
	PROTOCOL__IPV6,    //!< IPv6 network protocol
	PROTOCOL__ARP,     //!< ARP protocol
	PROTOCOL__ICMP,    //!< ICMP network protocol
	PROTOCOL__ICMPV6,  //!< ICMPv6 network protocol
	// Transport layer protocols
	PROTOCOL__TCP,     //!< TCP transport protocol
	PROTOCOL__UDP,     //!< UDP transport protocol
	PROTOCOL__DCCP,    //!< DCCP protocol
	PROTOCOL__GRE,     //!< GRE protocol
	PROTOCOL__SCTP,    //!< SCTP protocol
	// Application layer protocols
	PROTOCOL__HTTP,    //!< HTTP application protocol
	PROTOCOL__HTTPS,   //!< HTTPS application protocol
	PROTOCOL__SNMP,    //!< SNMP application protocol
	PROTOCOL__SMTP,    //!< SMTP application protocol
	PROTOCOL__FTP,     //!< FTP application protocol
	PROTOCOL__BGP,     //!< BGP protocol
	PROTOCOL__DHCP,    //!< DHCP application protocol
	PROTOCOL__DNS,     //!< DNS application protocol
	PROTOCOL__SSH,     //!< SSH application protocol
	PROTOCOL__Telnet,  //!< Telnet application protocol
	PROTOCOL__TACACS  //!< TACACS application protocol

};

typedef protocol_enum protocol;

typedef unsigned short int protocol_code;

const protocol_code IPV4_CODE = 2048;
const protocol_code ARP_CODE = 2054;
const protocol_code ARP_CODE_REV = 2056;
const protocol_code IPV6_CODE = 34525;
const protocol_code ICMP_CODE = 1;
const protocol_code TCP_CODE = 6;
const protocol_code UDP_CODE = 17;
const protocol_code DCCP_CODE = 33;
const protocol_code GRE_CODE = 47;
const protocol_code ICMPV6_CODE = 58;
const protocol_code SCTP_CODE = 132;

const char STR__ARP[] = "ARP";
const char STR__BGP[] = "BGP";
const char STR__DCCP[] = "DCCP";
const char STR__DHCP[] = "DHCP";
const char STR__DNS[] = "DNS";
const char STR__ETHERNET[] = "ETHERNET";
const char STR__FTP[] = "FTP";
const char STR__GRE[] = "GRE";
const char STR__HTTP[] = "HTTP";
const char STR__HTTPS[] = "HTTPS";
const char STR__ICMP[] = "ICMP";
const char STR__ICMPV6[] = "ICMPV6";
const char STR__IPV4[] = "IPV4";
const char STR__IPV6[] = "IPV6";
const char STR__SCTP[] = "SCTP";
const char STR__SMTP[] = "SMTP";
const char STR__SNMP[] = "SNMP";
const char STR__SSH[] = "SSH";
const char STR__TACACS[] = "TACACS";
const char STR__TCP[] = "TCP";
const char STR__Telnet[] = "Telnet";
const char STR__UDP[] = "UDP";
const char STR__NULL[] = "NULL";

class Protocol
{
public:
	/**
	 * @brief Default constructor
	 */
	Protocol();

	/**
	 * @brief Destructor
	 */
	virtual ~Protocol();

	Protocol(const protocol& proto);
	Protocol(const char* proto);
	Protocol(const protocol_code& pcode);
	Protocol& operator=(const Protocol& rhs) noexcept;

	protocol get();
	void get(char* vetc) const;

	string str();

	void regression_tests();

private:

	void print();

	protocol m_prot;

	void protocol2cstr(const protocol& proto, char* cstr_proto) const;

	protocol cstr2protocol(const char* cstr_proto) const;

	protocol code2protocol(const protocol_code& pcode) const;

	bool test_get_protocol();
	bool test_get_char();
};

/*
 class Protocol
 {
 public:
 Protocol();
 virtual ~Protocol();
 Protocol(const protocol& proto);
 Protocol(const char* proto);
 Protocol(const protocol_code& pcode);
 Protocol& operator=(const Protocol& other) noexcept;

 protocol get();
 void get(char* vetc);
 void print();
 void regression_tests();

 private:
 char m_prot_char[CHAR_BUFFER];
 protocol m_prot;
 bool test_get_protocol();
 bool test_get_char();
 };
 */

} // namespace core
} // namespace simitar

#endif /* PROTOCOL_H_ */
