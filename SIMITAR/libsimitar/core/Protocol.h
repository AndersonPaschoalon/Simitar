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

/**
 * @brief Enumeration of the network protocols known by SIMITAR, grouped by
 * layer (link, network, transport and application).
 */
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

/// Alias of protocol_enum used throughout the library.
typedef protocol_enum protocol;

/// Numeric protocol identifier: an EtherType (link layer) or an IP protocol number.
typedef unsigned short int protocol_code;

/// EtherType of IPv4 (0x0800).
const protocol_code IPV4_CODE = 2048;
/// EtherType of ARP (0x0806).
const protocol_code ARP_CODE = 2054;
/// Alternative EtherType value (0x0808) that is also mapped to ARP.
const protocol_code ARP_CODE_REV = 2056;
/// EtherType of IPv6 (0x86DD).
const protocol_code IPV6_CODE = 34525;
/// IP protocol number of ICMP.
const protocol_code ICMP_CODE = 1;
/// IP protocol number of TCP.
const protocol_code TCP_CODE = 6;
/// IP protocol number of UDP.
const protocol_code UDP_CODE = 17;
/// IP protocol number of DCCP.
const protocol_code DCCP_CODE = 33;
/// IP protocol number of GRE.
const protocol_code GRE_CODE = 47;
/// IP protocol number of ICMPv6.
const protocol_code ICMPV6_CODE = 58;
/// IP protocol number of SCTP.
const protocol_code SCTP_CODE = 132;

/// Textual name of ARP.
const char STR__ARP[] = "ARP";
/// Textual name of BGP.
const char STR__BGP[] = "BGP";
/// Textual name of DCCP.
const char STR__DCCP[] = "DCCP";
/// Textual name of DHCP.
const char STR__DHCP[] = "DHCP";
/// Textual name of DNS.
const char STR__DNS[] = "DNS";
/// Textual name of Ethernet.
const char STR__ETHERNET[] = "ETHERNET";
/// Textual name of FTP.
const char STR__FTP[] = "FTP";
/// Textual name of GRE.
const char STR__GRE[] = "GRE";
/// Textual name of HTTP.
const char STR__HTTP[] = "HTTP";
/// Textual name of HTTPS.
const char STR__HTTPS[] = "HTTPS";
/// Textual name of ICMP.
const char STR__ICMP[] = "ICMP";
/// Textual name of ICMPv6.
const char STR__ICMPV6[] = "ICMPV6";
/// Textual name of IPv4.
const char STR__IPV4[] = "IPV4";
/// Textual name of IPv6.
const char STR__IPV6[] = "IPV6";
/// Textual name of SCTP.
const char STR__SCTP[] = "SCTP";
/// Textual name of SMTP.
const char STR__SMTP[] = "SMTP";
/// Textual name of SNMP.
const char STR__SNMP[] = "SNMP";
/// Textual name of SSH.
const char STR__SSH[] = "SSH";
/// Textual name of TACACS.
const char STR__TACACS[] = "TACACS";
/// Textual name of TCP.
const char STR__TCP[] = "TCP";
/// Textual name of Telnet.
const char STR__Telnet[] = "Telnet";
/// Textual name of UDP.
const char STR__UDP[] = "UDP";
/// Textual name used for an unset or unknown protocol.
const char STR__NULL[] = "NULL";

/**
 * @brief Wrapper around a protocol value, with conversions from and to its
 * textual name and from its numeric code (EtherType or IP protocol number).
 */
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

	/**
	 * @brief Builds a protocol from an enumeration value.
	 * @param proto Protocol value.
	 */
	Protocol(const protocol& proto);
	/**
	 * @brief Builds a protocol from its textual name (e.g. "TCP", "IPV4").
	 * Unknown names result in PROTOCOL__NULL.
	 * @param proto Null-terminated protocol name.
	 */
	Protocol(const char* proto);
	/**
	 * @brief Builds a protocol from its numeric code (EtherType or IP protocol
	 * number). Unknown codes result in PROTOCOL__NULL.
	 * @param pcode Protocol code.
	 */
	Protocol(const protocol_code& pcode);
	/**
	 * @brief Copy assignment. Self-assignment is reported on stderr and ignored.
	 * @param rhs Protocol to copy from.
	 * @return Reference to this object.
	 */
	Protocol& operator=(const Protocol& rhs) noexcept;

	/**
	 * @brief Returns the stored protocol value.
	 * @return Protocol enumeration value.
	 */
	protocol get();
	/**
	 * @brief Writes the textual name of the stored protocol into a buffer.
	 * @param vetc Output buffer; it must hold at least PROTOCOL_STR_SIZE characters.
	 */
	void get(char* vetc) const;

	/**
	 * @brief Returns the textual name of the stored protocol.
	 * @return Protocol name (e.g. "TCP"), or "NULL" if unset.
	 */
	string str();

	/**
	 * @brief Runs the regression tests of this class and prints the results.
	 */
	void regression_tests();

private:

	// Prints the protocol name to stdout.
	void print();

	protocol m_prot;

	// Copies the textual name of proto into cstr_proto.
	void protocol2cstr(const protocol& proto, char* cstr_proto) const;

	// Converts a textual protocol name into a protocol value.
	protocol cstr2protocol(const char* cstr_proto) const;

	// Converts a numeric protocol code into a protocol value.
	protocol code2protocol(const protocol_code& pcode) const;

	// Regression test of the construction from a name and get().
	bool test_get_protocol();
	// Regression test of get(char*).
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
