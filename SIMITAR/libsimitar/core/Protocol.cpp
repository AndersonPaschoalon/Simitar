/*
 * Protocol.cpp
 *
 *  Created on: 5 de abr de 2017
 *      Author: anderson
 */

#include "core/Protocol.h"

namespace simitar
{
namespace core
{

Protocol::Protocol()
{
	this->m_prot = PROTOCOL__NULL;
}

Protocol::~Protocol()
{
}

Protocol::Protocol(const protocol& proto)
{
	this->m_prot = proto;
}

Protocol::Protocol(const char* proto)
{
	this->m_prot = this->cstr2protocol(proto);
}

Protocol::Protocol(const protocol_code& pcode)
{
	this->m_prot = this->code2protocol(pcode);
}

Protocol& Protocol::operator=(const Protocol& rhs) noexcept
{
	//MESSER_LOG_INIT(LOG_LEVEL);

	if (this != &rhs)
	{
		this->m_prot = rhs.m_prot;
	}
	else
	{
		//MESSER_ALERT(
		//		"Attempted assignment of a StochasticModelFit object to itself :: m_prot=%d  @<%s, %s>",
		//		m_prot);
		std::cerr
				<< "Attempted assignment of a StochasticModelFit object to itself"
				<< std::endl;

	}

	//MESSER_LOG_END();
	return (*this);
}

protocol Protocol::get()
{
	return (this->m_prot);
}

void Protocol::get(char* vetc) const
{
	this->protocol2cstr(this->m_prot, vetc);
}

void Protocol::print()
{
	std::cout << this->str() << std::endl;
}

string Protocol::str()
{
	char cstr[20];
	this->protocol2cstr(this->m_prot, cstr);
	return (string(cstr));
}

void Protocol::regression_tests()
{
	RegressionTests rt = RegressionTests();

	rt.printHeader("class Protocol");
	rt.printTestResult("Get Protocol", this->test_get_protocol());
	rt.printTestResult("Get Protocol Char", this->test_get_char());

}

void Protocol::protocol2cstr(const protocol& proto, char* cstr_proto) const
{

	if (proto == PROTOCOL__ARP)
	{
		strcpy(cstr_proto, STR__ARP);
	}
	else if (proto == PROTOCOL__BGP)
	{
		strcpy(cstr_proto, STR__BGP);
	}
	else if (proto == PROTOCOL__DCCP)
	{
		strcpy(cstr_proto, STR__DCCP);
	}
	else if (proto == PROTOCOL__DHCP)
	{
		strcpy(cstr_proto, STR__DHCP);
	}
	else if (proto == PROTOCOL__DNS)
	{
		strcpy(cstr_proto, STR__DNS);
	}
	else if (proto == PROTOCOL__ETHERNET)
	{
		strcpy(cstr_proto, STR__ETHERNET);
	}
	else if (proto == PROTOCOL__FTP)
	{
		strcpy(cstr_proto, STR__FTP);
	}
	else if (proto == PROTOCOL__GRE)
	{
		strcpy(cstr_proto, STR__GRE);
	}
	else if (proto == PROTOCOL__HTTP)
	{
		strcpy(cstr_proto, STR__HTTP);
	}
	else if (proto == PROTOCOL__HTTPS)
	{
		strcpy(cstr_proto, STR__HTTPS);
	}
	else if (proto == PROTOCOL__ICMP)
	{
		strcpy(cstr_proto, STR__ICMP);
	}
	else if (proto == PROTOCOL__ICMPV6)
	{
		strcpy(cstr_proto, STR__ICMPV6);
	}
	else if (proto == PROTOCOL__IPV4)
	{
		strcpy(cstr_proto, STR__IPV4);
	}
	else if (proto == PROTOCOL__IPV6)
	{
		strcpy(cstr_proto, STR__IPV6);
	}
	else if (proto == PROTOCOL__SCTP)
	{
		strcpy(cstr_proto, STR__SCTP);
	}
	else if (proto == PROTOCOL__SMTP)
	{
		strcpy(cstr_proto, STR__SMTP);
	}
	else if (proto == PROTOCOL__SNMP)
	{
		strcpy(cstr_proto, STR__SNMP);
	}
	else if (proto == PROTOCOL__SSH)
	{
		strcpy(cstr_proto, STR__SSH);
	}
	else if (proto == PROTOCOL__TACACS)
	{
		strcpy(cstr_proto, STR__TACACS);
	}
	else if (proto == PROTOCOL__TCP)
	{
		strcpy(cstr_proto, STR__TCP);
	}
	else if (proto == PROTOCOL__Telnet)
	{
		strcpy(cstr_proto, STR__Telnet);
	}
	else if (proto == PROTOCOL__UDP)
	{
		strcpy(cstr_proto, STR__UDP);
	}
	else // proto == PROTOCOL__NULL or invalid_proto
	{
		strcpy(cstr_proto, STR__NULL);

	}

}

protocol Protocol::cstr2protocol(const char* cstr_proto) const
{

	protocol proto;

	if (strcmp("ARP", cstr_proto) == 0)
	{
		proto = PROTOCOL__ARP;
	}
	else if (strcmp("BGP", cstr_proto) == 0)
	{
		proto = PROTOCOL__BGP;
	}
	else if (strcmp("DCCP", cstr_proto) == 0)
	{
		proto = PROTOCOL__DCCP;
	}
	else if (strcmp("DHCP", cstr_proto) == 0)
	{
		proto = PROTOCOL__DHCP;
	}
	else if (strcmp("DNS", cstr_proto) == 0)
	{
		proto = PROTOCOL__DNS;
	}
	else if (strcmp("ETHERNET", cstr_proto) == 0)
	{
		proto = PROTOCOL__ETHERNET;
	}
	else if (strcmp("FTP", cstr_proto) == 0)
	{
		proto = PROTOCOL__FTP;
	}
	else if (strcmp("GRE", cstr_proto) == 0)
	{
		proto = PROTOCOL__GRE;
	}
	else if (strcmp("HTTP", cstr_proto) == 0)
	{
		proto = PROTOCOL__HTTP;
	}
	else if (strcmp("HTTPS", cstr_proto) == 0)
	{
		proto = PROTOCOL__HTTPS;
	}
	else if (strcmp("ICMP", cstr_proto) == 0)
	{
		proto = PROTOCOL__ICMP;
	}
	else if (strcmp("ICMPV6", cstr_proto) == 0)
	{
		proto = PROTOCOL__ICMPV6;
	}
	else if (strcmp("IPV4", cstr_proto) == 0)
	{
		proto = PROTOCOL__IPV4;
	}
	else if (strcmp("IPV6", cstr_proto) == 0)
	{
		proto = PROTOCOL__IPV6;
	}
	else if (strcmp("SCTP", cstr_proto) == 0)
	{
		proto = PROTOCOL__SCTP;
	}
	else if (strcmp("SMTP", cstr_proto) == 0)
	{
		proto = PROTOCOL__SMTP;
	}
	else if (strcmp("SNMP", cstr_proto) == 0)
	{
		proto = PROTOCOL__SNMP;
	}
	else if (strcmp("SSH", cstr_proto) == 0)
	{
		proto = PROTOCOL__SSH;
	}
	else if (strcmp("TACACS", cstr_proto) == 0)
	{
		proto = PROTOCOL__TACACS;
	}
	else if (strcmp("TCP", cstr_proto) == 0)
	{
		proto = PROTOCOL__TCP;
	}
	else if (strcmp("Telnet", cstr_proto) == 0)
	{
		proto = PROTOCOL__Telnet;
	}
	else if (strcmp("UDP", cstr_proto) == 0)
	{
		proto = PROTOCOL__UDP;
	}
	else if (strcmp("NULL", cstr_proto) == 0) // proto ==  or invalid_proto
	{
		proto = PROTOCOL__NULL;
	}
	else //invalid_proto
	{
		proto = PROTOCOL__NULL;
	}

	return (proto);
}

protocol Protocol::code2protocol(const protocol_code& pcode) const
{
	protocol proto;

	if (pcode == IPV4_CODE)
	{
		proto = PROTOCOL__IPV4;
	}
	else if (pcode == ARP_CODE)
	{
		proto = PROTOCOL__ARP;
	}

	else if (pcode == ARP_CODE_REV)
	{
		proto = PROTOCOL__ARP;
	}
	else if (pcode == IPV6_CODE)
	{
		proto = PROTOCOL__IPV6;
	}
	else if (pcode == ICMP_CODE)
	{
		proto = PROTOCOL__ICMP;
	}

	else if (pcode == TCP_CODE)
	{
		proto = PROTOCOL__TCP;
	}
	else if (pcode == UDP_CODE)
	{
		proto = PROTOCOL__UDP;
	}
	else if (pcode == DCCP_CODE)
	{
		proto = PROTOCOL__DCCP;
	}
	else if (pcode == GRE_CODE)
	{
		proto = PROTOCOL__GRE;
	}
	else if (pcode == ICMPV6_CODE)
	{
		proto = PROTOCOL__ICMPV6;
	}
	else if (pcode == SCTP_CODE)
	{
		proto = PROTOCOL__SCTP;
	}
	else
	{
		proto = PROTOCOL__NULL;
	}
	return (proto);
}

bool Protocol::test_get_protocol()
{
	char pc1[] = "ARP";
	char pc2[] = "TCP";
	char pc3[] = "UDP";
	char pc4[] = "IPV4";
	char pc5[] = "IPV6";
	char pc6[] = "ICMP";
	char pc7[] = "ICMPV6";
	char pc8[] = "HTTP";
	char pc9[] = "FTP";
	char pc10[] = "SCTP";
	char pc11[] = "DCCP";
	char pc12[] = "Blind Guardian";

	Protocol p1 = Protocol(pc1);
	Protocol p2 = Protocol(pc2);
	Protocol p3 = Protocol(pc3);
	Protocol p4 = Protocol(pc4);
	Protocol p5 = Protocol(pc5);
	Protocol p6 = Protocol(pc6);
	Protocol p7 = Protocol(pc7);
	Protocol p8 = Protocol(pc8);
	Protocol p9 = Protocol(pc9);
	Protocol p10 = Protocol(pc10);
	Protocol p11 = Protocol(pc11);
	Protocol p12 = Protocol(pc12);

	if (p1.get() != PROTOCOL__ARP)
		return (false);
	if (p2.get() != PROTOCOL__TCP)
		return (false);
	if (p3.get() != PROTOCOL__UDP)
		return (false);
	if (p4.get() != PROTOCOL__IPV4)
		return (false);
	if (p5.get() != PROTOCOL__IPV6)
		return (false);
	if (p6.get() != PROTOCOL__ICMP)
		return (false);
	if (p7.get() != PROTOCOL__ICMPV6)
		return (false);
	if (p8.get() != PROTOCOL__HTTP)
		return (false);
	if (p9.get() != PROTOCOL__FTP)
		return (false);
	if (p10.get() != PROTOCOL__SCTP)
		return (false);
	if (p11.get() != PROTOCOL__DCCP)
		return (false);
	if (p12.get() != PROTOCOL__NULL)
		return (false);

	return (true);
}

bool Protocol::test_get_char()
{
	char protChar[PROTOCOL_STR_SIZE];

	char pc1[] = "ARP";
	char pc2[] = "TCP";
	char pc3[] = "UDP";
	char pc4[] = "IPV4";
	char pc5[] = "IPV6";
	char pc6[] = "ICMP";
	char pc7[] = "ICMPV6";
	char pc8[] = "HTTP";
	char pc9[] = "FTP";
	char pc10[] = "SCTP";
	char pc11[] = "DCCP";
	char pc12[] = "NULL";

	Protocol p1 = Protocol(PROTOCOL__ARP);
	Protocol p2 = Protocol(PROTOCOL__TCP);
	Protocol p3 = Protocol(PROTOCOL__UDP);
	Protocol p4 = Protocol(PROTOCOL__IPV4);
	Protocol p5 = Protocol(PROTOCOL__IPV6);
	Protocol p6 = Protocol(PROTOCOL__ICMP);
	Protocol p7 = Protocol(PROTOCOL__ICMPV6);
	Protocol p8 = Protocol(PROTOCOL__HTTP);
	Protocol p9 = Protocol(PROTOCOL__FTP);
	Protocol p10 = Protocol(PROTOCOL__SCTP);
	Protocol p11 = Protocol(PROTOCOL__DCCP);
	Protocol p12 = Protocol(PROTOCOL__NULL);

	Protocol ppp = Protocol(PROTOCOL__ARP);

	p1.print();

	p1.get(protChar);
	if (strcmp(protChar, pc1) != 0)
		return (false);
	p2.get(protChar);
	if (strcmp(protChar, pc2) != 0)
		return (false);
	p3.get(protChar);
	if (strcmp(protChar, pc3) != 0)
		return (false);
	p4.get(protChar);
	if (strcmp(protChar, pc4) != 0)
		return (false);
	p5.get(protChar);
	if (strcmp(protChar, pc5) != 0)
		return (false);
	p6.get(protChar);
	if (strcmp(protChar, pc6) != 0)
		return (false);
	p7.get(protChar);
	if (strcmp(protChar, pc7) != 0)
		return (false);
	p8.get(protChar);
	if (strcmp(protChar, pc8) != 0)
		return (false);
	p9.get(protChar);
	if (strcmp(protChar, pc9) != 0)
		return (false);
	p10.get(protChar);
	if (strcmp(protChar, pc10) != 0)
		return (false);
	p11.get(protChar);
	if (strcmp(protChar, pc11) != 0)
		return (false);
	p12.get(protChar);
	if (strcmp(protChar, pc12) != 0)
		return (false);

	return (true);

}

} // namespace core
} // namespace simitar
