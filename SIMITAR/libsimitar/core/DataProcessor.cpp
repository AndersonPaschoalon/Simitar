/*
 * DataProcessor.cpp
 *
 *  Created on: 14 de jun de 2016
 *      Author: apaschoalon
 */

#include "core/DataProcessor.h"

namespace simitar
{
namespace core
{
using namespace simitar::utils;
using namespace simitar::statistics;

DataProcessor::DataProcessor()
{
	//m_time_scale = seconds;
	this->m_time_scale = 1.0;
	this->m_min_on_time = 0.1;
	this->m_session_cut_time = 30.0;
	this->informationCriterionParam = "aic";
	this->m_fitter.configure(this->m_time_scale, 30, this->informationCriterionParam);
}

DataProcessor::DataProcessor(time_scale timeScale, time_sec minOnTime,
		time_sec sessionCutTime, uint minNumberOfPackets,
		const std::string& criterion)
{
	if (timeScale == milliseconds)
		this->m_time_scale = 1000.0;
	else
		this->m_time_scale = 1.0;

	if (criterion == "aic")
		this->informationCriterionParam = "aic";
	else if (criterion == "bic")
		this->informationCriterionParam = "bic";
	else
	{
		cerr << "\nInvalid criterion or no criterion selected: " << criterion
				<< endl << "Selecting default criterion: AIC\n";
		this->informationCriterionParam = "aic";
	}
	this->m_min_on_time = this->m_time_scale * minOnTime;
	this->m_session_cut_time = this->m_time_scale * sessionCutTime;
	this->m_fitter.configure(this->m_time_scale, minNumberOfPackets,
			this->informationCriterionParam);
}

DataProcessor::~DataProcessor()
{
//nothing to do at all
}

void DataProcessor::getConfiguration(time_scale timeScale, string& timeScaleStr,
		time_sec& minOnTime, time_sec& sessionCutTime, string& criterion)
{

	if (int(this->m_time_scale) == 1000)
	{
		timeScaleStr = "miliseconds";
		timeScale = milliseconds;
	}
	else if (int(this->m_time_scale) == 1)
	{
		timeScaleStr = "seconds";
		timeScale = seconds;
	}
	else
	{
		cerr << "Some problem ocurred getting the time scalle\n"
				<< "m_timeScale=" << this->m_time_scale
				<< ", but it should be 1 or 1000" << endl;
		timeScaleStr = "seconds";
		timeScale = seconds;
	}
	minOnTime = this->m_min_on_time;
	sessionCutTime = this->m_session_cut_time;
	criterion = this->informationCriterionParam;
}

int DataProcessor::calculate_v2(const string& experimentName,
		TraceDbManager* dbManager, NetworkTrace* netTrace)
{
	///iterator variables
	uint fcounter = 0;
	uint nflows = dbManager->getNumberOfFlows(experimentName);
	///protocol variables
	string flowStrData = "";
	int flowIntData = 0;
	time_sec startDalay = 0;		//time of the fist packet of the flow
	time_sec flowDuration = 0;	//duration of the flow
	list<int> ttlList;
	int ttl = 0;
	///flow-level variables
	list<time_sec> relativeTime;	//time relative to the 1st packet list
	long int nbytesMode1 = 0;
	long int nbytesMode2 = 0;
	long int nKbytesMode1 = 0;		//Number of kbytes (bytes/1024) of the
	long int nKbytesMode2 = 0;
	///packetSize variables
	//list<unsigned int> pslist;
	list<uint> pslist;
	list<packet_size> psFirstMode;
	list<packet_size> psSecondMode;
	///inter-deperture time variables
	list<time_sec> arrival_list;
	list<time_sec> interArrival_list; // list of inter arrival times of a flow
	list<time_sec> interArrival_fileStack;
	time_sec idt_pivot = 0;
	time_sec idt_next = 0;
	time_sec idt_start = 0;

	for (fcounter = 0; fcounter < nflows; fcounter++)
	{
		//NetworkFlow* netFlow = NetworkFlow::make_flow("dummy");
		NetworkFlow* netFlow = flows::NetworkFlowFactory::make_flow("dummy");

		//reset temp vars
		flowStrData = "";
		flowIntData = 0;
		nbytesMode1 = 0;
		nbytesMode2 = 0;
		nKbytesMode1 = 0;
		nKbytesMode2 = 0;
		relativeTime.clear();
		pslist.clear();
		psFirstMode.clear();
		psSecondMode.clear();
		arrival_list.clear();
		interArrival_list.clear();
		interArrival_fileStack.clear();

		dbManager->getFlowPktData(experimentName, fcounter, "pktSize", pslist);
		//databaseInterface->getFlowData(experimentName, fcounter, "frame__len",
		//		pslist);

		// Evaluate packet-size and number ob kbytes for each mode
		for (list<uint>::iterator it = pslist.begin(); it != pslist.end(); it++)
		{
			if (*it <= PACKET_SIZE_MODE_CUT_VALUE)
			{
				psFirstMode.push_back(packet_size(*it));
				nbytesMode1 += *it;
			}
			else
			{
				psSecondMode.push_back(packet_size(*it));
				nbytesMode2 += *it;
			}
		}
		nKbytesMode1 = nbytesMode1 / 1024;
		nKbytesMode2 = nbytesMode2 / 1024;

		// load time-relative data. The time values are relative to the begin of
		// the experiment
		dbManager->getFlowPktData(experimentName, fcounter, "arrivalTime",
				relativeTime);
		//databaseInterface->getFlowData(experimentName, fcounter,
		//		"frame__time_relative", relativeTime);

		scalar_product(relativeTime, this->m_time_scale);

		// Evaluate interarriaval  times
		for (list<time_sec>::iterator it = relativeTime.begin();
				it != relativeTime.end(); it++)
		{
			if (it == relativeTime.begin())
			{
				idt_pivot = *it;
				idt_start = idt_pivot;
			}
			else
			{
				idt_next = *it;
				interArrival_list.push_back(idt_next - idt_pivot);
				arrival_list.push_back(idt_next - idt_start);
				idt_pivot = idt_next;
			}
		}

		// Separate file inter packet times
		for (list<time_sec>::iterator it = interArrival_list.begin();
				it != interArrival_list.end(); it++)
		{
			if (*it < this->m_session_cut_time)
			{
				interArrival_fileStack.push_back(*it);
			}
		}

		////////////////////////////////////////////////////////////////////////
		/// Flow-level Options
		////////////////////////////////////////////////////////////////////////
		startDalay = relativeTime.front();
		netFlow->setFlowStartDelay(startDalay);

		flowDuration = relativeTime.back() - relativeTime.front();
		netFlow->setFlowDuration(flowDuration);

		/// DS byte configuration -- now it is just set to zero
		netFlow->setFlowDsByte(0);

		/// set npackes and nkbytes
		netFlow->setNumberOfKbytes(nKbytesMode1 + nKbytesMode2);
		netFlow->setNumberOfPackets(pslist.size());

		////////////////////////////////////////////////////////////////////////
		/// Protocols Options
		////////////////////////////////////////////////////////////////////////

		/// L2 protocols
		netFlow->setLinkProtocol(PROTOCOL__ETHERNET);
		//TODO mac src/dst
		netFlow->setMacAddr("no-mac-src", "no-mac-dst");

		/// L3 protocols
		/// reference :
		/// http://www.iana.org/assignments/ieee-802-numbers/ieee-802-numbers.xhtml

		//databaseInterface->getFlowData(experimentName, fcounter, "eth__type",
		//		&flowIntData);
		dbManager->getFlowData(experimentName, fcounter, "protocolNetwork",
				flowIntData);

		if (flowIntData == IPV4_CODE)
		{ /// IPv4
			netFlow->setNetworkProtocol(PROTOCOL__IPV4);
		}
		else if (flowIntData == (ARP_CODE || ARP_CODE_REV))
		{ /// ARP, Frame Relay ARP
			netFlow->setNetworkProtocol(PROTOCOL__ARP);
		}
		else if (flowIntData == IPV6_CODE)
		{ /// IPv6
			netFlow->setNetworkProtocol(PROTOCOL__ICMPV6);
		}
		else
		{ /// default IPv4
			netFlow->setNetworkProtocol(PROTOCOL__IPV4);
		}

		dbManager->getFlowData(experimentName, fcounter, "netSrc", flowStrData);
		netFlow->setNetworkSrcAddr(flowStrData);

		dbManager->getFlowData(experimentName, fcounter, "netDst", flowStrData);
		netFlow->setNetworkDstAddr(flowStrData);

		/// set ttl as the most frequent
		dbManager->getFlowPktData(experimentName, fcounter, "ttl", ttlList);
		ttl = mode(&ttlList);

		netFlow->setNetworkTtl(ttl);

		/// L4 Protocols
		/// reference: https://en.wikipedia.org/wiki/List_of_IP_protocol_numbers

		dbManager->getFlowData(experimentName, fcounter, "protocolTransport",
				flowIntData);
		if (flowIntData == ICMP_CODE)
		{
			netFlow->setTransportProtocol(PROTOCOL__ICMP);
		}
		else if (flowIntData == TCP_CODE)
		{
			netFlow->setTransportProtocol(PROTOCOL__TCP);
		}
		else if (flowIntData == UDP_CODE)
		{
			netFlow->setTransportProtocol(PROTOCOL__UDP);
		}
		else if (flowIntData == DCCP_CODE)
		{
			netFlow->setTransportDstPort(PROTOCOL__DCCP);
		}
		else if (flowIntData == GRE_CODE)
		{
			netFlow->setTransportProtocol(PROTOCOL__GRE);
		}
		else if (flowIntData == ICMPV6_CODE)
		{
			netFlow->setTransportProtocol(PROTOCOL__ICMPV6);
		}
		else if (flowIntData == SCTP_CODE)
		{
			netFlow->setTransportProtocol(PROTOCOL__SCTP);
		}
		else
		{
			netFlow->setTransportProtocol(PROTOCOL__NULL);
		}

		dbManager->getFlowData(experimentName, fcounter, "portSrc",
				flowIntData);
		netFlow->setTransportSrcPort(flowIntData);
		dbManager->getFlowData(experimentName, fcounter, "portDst",
				flowIntData);
		netFlow->setTransportDstPort(flowIntData);

		/// Application protocol
		/// reference :
		/// https://en.wikipedia.org/wiki/List_of_TCP_and_UDP_port_numbers
		netFlow->setApplicationProtocol(
				this->aplicationProtocol(netFlow->getTransportProtocol(),
						netFlow->getTransportSrcPort(),
						netFlow->getTransportDstPort()));

		////////////////////////////////////////////////////////////////////////
		/// Packet-level Options
		////////////////////////////////////////////////////////////////////////

		netFlow->setInterDepertureTimeModels(
				this->m_fitter.fitModelsInterArrival(interArrival_fileStack,
						this->informationCriterionParam));

		//Session Times
		vector<time_sec>* onTimes = new vector<time_sec>;
		vector<time_sec>* offTimes = new vector<time_sec>;
		vector<unsigned int>* pktCounter = new vector<unsigned int>;
		vector<unsigned int>* fileSize = new vector<unsigned int>;
		//calcOnOff(interArrival_list, 7, 0.1, onTimes, offTimes);

		this->calcOnOff(interArrival_list, pslist, this->m_session_cut_time, this->m_min_on_time,
				onTimes, offTimes, pktCounter, fileSize);

		//netFlow->setInterSessionTimesOnOff(onTimes, offTimes);
		//netFlow->setSessionTimesOnOff(onTimes, offTimes);
		netFlow->setSessionTimesOnOff(onTimes, offTimes, pktCounter, fileSize);

		/// Packet size data
		netFlow->setPacketSizeModel(this->m_fitter.fitModelsPsSize(psFirstMode),
				this->m_fitter.fitModelsPsSize(psSecondMode), nKbytesMode1, nKbytesMode2,
				psFirstMode.size(), psSecondMode.size());

		netFlow->setFlowId(fcounter);

		////////////////////////////////////////////////////////////////////////
		/// Push-back the flow to Trace Flow-list
		////////////////////////////////////////////////////////////////////////
		netTrace->pushback_Netflow(netFlow);

	}

	return (0);
}

int DataProcessor::calculate(const string& experimentName,
		DatabaseInterface* databaseInterface, NetworkTrace* netTrace)
{

	///iterator variables
	long int fcounter = 0;
	long int nflows = 0;
	databaseInterface->getNumberOfFlows(experimentName, &nflows);

	///protocol variables
	string flowStrData = "";
	long int flowIntData = 0;
	time_sec startDalay = 0;		//time of the fist packet of the flow
	time_sec flowDuration = 0;	//duration of the flow
	list<long int> ttlList;
	int ttl = 0;

	///flow-level variables
	list<time_sec> relativeTime;	//time relative to the 1st packet list
	long int nbytesMode1 = 0;
	long int nbytesMode2 = 0;
	long int nKbytesMode1 = 0;		//Number of kbytes (bytes/1024) of the
	long int nKbytesMode2 = 0;

	///packetSize variables
	list<unsigned int> pslist;
	list<packet_size> psFirstMode;
	list<packet_size> psSecondMode;

	///inter-deperture time variables
	list<time_sec> arrival_list;
	list<time_sec> interArrival_list; // list of inter arrival times of a flow
	list<time_sec> interArrival_fileStack;

	time_sec idt_pivot = 0;
	time_sec idt_next = 0;
	time_sec idt_start = 0;

	for (fcounter = 0; fcounter < nflows; fcounter++)
	{
		cout << ".";
		///new network flow
		//NetworkFlow* netFlow = NetworkFlow::make_flow("dummy");
		NetworkFlow* netFlow = flows::NetworkFlowFactory::make_flow("dummy");

		//TODO checar valor retornado de databaseInterface

		//reset temp vars
		flowStrData = "";
		flowIntData = 0;
		nbytesMode1 = 0;
		nbytesMode2 = 0;
		nKbytesMode1 = 0;
		nKbytesMode2 = 0;
		relativeTime.clear();
		pslist.clear();
		psFirstMode.clear();
		psSecondMode.clear();
		arrival_list.clear();
		interArrival_list.clear();
		interArrival_fileStack.clear();

		//load packet-size data
		databaseInterface->getFlowData(experimentName, fcounter, "frame__len",
				pslist);

		// Evaluate packet-size and number ob kbytes for each mode
		for (list<unsigned int>::iterator it = pslist.begin();
				it != pslist.end(); it++)
		{
			if (*it <= PACKET_SIZE_MODE_CUT_VALUE)
			{
				psFirstMode.push_back(packet_size(*it));
				nbytesMode1 += *it;
			}
			else
			{
				psSecondMode.push_back(packet_size(*it));
				nbytesMode2 += *it;
			}
		}
		nKbytesMode1 = nbytesMode1 / 1024;
		nKbytesMode2 = nbytesMode2 / 1024;

		// load time-relative data. The time values are relative to the begin of
		// the experiment
		databaseInterface->getFlowData(experimentName, fcounter,
				"frame__time_relative", relativeTime);
		scalar_product(relativeTime, this->m_time_scale);

		// Evaluate interarriaval  times
		for (list<time_sec>::iterator it = relativeTime.begin();
				it != relativeTime.end(); it++)
		{
			if (it == relativeTime.begin())
			{
				idt_pivot = *it;
				idt_start = idt_pivot;
			}
			else
			{
				idt_next = *it;
				interArrival_list.push_back(idt_next - idt_pivot);
				arrival_list.push_back(idt_next - idt_start);
				idt_pivot = idt_next;
			}
		}

		// Separate file inter packet times
		for (list<time_sec>::iterator it = interArrival_list.begin();
				it != interArrival_list.end(); it++)
		{
			if (*it < this->m_session_cut_time)
			{
				interArrival_fileStack.push_back(*it);
			}
		}

		////////////////////////////////////////////////////////////////////////
		/// Flow-level Options
		////////////////////////////////////////////////////////////////////////
		startDalay = relativeTime.front();
		netFlow->setFlowStartDelay(startDalay);

		flowDuration = relativeTime.back() - relativeTime.front();
		netFlow->setFlowDuration(flowDuration);

		/// DS byte configuration -- now it is just set to zero
		netFlow->setFlowDsByte(0);

		/// set npackes and nkbytes
		netFlow->setNumberOfKbytes(nKbytesMode1 + nKbytesMode2);
		netFlow->setNumberOfPackets(pslist.size());

		////////////////////////////////////////////////////////////////////////
		/// Protocols Options
		////////////////////////////////////////////////////////////////////////

		/// L2 protocols
		netFlow->setLinkProtocol(PROTOCOL__ETHERNET);
		//TODO mac src/dst
		netFlow->setMacAddr("no-mac-src", "no-mac-dst");

		/// L3 protocols
		/// reference :
		/// http://www.iana.org/assignments/ieee-802-numbers/ieee-802-numbers.xhtml

		databaseInterface->getFlowData(experimentName, fcounter, "eth__type",
				&flowIntData);
		if (flowIntData == IPV4_CODE)
		{ /// IPv4
			netFlow->setNetworkProtocol(PROTOCOL__IPV4);
			databaseInterface->getFlowData(experimentName, fcounter, "ip__src",
					&flowStrData);
			netFlow->setNetworkSrcAddr(flowStrData);

			databaseInterface->getFlowData(experimentName, fcounter, "ip__dst",
					&flowStrData);

			netFlow->setNetworkDstAddr(flowStrData);
		}
		else if (flowIntData == (ARP_CODE || ARP_CODE_REV))
		{ /// ARP, Frame Relay ARP
			netFlow->setNetworkProtocol(PROTOCOL__ARP);
			databaseInterface->getFlowData(experimentName, fcounter, "ip__src",
					&flowStrData);
			netFlow->setNetworkSrcAddr(flowStrData);
			databaseInterface->getFlowData(experimentName, fcounter, "ip__dst",
					&flowStrData);
			netFlow->setNetworkDstAddr(flowStrData);
		}
		else if (flowIntData == IPV6_CODE)
		{ /// IPv6
			netFlow->setNetworkProtocol(PROTOCOL__ICMPV6);
			databaseInterface->getFlowData(experimentName, fcounter,
					"ipv6__addr", &flowStrData);
			netFlow->setNetworkSrcAddr(flowStrData);
			databaseInterface->getFlowData(experimentName, fcounter,
					"ipv6__dst", &flowStrData);
			netFlow->setNetworkDstAddr(flowStrData);
		}
		else
		{ /// default IPv4
			netFlow->setNetworkProtocol(PROTOCOL__IPV4);
			databaseInterface->getFlowData(experimentName, fcounter, "ip__src",
					&flowStrData);
			netFlow->setNetworkSrcAddr(flowStrData);

			databaseInterface->getFlowData(experimentName, fcounter, "ip__dst",
					&flowStrData);

			netFlow->setNetworkDstAddr(flowStrData);
		}

		/// set ttl as the most frequent
		databaseInterface->getFlowData(experimentName, fcounter, "ip__ttl",
				ttlList);
		ttl = mode(&ttlList);
		netFlow->setNetworkTtl(ttl);

		/// L4 Protocols
		/// reference: https://en.wikipedia.org/wiki/List_of_IP_protocol_numbers

		databaseInterface->getFlowData(experimentName, fcounter, "ip__proto",
				&flowIntData);
		if (flowIntData == ICMP_CODE)
		{
			netFlow->setTransportProtocol(PROTOCOL__ICMP);
		}
		else if (flowIntData == TCP_CODE)
		{
			netFlow->setTransportProtocol(PROTOCOL__TCP);
			databaseInterface->getFlowData(experimentName, fcounter,
					"tcp__dstport", &flowIntData);
			netFlow->setTransportSrcPort(flowIntData);
			databaseInterface->getFlowData(experimentName, fcounter,
					"tcp__srcport", &flowIntData);
			netFlow->setTransportDstPort(flowIntData);
		}
		else if (flowIntData == UDP_CODE)
		{
			netFlow->setTransportProtocol(PROTOCOL__UDP);
			databaseInterface->getFlowData(experimentName, fcounter,
					"udp__dstport", &flowIntData);
			netFlow->setTransportSrcPort(flowIntData);
			databaseInterface->getFlowData(experimentName, fcounter,
					"udp__srcport", &flowIntData);
			netFlow->setTransportDstPort(flowIntData);
		}
		else if (flowIntData == DCCP_CODE)
		{
			netFlow->setTransportDstPort(PROTOCOL__DCCP);
			databaseInterface->getFlowData(experimentName, fcounter,
					"dccp__dstport", &flowIntData);
			netFlow->setTransportSrcPort(flowIntData);
			databaseInterface->getFlowData(experimentName, fcounter,
					"dccp__srcport", &flowIntData);
			netFlow->setTransportDstPort(flowIntData);
		}
		else if (flowIntData == GRE_CODE)
		{
			netFlow->setTransportProtocol(PROTOCOL__GRE);
		}
		else if (flowIntData == ICMPV6_CODE)
		{
			netFlow->setTransportProtocol(PROTOCOL__ICMPV6);
		}
		else if (flowIntData == SCTP_CODE)
		{
			netFlow->setTransportProtocol(PROTOCOL__SCTP);
			databaseInterface->getFlowData(experimentName, fcounter,
					"sctp__dstport", &flowIntData);
			netFlow->setTransportSrcPort(flowIntData);
			databaseInterface->getFlowData(experimentName, fcounter,
					"sctp__srcport", &flowIntData);
			netFlow->setTransportDstPort(flowIntData);
		}
		else
		{
			netFlow->setTransportProtocol(PROTOCOL__NULL);
		}

		/// Application protocol
		/// reference :
		/// https://en.wikipedia.org/wiki/List_of_TCP_and_UDP_port_numbers
		netFlow->setApplicationProtocol(
				this->aplicationProtocol(netFlow->getTransportProtocol(),
						netFlow->getTransportSrcPort(),
						netFlow->getTransportDstPort()));

		////////////////////////////////////////////////////////////////////////
		/// Packet-level Options
		////////////////////////////////////////////////////////////////////////

		/// Inter-packet times
		netFlow->setInterDepertureTimeModels(
				this->m_fitter.fitModelsInterArrival(interArrival_fileStack,
						this->informationCriterionParam));

		//Session Times
		vector<time_sec>* onTimes = new vector<time_sec>;
		vector<time_sec>* offTimes = new vector<time_sec>;
		vector<unsigned int>* pktCounter = new vector<unsigned int>;
		vector<unsigned int>* fileSize = new vector<unsigned int>;
		//calcOnOff(interArrival_list, 7, 0.1, onTimes, offTimes);

		this->calcOnOff(interArrival_list, pslist, this->m_session_cut_time, this->m_min_on_time,
				onTimes, offTimes, pktCounter, fileSize);

		netFlow->setSessionTimesOnOff(onTimes, offTimes, pktCounter, fileSize);

		/// Packet size data
		netFlow->setPacketSizeModel(this->m_fitter.fitModelsPsSize(psFirstMode),
				this->m_fitter.fitModelsPsSize(psSecondMode), nKbytesMode1, nKbytesMode2,
				psFirstMode.size(), psSecondMode.size());

		netFlow->setFlowId(fcounter);

		////////////////////////////////////////////////////////////////////////
		/// Push-back the flow to Trace Flow-list
		////////////////////////////////////////////////////////////////////////
		netTrace->pushback_Netflow(netFlow);

	}

	cout << " done" << std::endl;
	return (0);
}

protocol DataProcessor::aplicationProtocol(protocol transportProtocol,
		port_number srcPort, port_number dstPort)
{

	if ((transportProtocol == PROTOCOL__TCP)
			&& ((srcPort == 443) || (dstPort == 443)))
	{
		//cout << "https" << endl;
		return (PROTOCOL__HTTPS);
	}

	if ((transportProtocol == PROTOCOL__TCP)
			&& ((srcPort == 20) || (dstPort == 20) || (srcPort == 21)
					|| (dstPort == 21)))
	{
		//cout << "ftp" << endl;
		return (PROTOCOL__FTP);
	}

	if ((transportProtocol == PROTOCOL__TCP)
			&& ((srcPort == 80) || (dstPort == 80)))
	{
		//cout << "http" << endl;
		return (PROTOCOL__HTTP);
	}

	if ((transportProtocol == PROTOCOL__TCP)
			&& ((srcPort == 179) || (dstPort == 179)))
	{
		//cout << "bgp" << endl;
		return (PROTOCOL__BGP);
	}

	if ((transportProtocol == PROTOCOL__UDP)
			&& ((srcPort == 67) || (dstPort == 67) || (srcPort == 68)
					|| (dstPort == 68)))
	{
		//cout << "dhcp" << endl;
		return (PROTOCOL__DHCP);
	}

	if (((transportProtocol == PROTOCOL__TCP)
			|| (transportProtocol == PROTOCOL__UDP))
			&& ((srcPort == 161) || (dstPort == 161)))
	{
		//cout << "snmp" << endl;
		return (PROTOCOL__SNMP);
	}

	if (((transportProtocol == PROTOCOL__TCP)
			|| (transportProtocol == PROTOCOL__UDP))
			&& ((srcPort == 53) || (dstPort == 53)))
	{
		//cout << "dns" << endl;
		return (PROTOCOL__DNS);
	}

	if (((transportProtocol == PROTOCOL__TCP)
			|| (transportProtocol == PROTOCOL__UDP))
			&& ((srcPort == 22) || (dstPort == 22)))
	{
		//cout << "ssh" << endl;
		return (PROTOCOL__SSH);
	}

	if (((transportProtocol == PROTOCOL__TCP)
			|| (transportProtocol == PROTOCOL__UDP))
			&& ((srcPort == 23) || (dstPort == 23)))
	{
		//cout << "telnet" << endl;
		return (PROTOCOL__Telnet);
	}

	if (((transportProtocol == PROTOCOL__TCP)
			|| (transportProtocol == PROTOCOL__UDP))
			&& ((srcPort == 49) || (dstPort == 49)))
	{
		//cout << "cacacs" << endl;
		return (PROTOCOL__TACACS);
	}

	return (PROTOCOL__NULL);

}

void DataProcessor::printTestResult(string testName, bool result)
{
	string outRes;
	if (result == true)
		outRes = "ok";
	else
		outRes = "failed";

	cout << testName << ":\t\t" << outRes << endl;
}

bool DataProcessor::compareMat(mat& mat1, mat& mat2)
{
	int mat1_nc = mat1.n_cols;
	int mat1_nr = mat1.n_rows;
	int mat2_nc = mat2.n_cols;
	int mat2_nr = mat2.n_rows;

	if ((mat1_nc != mat2_nc) || (mat1_nr != mat2_nr))
	{
		cout << "mat1.n_cols and mat2.n_cols dont match. " << mat1_nc << ":"
				<< mat2_nc << " " << mat1_nr << ":" << mat2_nr << endl;
		return (false);
	}
	for (int i = 0; i < mat1_nr; i++)
	{
		for (int j = 0; j < mat1_nc; j++)
		{
			if (RegressionTests::compareDouble(mat1(i, j), mat2(i, j), 1e-5))
			{
				//cout << " mat1(" << i << ", " << j << " ) = " << mat1(i,j);
				//cout << " mat2(" << i << ", " << j << " ) = " << mat2(i,j);
				return (false);
			}
		}
	}

	return (true);
}

void DataProcessor::save_data_on_file(const string& fileName, const mat& vet1,
		const mat& vet2)
{
	string file_out = fileName + ".txt";
	int m = vet1.size();

	ofstream writeOnFile(file_out, ios::out);
	if (!writeOnFile)
	{
		cerr << "file could not be oppeded" << endl;
		exit(1);
	}

	for (int i = 0; i < m; i++)
	{
		writeOnFile << vet1(i) << " " << vet2(i) << endl;
	}

}

void DataProcessor::save_data_on_file(const string& fileName,
		list<double>& theList)
{
	string file_out = fileName + ".txt";
//int m = theList.size();

	ofstream writeOnFile(file_out, ios::out);
	if (!writeOnFile)
	{
		cerr << "file could not be oppeded" << endl;
		exit(1);
	}

	for (list<double>::iterator it = theList.begin(); it != theList.end(); it++)
	{
		//list<T>::iterator it = randInt_list1.begin();
		writeOnFile << *it << " \n";
	}
}

bool DataProcessor::test_Mode()
{

	int randint1[] =
	{ 1, 8, 1, 13, 9, 2, 1, 15, 4, 3, 10, 4, 13, 2, 14, 7, 7 };
	int randint1_mode = 1;
	list<int> l_randint1;
	vectorC_to_list(&l_randint1, randint1, 17);

	int randint2[] =
	{ 5, 3, 6, 8, 14, 9, 11, 9, 11, 15, 8, 7, 12, 13, 14 };
	int randint2_mode = 8;
	list<int> l_randint2;
	vectorC_to_list(&l_randint2, randint2, 15);

	int randint3[] =
	{ 9, 10, 6, 3, 13, 13, 14, 7, 7, 1, 5, 1, 8, 5, 9, 2, 3, 4, 5, 6, 6, 6 };
	int randint3_mode = 6;
	list<int> l_randint3;
	vectorC_to_list(&l_randint3, randint3, 22);

	int randint4[] =
	{ 2, 1 };
	int randint4_mode = 1;
	list<int> l_randint4;
	vectorC_to_list(&l_randint4, randint4, 2);

	int randint5[] =
	{ 1, 1, 1, 1, 1, 2, 2, 2, 2, 2 };
	int randint5_mode = 1;
	list<int> l_randint5;
	vectorC_to_list(&l_randint5, randint5, 10);

	if (mode(&l_randint1) != randint1_mode)
		return (false);
	if (mode(&l_randint2) != randint2_mode)
		return (false);
	if (mode(&l_randint3) != randint3_mode)
		return (false);
	if (mode(&l_randint4) != randint4_mode)
		return (false);
	if (mode(&l_randint5) != randint5_mode)
		return (false);

	return (true);
}

bool DataProcessor::test_QuickSort()
{
	int randIntA[] =
	{ 1, 2, 3, 4, 5, 6, 7, 8, 9, 1, 2, 3, 4, 5, 6, 7, 8, 9 };
	int randIntA_size = 18;
	int randIntA_sorted[] =
	{ 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9 };
	int randIntB[] =
	{ 9, 2, 3, 3, 12, 15, 8, 14, 2, 7, 4, 6, 10, 2, 12 };
	int randIntB_size = 15;
	int randIntB_sorted[] =
	{ 2, 2, 2, 3, 3, 4, 6, 7, 8, 9, 10, 12, 12, 14, 15 };
	double randDoubleA[] =
	{ 0.20872, 12.25501, 5.88210, 2.77962, 8.74916, 2.97454, 4.39641, 12.19733,
			4.66014, 4.52477, 5.19375, 12.11314, 13.35458, 11.56941, 6.59435 };
	int randDoubleA_size = 15;
	double randDoubleA_sorted[] =
	{ 0.20872, 2.77962, 2.97454, 4.39641, 4.52477, 4.66014, 5.19375, 5.88210,
			6.59435, 8.74916, 11.56941, 12.11314, 12.19733, 12.25501, 13.35458 };

	quickSort(randIntA, 0, randIntA_size - 1);

	if (isEqual(randIntA, randIntA_sorted, randIntA_size) == false)
	{
		return (false);
	}

	quickSort(randIntB, 0, randIntB_size - 1);
	if (isEqual(randIntB, randIntB_sorted, randIntB_size) == false)
	{
		return (false);
	}

	quickSort(randDoubleA, 0, randDoubleA_size - 1);
	if (isEqual(randDoubleA, randDoubleA_sorted, randDoubleA_size) == false)
	{
		return (false);
	}

	return (true);

}

bool DataProcessor::test_list_tocvector()
{
	list<int> randInt_list1 =
	{ 9, 2, 3, 3, 12, 15, 8, 14, 2, 7, 4, 6, 10, 2, 12 };
	list<double> randInt_list2 =
	{ 2.2, 2.111, 3.16, 6.66, 13, 2.61 };
	list<int> randInt_list3 =
	{ 1, 2, 3, 4, 5, 6, 6, 5, 4, 3, 2, 1 };

	int* cvet1 = NULL;
	double* cvet2 = NULL;
	int* cvet3 = NULL;

	cvet1 = list_to_cvector(&randInt_list1);
	cvet2 = list_to_cvector(&randInt_list2);
	cvet3 = list_to_cvector(&randInt_list3);

	int i = 0;
	for (list<int>::iterator it = randInt_list1.begin();
			it != randInt_list1.end(); it++)
	{
		if (cvet1[i] != *it)
		{
			return (false);
		}
		//cout << *it << " ";
		i++;
	}
	i = 0;
	for (list<double>::iterator it = randInt_list2.begin();
			it != randInt_list2.end(); it++)
	{
		if (cvet2[i] != *it)
		{
			return (false);
		}
		//cout << *it << " ";
		i++;
	}
	i = 0;
	for (list<int>::iterator it = randInt_list3.begin();
			it != randInt_list3.end(); it++)
	{
		if (cvet3[i] != *it)
		{
			return (false);
		}
		//cout << *it << " ";
		i++;
	}

	delete_cvector(cvet1);
	delete_cvector(cvet2);
	delete_cvector(cvet3);

	return (true);
}

void DataProcessor::regression_tests()
{
	RegressionTests rt = RegressionTests();
	rt.printHeader("class DataProcessor");
	rt.printTestResult("QuickSort", this->test_QuickSort());
	rt.printTestResult("List Mode", this->test_Mode());
	rt.printTestResult("ListToVector", this->test_list_tocvector());


	rt.printTestResult("calcOnOff times", this->test_calcOnOff());
	rt.printTestResult("calcOnOff2 times", this->test_calcOnOff2());
//rt.wait_int();

}

//void DataProcessor::calcOnOff(list<time_sec>& deltaVet, const time_sec cut_time,
//		const time_sec min_on_time, list<time_sec>* onTimes,
//		list<time_sec>* offTimes)
/*
 void DataProcessor::calcOnOff(list<time_sec>& deltaVet, const time_sec cut_time,
 const time_sec min_on_time, vector<time_sec>* onTimes,
 vector<time_sec>* offTimes)
 {
 // log
 MESSER_LOG_INIT(ERROR);
 MESSER_DEBUG("<%s, %s>");

 // data structures
 unsigned int m = deltaVet.size();
 list<time_sec> arrivalVet;
 cumulativeDistribution(deltaVet, &arrivalVet);
 time_sec* arrival_time = list_to_cvector(&arrivalVet);
 time_sec* delta_time = list_to_cvector(&deltaVet);
 list<time_sec> onOff;

 // vars inity
 time_sec timebuffer = 0;
 unsigned int last_off = 0;
 unsigned int i = 0;
 unsigned int j = 0;

 if (m == 0)
 {
 onOff.push_back(min_on_time);
 }
 else
 {

 for (i = 0; i < m; i++)
 {
 if ((delta_time[i] > cut_time) || (i == (m - 1)))
 {

 if (i == 0) // the first times is off
 {
 j++;
 onOff.push_back(min_on_time);
 j++;
 onOff.push_back(delta_time[i]);
 last_off = i;
 MESSER_DEBUG("the first times is off @ <%s, %s>");
 }
 else if (i == (m - 1))
 {
 if (last_off == m) //last is session-off
 {
 j++;
 onOff.push_back(min_on_time);
 }
 else // base last case
 {
 j++;
 onOff.push_back(
 arrival_time[i] - arrival_time[last_off]);
 }
 }
 else
 {
 if (j == 0) // base first case
 {
 j++;
 onOff.push_back(arrival_time[i - 1]);
 j++;
 onOff.push_back(delta_time[i]);
 last_off = i;
 }
 else // base case
 {
 j++;
 timebuffer = arrival_time[i - 1]
 - arrival_time[last_off];
 if (timebuffer < min_on_time)
 {
 onOff.push_back(min_on_time);
 }
 else
 {
 onOff.push_back(timebuffer);
 }
 j++;
 onOff.push_back(delta_time[i]);
 last_off = i;
 }

 }

 }
 }
 }

 MESSER_DEBUG("onOff.size() = %d @<%s, %s>", onOff.size());
 m = onOff.size();
 if (m == 0)
 {
 cerr << "Somenthing went wrong, onOff.size() is zero.";
 MESSER_FATAL("Somenthing went wrong, onOff.size() is zero. @ <%s, %s>");
 }

 i = 0;
 for (list<time_sec>::iterator it = onOff.begin(); it != onOff.end(); it++)
 {
 i++;
 if ((i % 2) == 1)
 {
 onTimes->push_back(*it);
 }
 else
 {
 offTimes->push_back(*it);
 }
 }

 MESSER_DEBUG("onTimes->size() = %d @<%s, %s>", onTimes->size());
 MESSER_DEBUG("offTimes->size() = %d @<%s, %s>", offTimes->size());
 delete_cvector(arrival_time);
 delete_cvector(delta_time);
 }
 */

void DataProcessor::calcOnOff(list<time_sec>& deltaVet, const time_sec cut_time,
		const time_sec min_on_time, vector<time_sec>* onTimes,
		vector<time_sec>* offTimes)
{
// log
//MESSER_LOG_INIT(ERROR);
//MESSER_DEBUG("<%s, %s>");

// data structures
	unsigned int m = deltaVet.size();
	list<time_sec> arrivalVet;
	cumulativeDistribution(deltaVet, &arrivalVet);
	time_sec* arrival_time = list_to_cvector(&arrivalVet);
	time_sec* delta_time = list_to_cvector(&deltaVet);
	list<time_sec> onOff;

// vars inity
	time_sec timebuffer = 0;
	unsigned int last_off = 0;
	unsigned int i = 0;
	unsigned int j = 0;

	if (m == 0)
	{
		onOff.push_back(min_on_time);
	}
	else
	{
		for (i = 0; i < m; i++)
		{
			if (delta_time[i] > cut_time)
			{
				if (i == 0) // the first times is off
				{
					j++;
					onOff.push_back(min_on_time);
					j++;
					onOff.push_back(delta_time[i]);
					last_off = i;
					//MESSER_DEBUG("the first times is off @ <%s, %s>");
				}
				else
				{
					if (j == 0) // base first case
					{
						j++;
						onOff.push_back(arrival_time[i - 1]);
						j++;
						onOff.push_back(delta_time[i]);
						last_off = i;
					}
					else // base case
					{
						j++;
						timebuffer = arrival_time[i - 1]
								- arrival_time[last_off];
						if (timebuffer < min_on_time)
						{
							onOff.push_back(min_on_time);
						}
						else
						{
							onOff.push_back(timebuffer);
						}
						j++;
						onOff.push_back(delta_time[i]);
						last_off = i;
					}

				}

			}
		}

		if (last_off == (m - 1)) //last is session-off
		{
			j++;
			onOff.push_back(min_on_time);
		}
		else // base last case
		{
			j++;
			if (last_off != 0)
			{
				onOff.push_back(arrival_time[m - 1] - arrival_time[last_off]);
			}
			else
			{
				onOff.push_back(arrival_time[m - 1]);
			}

		}

	}

//DEBUG
//RegressionTests rt;
//rt.wait_int();

//MESSER_DEBUG("onOff.size() = %d @<%s, %s>", onOff.size());
	m = onOff.size();
	if (m == 0)
	{
		cerr << "Somenthing went wrong, onOff.size() is zero.";
		//MESSER_FATAL("Somenthing went wrong, onOff.size() is zero. @ <%s, %s>");
	}

	i = 0;
	for (list<time_sec>::iterator it = onOff.begin(); it != onOff.end(); it++)
	{
		i++;
		if ((i % 2) == 1)
		{
			onTimes->push_back(*it);
		}
		else
		{
			offTimes->push_back(*it);
		}
	}

//MESSER_DEBUG("onTimes->size() = %d @<%s, %s>", onTimes->size());
//MESSER_DEBUG("offTimes->size() = %d @<%s, %s>", offTimes->size());
	delete_cvector(arrival_time);
	delete_cvector(delta_time);
}

void DataProcessor::setSessionOnOffTimes(list<time_sec>& interArrivalTimes)
{

}

void DataProcessor::calcOnOff(list<time_sec>& deltaVet,
		list<packet_size>& psList, const time_sec cut_time,
		const time_sec min_on_time, vector<time_sec>* onTimes,
		vector<time_sec>* offTimes, vector<unsigned int>* pktCounter,
		vector<double>* fileSize)
{
// log
//MESSER_LOG_INIT(ERROR);
//MESSER_DEBUG("<%s, %s>");

// data structures
	unsigned int m = deltaVet.size();
	list<time_sec> arrivalVet;
	cumulativeDistribution(deltaVet, &arrivalVet);
	time_sec* arrival_time = list_to_cvector(&arrivalVet);
	time_sec* delta_time = list_to_cvector(&deltaVet);
	list<time_sec> onOff;

// vars inity
	unsigned int pktCounterSum = 0;
	double fileSizeSum = 0;
	time_sec timebuffer = 0;
	unsigned int last_off = 0;
	unsigned int i = 0;
	unsigned int j = 0;
	list<packet_size>::iterator psList_it = psList.begin();

	if (m == 0)
	{
		pktCounterSum++;
		fileSizeSum = *psList_it;
		onOff.push_back(min_on_time);
		pktCounter->push_back(pktCounterSum);
		fileSize->push_back(fileSizeSum);
	}
	else
	{
		for (i = 0; i < m; i++)
		{
			pktCounterSum++;
			fileSizeSum = fileSizeSum + *psList_it;
			psList_it++;
			if (delta_time[i] > cut_time)
			{
				if (i == 0) // the first times is off
				{
					j++;
					onOff.push_back(min_on_time);
					j++;
					onOff.push_back(delta_time[i]);
					last_off = i;
					// packet counter and file size
					pktCounter->push_back(pktCounterSum);
					fileSize->push_back(fileSizeSum);
					pktCounterSum = 0;
					fileSizeSum = 0;
					//MESSER_DEBUG("the first times is off @ <%s, %s>");
				}
				else
				{
					if (j == 0) // base first case
					{
						j++;
						onOff.push_back(arrival_time[i - 1]);
						j++;
						onOff.push_back(delta_time[i]);
						last_off = i;
						// packet counter and file size
						pktCounter->push_back(pktCounterSum);
						fileSize->push_back(fileSizeSum);
						pktCounterSum = 0;
						fileSizeSum = 0;
					}
					else // base case
					{
						j++;
						timebuffer = arrival_time[i - 1]
								- arrival_time[last_off];
						if (timebuffer < min_on_time)
						{
							onOff.push_back(min_on_time);
						}
						else
						{
							onOff.push_back(timebuffer);
						}
						j++;
						onOff.push_back(delta_time[i]);
						last_off = i;
						// packet counter and file size
						pktCounter->push_back(pktCounterSum);
						fileSize->push_back(fileSizeSum);
						pktCounterSum = 0;
						fileSizeSum = 0;
					}

				}

			}
		}

		pktCounterSum++;
		fileSizeSum = fileSizeSum + *psList_it;
		pktCounter->push_back(pktCounterSum);
		fileSize->push_back(fileSizeSum);
		if (last_off == (m - 1)) //last is session-off
		{
			j++;
			onOff.push_back(min_on_time);
		}
		else // base last case
		{
			j++;
			if (last_off != 0)
			{
				onOff.push_back(arrival_time[m - 1] - arrival_time[last_off]);
			}
			else
			{
				onOff.push_back(arrival_time[m - 1]);
			}

		}

	}

//DEBUG
//RegressionTests rt;
//rt.wait_int();

//MESSER_DEBUG("onOff.size() = %d @<%s, %s>", onOff.size());
	m = onOff.size();
	if (m == 0)
	{
		cerr << "Somenthing went wrong, onOff.size() is zero.";
		//MESSER_FATAL("Somenthing went wrong, onOff.size() is zero. @ <%s, %s>");
	}

	i = 0;
	for (list<time_sec>::iterator it = onOff.begin(); it != onOff.end(); it++)
	{
		i++;
		if ((i % 2) == 1)
		{
			onTimes->push_back(*it);
		}
		else
		{
			offTimes->push_back(*it);
		}
	}

//MESSER_DEBUG("onTimes->size() = %d @<%s, %s>", onTimes->size());
//MESSER_DEBUG("offTimes->size() = %d @<%s, %s>", offTimes->size());
	delete_cvector(arrival_time);
	delete_cvector(delta_time);
}

void DataProcessor::calcOnOff(list<time_sec>& deltaVet,
		list<unsigned int>& psList, const time_sec cut_time,
		const time_sec min_on_time, vector<time_sec>* onTimes,
		vector<time_sec>* offTimes, vector<unsigned int>* pktCounter,
		vector<unsigned int>* fileSize)
{
// log
//MESSER_LOG_INIT(ERROR);
//MESSER_DEBUG("<%s, %s>");

// data structures
	unsigned int m = deltaVet.size();
	list<time_sec> arrivalVet;
	cumulativeDistribution(deltaVet, &arrivalVet);
	time_sec* arrival_time = list_to_cvector(&arrivalVet);
	time_sec* delta_time = list_to_cvector(&deltaVet);
	list<time_sec> onOff;

// vars inity
	unsigned int pktCounterSum = 0;
	double fileSizeSum = 0;
	time_sec timebuffer = 0;
	unsigned int last_off = 0;
	unsigned int i = 0;
	unsigned int j = 0;
	list<unsigned int>::iterator psList_it = psList.begin();

	if (m == 0)
	{
		pktCounterSum++;
		fileSizeSum = *psList_it;
		onOff.push_back(min_on_time);
		pktCounter->push_back(pktCounterSum);
		fileSize->push_back(fileSizeSum);
	}
	else
	{
		for (i = 0; i < m; i++)
		{
			pktCounterSum++;
			fileSizeSum = fileSizeSum + *psList_it;
			psList_it++;
			if (delta_time[i] > cut_time)
			{
				if (i == 0) // the first times is off
				{
					j++;
					onOff.push_back(min_on_time);
					j++;
					onOff.push_back(delta_time[i]);
					last_off = i;
					// packet counter and file size
					pktCounter->push_back(pktCounterSum);
					fileSize->push_back(fileSizeSum);
					pktCounterSum = 0;
					fileSizeSum = 0;
					//MESSER_DEBUG("the first times is off @ <%s, %s>");
				}
				else
				{
					if (j == 0) // base first case
					{
						j++;
						onOff.push_back(arrival_time[i - 1]);
						j++;
						onOff.push_back(delta_time[i]);
						last_off = i;
						// packet counter and file size
						pktCounter->push_back(pktCounterSum);
						fileSize->push_back(fileSizeSum);
						pktCounterSum = 0;
						fileSizeSum = 0;
					}
					else // base case
					{
						j++;
						timebuffer = arrival_time[i - 1]
								- arrival_time[last_off];
						if (timebuffer < min_on_time)
						{
							onOff.push_back(min_on_time);
						}
						else
						{
							onOff.push_back(timebuffer);
						}
						j++;
						onOff.push_back(delta_time[i]);
						last_off = i;
						// packet counter and file size
						pktCounter->push_back(pktCounterSum);
						fileSize->push_back(fileSizeSum);
						pktCounterSum = 0;
						fileSizeSum = 0;
					}

				}

			}
		}

		pktCounterSum++;
		fileSizeSum = fileSizeSum + *psList_it;
		pktCounter->push_back(pktCounterSum);
		fileSize->push_back(fileSizeSum);
		if (last_off == (m - 1)) //last is session-off
		{
			j++;
			onOff.push_back(min_on_time);
		}
		else // base last case
		{
			j++;
			if (last_off != 0)
			{
				onOff.push_back(arrival_time[m - 1] - arrival_time[last_off]);
			}
			else
			{
				onOff.push_back(arrival_time[m - 1]);
			}

		}

	}

//DEBUG
//RegressionTests rt;
//rt.wait_int();

//MESSER_DEBUG("onOff.size() = %d @<%s, %s>", onOff.size());
	m = onOff.size();
	if (m == 0)
	{
		cerr << "Somenthing went wrong, onOff.size() is zero.";
		//MESSER_FATAL("Somenthing went wrong, onOff.size() is zero. @ <%s, %s>");
	}

	i = 0;
	for (list<time_sec>::iterator it = onOff.begin(); it != onOff.end(); it++)
	{
		i++;
		if ((i % 2) == 1)
		{
			onTimes->push_back(*it);
		}
		else
		{
			offTimes->push_back(*it);
		}
	}

//MESSER_DEBUG("onTimes->size() = %d @<%s, %s>", onTimes->size());
//MESSER_DEBUG("offTimes->size() = %d @<%s, %s>", offTimes->size());
	delete_cvector(arrival_time);
	delete_cvector(delta_time);
}

bool DataProcessor::test_calcOnOff()
{
//MESSER_LOG_INIT(DEBUG);
	SimitarWorkspace workspace = SimitarWorkspace();
	char exp_interarrival_times[CHAR_BUFFER];
	strcpy(exp_interarrival_times, workspace.test_exponential_times().c_str());
	time_sec min_on_time = 0.1;
	double accErr = 0.01;

////////////////////////////////////////////////////////////////////////////
/// Trivial test
////////////////////////////////////////////////////////////////////////////

	time_sec session_cut_time1 = 2.9;
	vec delta_sample_1 =
	{ 0.1, 3, 2, 0.2, 5, 1.1, 0.5, 4, 0.9 };
	vec test1_expected_on =
	{ 0.10000, 2.20000, 1.60000, 0.90000 };
	vec test1_expected_off =
	{ 3.00000, 5.00000, 4.00000 };

	unsigned int size_deltaSample1 = delta_sample_1.size();
	vector<time_sec> onTimes;
	vector<time_sec> offTimes;
	list<time_sec> list_deltaSample1;
	unsigned int i = 0;
	for (i = 0; i < size_deltaSample1; i++)
	{
		list_deltaSample1.push_back(delta_sample_1(i));
	}
	this->calcOnOff(list_deltaSample1, session_cut_time1, min_on_time, &onTimes,
			&offTimes);

	for (i = 0; i < test1_expected_off.size(); i++)
	{

		if (!RegressionTests::compareDouble(offTimes[i], test1_expected_off(i), accErr))
		{
			//MESSER_ERROR(
			//		"(Trivial test) %dth Off time do not match\tResult::Expected = %f::%f\t<%s, %s>",
			//		i, offTimes[i], test1_expected_off(i));

			return (false);
		}
	}

	for (i = 0; i < test1_expected_on.size(); i++)
	{

		if (!RegressionTests::compareDouble(onTimes[i], test1_expected_on(i), accErr))
		{
			//MESSER_ERROR(
			//		"%dth On time do not match\tResult::Expected = %f::%f\t<%s, %s>",
			//		i, onTimes[i], test1_expected_on(i));
			return (false);
		}
	}

///////////////////////////////////////////////////////////////////////////
/// 10000 ramdom generated entries, exponentially distributed
///////////////////////////////////////////////////////////////////////////

	onTimes.clear();
	offTimes.clear();
	time_sec session_cut_time2 = 7;
	vec delta_sample_2;
//delta_sample_2.load("data/regression-tests/exp_interarrival_times.txt");
	delta_sample_2.load(exp_interarrival_times);
	vec test2_expected_on =
	{ 801.89, 896.71, 764.22, 398.49, 2823.59, 213.07, 1034.47, 2972.63 };
	vec test2_expected_off =
	{ 7.3502, 7.3181, 7.2477, 10.3901, 7.3315, 8.9811, 7.5889 };
	unsigned int size_deltaSample2 = delta_sample_2.size();
	list<time_sec> list_deltaSample2;
	i = 0;
	for (i = 0; i < size_deltaSample2; i++)
	{
		list_deltaSample2.push_back(delta_sample_2(i));
	}

	this->calcOnOff(list_deltaSample2, session_cut_time2, min_on_time, &onTimes,
			&offTimes);

	for (i = 0; i < test2_expected_off.size(); i++)
	{

		if (!RegressionTests::compareDouble(offTimes[i], test2_expected_off(i), accErr))
		{
			//MESSER_ERROR(
			//		"(10000 ramdom entries) %dth Off time do not match\tResult::Expected = %f::%f\t<%s, %s>",
			//		i, offTimes[i], test2_expected_off(i));
			return (false);
		}
	}

	for (i = 0; i < test2_expected_on.size(); i++)
	{

		if (!RegressionTests::compareDouble(onTimes[i], test2_expected_on(i), accErr))
		{
			//MESSER_ERROR(
			//		"(10000 ramdom entries) %dth On time do not match\tResult::Expected = %f::%f\t<%s, %s>",
			//		i, onTimes[i], test2_expected_on(i));
			return (false);
		}
	}

///////////////////////////////////////////////////////////////////////////
/// Bord case 1
///////////////////////////////////////////////////////////////////////////
	onTimes.clear();
	offTimes.clear();
	time_sec session_cut_time3 = 7;
	vec delta_sample_3 =
	{ 30.00551800, 30.00527800, 30.00600200, 30.00594800, 30.00571400 };
	vec test3_expected_on =
	{ 0.10000, 0.10000, 0.10000, 0.10000, 0.10000, 0.10000 };
	vec test3_expected_off =
	{ 30.006, 30.005, 30.006, 30.006, 30.006 };
	unsigned int size_deltaSample3 = delta_sample_3.size();
	list<time_sec> list_deltaSample3;
	i = 0;
	for (i = 0; i < size_deltaSample3; i++)
	{
		list_deltaSample3.push_back(delta_sample_3(i));
	}

	this->calcOnOff(list_deltaSample3, session_cut_time3, min_on_time, &onTimes,
			&offTimes);

	for (i = 0; i < test3_expected_off.size(); i++)
	{

		if (!RegressionTests::compareDouble(offTimes[i], test3_expected_off(i), accErr))
		{
			//MESSER_ERROR(
			//		"(Bord case 1) %dth Off time do not match\tResult::Expected = %f::%f\t<%s, %s>",
			//		i, offTimes[i], test3_expected_off(i));
			return (false);
		}
	}

	for (i = 0; i < test3_expected_on.size(); i++)
	{

		if (!RegressionTests::compareDouble(onTimes[i], test3_expected_on(i), accErr))
		{
			//MESSER_ERROR(
			//		"(Bord case 1) %dth On time do not match\tResult::Expected = %f::%f\t<%s, %s>",
			//		i, onTimes[i], test3_expected_on(i));
			return (false);
		}
	}

///////////////////////////////////////////////////////////////////////////
/// Bord case 2
///////////////////////////////////////////////////////////////////////////
	onTimes.clear();
	offTimes.clear();
	time_sec session_cut_time4 = 7;
	vec delta_sample_4 =
	{ 0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1,
			0.1, 0.1, 0.1, 0.1, 0.1, 0.1 };
	vec test4_expected_on =
	{ 2.1000 };
	vec test4_expected_off =
	{ };
	unsigned int size_deltaSample4 = delta_sample_4.size();
	list<time_sec> list_deltaSample4;
	i = 0;
	for (i = 0; i < size_deltaSample4; i++)
	{
		list_deltaSample4.push_back(delta_sample_4(i));
	}

	this->calcOnOff(list_deltaSample4, session_cut_time4, min_on_time, &onTimes,
			&offTimes);

	for (i = 0; i < test4_expected_off.size(); i++)
	{

		if (!RegressionTests::compareDouble(offTimes[i], test4_expected_off(i), accErr))
		{
			//MESSER_ERROR(
			//		"(Bord case 2) %dth Off time do not match\tResult::Expected = %f::%f\t<%s, %s>",
			//		i, offTimes[i], test4_expected_off(i));
			return (false);
		}
	}

	for (i = 0; i < test4_expected_on.size(); i++)
	{

		if (!RegressionTests::compareDouble(onTimes[i], test4_expected_on(i), accErr))
		{
			//MESSER_ERROR(
			//		"(Bord case 2) %dth On time do not match\tResult::Expected = %f::%f\t<%s, %s>",
			//		i, onTimes[i], test4_expected_on(i));
			return (false);
		}
	}

//RegressionTests rt;
//rt.wait_int();

	return (true);
}

bool DataProcessor::test_calcOnOff2()
{
	SimitarWorkspace workspace = SimitarWorkspace();
	char exp_interarrival_times[CHAR_BUFFER];
	strcpy(exp_interarrival_times, workspace.test_exponential_times().c_str());
//MESSER_LOG_INIT(DEBUG);
	time_sec min_on_time = 0.1;
	double accErr = 0.01;

////////////////////////////////////////////////////////////////////////////
/// Trivial test
////////////////////////////////////////////////////////////////////////////

	time_sec session_cut_time1 = 2.9;
	vec delta_sample_1 =
	{ 0.1, 3, 2, 0.2, 5, 1.1, 0.5, 4, 0.9 };
	vec psList_sample_1 = ones(delta_sample_1.size() + 1, 1) * 3;
	vec test1_expected_on =
	{ 0.10000, 2.20000, 1.60000, 0.90000 };
	vec test1_expected_off =
	{ 3.00000, 5.00000, 4.00000 };
	vec test1_expected_conter =
	{ 2, 3, 3, 2 };
	vec test1_expected_fsize =
	{ 6, 9, 9, 6 };

	unsigned int size_deltaSample1 = delta_sample_1.size();
	unsigned int size_psSample1 = psList_sample_1.size();
	list<time_sec> list_deltaSample1;
	list<time_sec> list_psListSample1;
	vector<time_sec> onTimes;
	vector<time_sec> offTimes;
	vector<unsigned int> pktCounter;
	vector<double> fileSize;
	unsigned int i = 0;
	for (i = 0; i < size_deltaSample1; i++)
	{
		list_deltaSample1.push_back(delta_sample_1(i));
	}
	i = 0;
	for (i = 0; i < size_psSample1; i++)
	{
		list_psListSample1.push_back(psList_sample_1(i));
	}
	this->calcOnOff(list_deltaSample1, list_psListSample1, session_cut_time1,
			min_on_time, &onTimes, &offTimes, &pktCounter, &fileSize);

	for (i = 0; i < test1_expected_off.size(); i++)
	{

		if (!RegressionTests::compareDouble(offTimes[i], test1_expected_off(i), accErr))
		{
			//MESSER_ERROR(
			//		"(Trivial test) %dth Off time do not match\tResult::Expected = %f::%f\t<%s, %s>",
			//		i, offTimes[i], test1_expected_off(i));

			return (false);
		}
	}

	for (i = 0; i < test1_expected_on.size(); i++)
	{

		if (!RegressionTests::compareDouble(onTimes[i], test1_expected_on(i), accErr))
		{
			//MESSER_ERROR(
			//		"(Trivial test) %dth On time do not match\tResult::Expected = %f::%f\t<%s, %s>",
			//		i, onTimes[i], test1_expected_on(i));
			return (false);
		}
	}

	for (i = 0; i < test1_expected_fsize.size(); i++)
	{

		if (!RegressionTests::compareDouble(fileSize[i], test1_expected_fsize(i), accErr))
		{
			//MESSER_ERROR(
			//		"(Trivial test) %dth file size do not match\tResult::Expected = %f::%f\t<%s, %s>",
			//		i, fileSize[i], test1_expected_fsize(i));

			return (false);
		}
	}

	for (i = 0; i < test1_expected_conter.size(); i++)
	{

		if (!RegressionTests::compareDouble(pktCounter[i], test1_expected_conter(i), accErr))
		{
			//MESSER_ERROR(
			//		"(Trivial test) %dth pktCounter do not match\tResult::Expected = %f::%f\t<%s, %s>",
			//		i, pktCounter[i], test1_expected_conter(i));

			return (false);
		}
	}

///////////////////////////////////////////////////////////////////////////
/// 10000 ramdom generated entries, exponentially distributed
///////////////////////////////////////////////////////////////////////////

	pktCounter.clear();
	fileSize.clear();
	onTimes.clear();
	offTimes.clear();
	time_sec session_cut_time2 = 7;
	vec delta_sample_2;
//delta_sample_2.load("data/regression-tests/exp_interarrival_times.txt");
	delta_sample_2.load(exp_interarrival_times);
	vec psList_sample2 = ones(delta_sample_2.size() + 1, 1) * 3;
	vec test2_expected_on =
	{ 801.89, 896.71, 764.22, 398.49, 2823.59, 213.07, 1034.47, 2972.63 };
	vec test2_expected_off =
	{ 7.3502, 7.3181, 7.2477, 10.3901, 7.3315, 8.9811, 7.5889 };
	vec test2_expected_conter =
	{ 814, 930, 787, 389, 2872, 222, 1005, 2982 };
	vec test2_expected_fsize =
	{ 2442, 2790, 2361, 1167, 8616, 666, 3015, 8946 };
	unsigned int size_deltaSample2 = delta_sample_2.size();
	unsigned int size_psSample2 = psList_sample2.size();
	list<time_sec> list_deltaSample2;
	list<time_sec> list_psListSample2;
	i = 0;
	for (i = 0; i < size_deltaSample2; i++)
	{
		list_deltaSample2.push_back(delta_sample_2(i));
	}
	i = 0;
	for (i = 0; i < size_psSample2; i++)
	{
		list_psListSample2.push_back(psList_sample2(i));
	}

	this->calcOnOff(list_deltaSample2, list_psListSample2, session_cut_time2,
			min_on_time, &onTimes, &offTimes, &pktCounter, &fileSize);
	for (i = 0; i < test2_expected_off.size(); i++)
	{

		if (!RegressionTests::compareDouble(offTimes[i], test2_expected_off(i), accErr))
		{
			//MESSER_ERROR(
			//		"(10000 ramdom entries) %dth Off time do not match\tResult::Expected = %f::%f\t<%s, %s>",
			//		i, offTimes[i], test1_expected_off(i));

			return (false);
		}
	}

	for (i = 0; i < test2_expected_on.size(); i++)
	{

		if (!RegressionTests::compareDouble(onTimes[i], test2_expected_on(i), accErr))
		{
			//MESSER_ERROR(
			//		"(10000 ramdom entries) %dth On time do not match\tResult::Expected = %f::%f\t<%s, %s>",
			//		i, onTimes[i], test2_expected_on(i));
			return (false);
		}
	}

	for (i = 0; i < test2_expected_fsize.size(); i++)
	{

		if (!RegressionTests::compareDouble(fileSize[i], test2_expected_fsize(i), accErr))
		{
			//MESSER_ERROR(
			//		"(10000 ramdom entries) %dth file size do not match\tResult::Expected = %f::%f\t<%s, %s>",
			//		i, fileSize[i], test2_expected_fsize(i));

			return (false);
		}
	}

	for (i = 0; i < test2_expected_conter.size(); i++)
	{

		if (!RegressionTests::compareDouble(pktCounter[i], test2_expected_conter(i), accErr))
		{
			//MESSER_ERROR(
			//		"(10000 ramdom entries) %dth pktCounter do not match\tResult::Expected = %f::%f\t<%s, %s>",
			//		i, pktCounter[i], test2_expected_conter(i));

			return (false);
		}
	}

///////////////////////////////////////////////////////////////////////////
/// Bord case 1
///////////////////////////////////////////////////////////////////////////
	pktCounter.clear();
	fileSize.clear();
	onTimes.clear();
	offTimes.clear();
	time_sec session_cut_time3 = 7;
	vec delta_sample_3 =
	{ 30.00551800, 30.00527800, 30.00600200, 30.00594800, 30.00571400 };
	vec psList_sample3 = ones(delta_sample_3.size() + 1, 1) * 3;
	vec test3_expected_on =
	{ 0.10000, 0.10000, 0.10000, 0.10000, 0.10000, 0.10000 };
	vec test3_expected_off =
	{ 30.006, 30.005, 30.006, 30.006, 30.006 };
	vec test3_expected_conter =
	{ 1, 1, 1, 1, 1, 1 };
	vec test3_expected_fsize =
	{ 3, 3, 3, 3, 3, 3 };
	unsigned int size_deltaSample3 = delta_sample_3.size();
	unsigned int size_psSample3 = psList_sample3.size();
	list<time_sec> list_deltaSample3;
	list<time_sec> list_psListSample3;
	i = 0;
	for (i = 0; i < size_deltaSample3; i++)
	{
		list_deltaSample3.push_back(delta_sample_3(i));
	}
	i = 0;
	for (i = 0; i < size_psSample3; i++)
	{
		list_psListSample3.push_back(psList_sample3(i));
	}

	this->calcOnOff(list_deltaSample3, list_psListSample3, session_cut_time3,
			min_on_time, &onTimes, &offTimes, &pktCounter, &fileSize);
	for (i = 0; i < test3_expected_off.size(); i++)
	{

		if (!RegressionTests::compareDouble(offTimes[i], test3_expected_off(i), accErr))
		{
			//MESSER_ERROR(
			//		"(10000 ramdom entries) %dth Off time do not match\tResult::Expected = %f::%f\t<%s, %s>",
			//		i, offTimes[i], test3_expected_off(i));

			return (false);
		}
	}

	for (i = 0; i < test3_expected_on.size(); i++)
	{

		if (!RegressionTests::compareDouble(onTimes[i], test3_expected_on(i), accErr))
		{
			//MESSER_ERROR(
			//		"(10000 ramdom entries) %dth On time do not match\tResult::Expected = %f::%f\t<%s, %s>",
			//		i, onTimes[i], test3_expected_on(i));
			return (false);
		}
	}

	for (i = 0; i < test3_expected_fsize.size(); i++)
	{

		if (!RegressionTests::compareDouble(fileSize[i], test3_expected_fsize(i), accErr))
		{
			//MESSER_ERROR(
			//		"(10000 ramdom entries) %dth file size do not match\tResult::Expected = %f::%f\t<%s, %s>",
			//		i, fileSize[i], test3_expected_fsize(i));

			return (false);
		}
	}

	for (i = 0; i < test3_expected_conter.size(); i++)
	{

		if (!RegressionTests::compareDouble(pktCounter[i], test3_expected_conter(i), accErr))
		{
			//MESSER_ERROR(
			//		"(10000 ramdom entries) %dth pktCounter do not match\tResult::Expected = %f::%f\t<%s, %s>",
			//		i, pktCounter[i], test3_expected_conter(i));

			return (false);
		}
	}

///////////////////////////////////////////////////////////////////////////
/// Bord case 2
///////////////////////////////////////////////////////////////////////////
	onTimes.clear();
	offTimes.clear();
	time_sec session_cut_time4 = 7;
	vec delta_sample_4 =
	{ 0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1,
			0.1, 0.1, 0.1, 0.1, 0.1, 0.1 };
	vec test4_expected_on =
	{ 2.1000 };
	vec test4_expected_off =
	{ };
	unsigned int size_deltaSample4 = delta_sample_4.size();
	list<time_sec> list_deltaSample4;
	i = 0;
	for (i = 0; i < size_deltaSample4; i++)
	{
		list_deltaSample4.push_back(delta_sample_4(i));
	}

	this->calcOnOff(list_deltaSample4, session_cut_time4, min_on_time, &onTimes,
			&offTimes);

	for (i = 0; i < test4_expected_off.size(); i++)
	{

		if (!RegressionTests::compareDouble(offTimes[i], test4_expected_off(i), accErr))
		{
			//MESSER_ERROR(
			//		"(Bord case 2) %dth Off time do not match\tResult::Expected = %f::%f\t<%s, %s>",
			//		i, offTimes[i], test4_expected_off(i));
			return (false);
		}
	}

	for (i = 0; i < test4_expected_on.size(); i++)
	{

		if (!RegressionTests::compareDouble(onTimes[i], test4_expected_on(i), accErr))
		{
			//MESSER_ERROR(
			//		"(Bord case 2) %dth On time do not match\tResult::Expected = %f::%f\t<%s, %s>",
			//		i, onTimes[i], test4_expected_on(i));
			return (false);
		}
	}

//RegressionTests rt;
//rt.wait_int();

	return (true);
}

} // namespace core
} // namespace simitar
