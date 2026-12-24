/*
 * NetworkTrace.cpp
 *
 *  Created on: 14 de jun de 2016
 *      Author: apaschoalon
 */

#include "core/NetworkTrace.h"

#include <fstream>
#include <utility>

namespace simitar
{
namespace core
{
using namespace simitar::utils;
using namespace simitar::statistics;


#ifndef CDT_V2

const char * NetworkTrace::LABEL_TRACE = "trace";
const char * NetworkTrace::LABEL_TRACE_NAME = "info_tracename";
const char * NetworkTrace::LABEL_CAPTURE_DATE = "info_captureDate";
const char * NetworkTrace::LABEL_COMMENTARIES = "info_commentaries";
const char * NetworkTrace::LABEL_TRAFFIC_ENGINE = "trafficGenEngine";
const char * NetworkTrace::LABEL_NUMBER_OF_FLOWS = "n_flows";
const char * NetworkTrace::LABEL_FLOW = "flow";
const char * NetworkTrace::LABEL_FLOW_ID = "flow_id";
const char * NetworkTrace::LABEL_FLOW_START_DELAY = "start_delay";
const char * NetworkTrace::LABEL_FLOW_DURATION = "duration";
const char * NetworkTrace::LABEL_FLOW_DS_BYTE = "ds_byte";
const char * NetworkTrace::LABEL_FLOW_NUMBER_KBYTES = "n_kbytes";
const char * NetworkTrace::LABEL_FLOW_NUMBER_PACKETS = "n_packets";
const char * NetworkTrace::LABEL_LINK_LAYER = "link_layer";
const char * NetworkTrace::LABEL_MAC_SRC = "mac_src";
const char * NetworkTrace::LABEL_MAC_DST = "mac_dst";
const char * NetworkTrace::LABEL_NETWORK_LAYER = "network_layer";
const char * NetworkTrace::LABEL_TTL = "ttl";
const char * NetworkTrace::LABEL_SRC_IP = "src_ip";
const char * NetworkTrace::LABEL_DST_IP = "dst_ip";
const char * NetworkTrace::LABEL_TRANSPORT_LAYER = "transport_layer";
const char * NetworkTrace::LABEL_SRCPORT = "src_port";
const char * NetworkTrace::LABEL_DSTPORT = "dst_port";
const char * NetworkTrace::LABEL_SCTP_ASSOCIATION_ID = "association_id";
const char * NetworkTrace::LABEL_SCTP_MAX_STREAMS = "max_streams";
const char * NetworkTrace::LABEL_APPLICATION_LAYER = "application_layer";
const char * NetworkTrace::LABEL_INTERPACKETTIMES = "inter_packet_times";
const char * NetworkTrace::LABEL_INTERFILE = "inter_file_times";
const char * NetworkTrace::LABEL_INTERSESSION = "inter_session_times";
const char * NetworkTrace::LABEL_SESSION = "session_times";
const char * NetworkTrace::LABEL_SESSION_ON = "on_times";
const char * NetworkTrace::LABEL_SESSION_OFF = "off_times";
const char * NetworkTrace::LABEL_SESSION_NPACKETS = "n_packets";
const char * NetworkTrace::LABEL_SESSION_NBYTES = "n_bytes";
const char * NetworkTrace::LABEL_PACKETSIZES = "packet_sizes";
const char * NetworkTrace::LABEL_PSMODE1 = "ps_mode1";
const char * NetworkTrace::LABEL_PSMODE2 = "ps_mode2";
const char * NetworkTrace::LABEL_STOCHASTIC_MODEL = "stochastic_model";
const char * NetworkTrace::LABEL_STOCHASTIC_MODEL_NAME = "name";
const char * NetworkTrace::LABEL_PARAM1 = "param1";
const char * NetworkTrace::LABEL_PARAM2 = "param2";
const char * NetworkTrace::LABEL_AIC = "aic";
const char * NetworkTrace::LABEL_BIC = "bic";
const char * NetworkTrace::LABEL_NPACKETS = "n_packets";
const char * NetworkTrace::LABEL_NKBYTES = "n_kbytes";

#else // new version CDT_V2

// Trace Object
const char * NetworkTrace::LABEL_TRACE = "TRACE";
const char * NetworkTrace::LABEL_TRACE_NAME = "trace_name";
const char * NetworkTrace::LABEL_CAPTURE_DATE = "capture_date";
const char * NetworkTrace::LABEL_COMMENTARIES = "comment";
const char * NetworkTrace::LABEL_TRAFFIC_ENGINE = "tg"; // TODO - DEPRECATED
const char * NetworkTrace::LABEL_NUMBER_OF_FLOWS = "n_flows";

// Flow Object
// - tag flow
const char * NetworkTrace::LABEL_FLOW = "F";
const char * NetworkTrace::LABEL_FLOW_ID = "id";
const char * NetworkTrace::LABEL_FLOW_START_DELAY = "s";
const char * NetworkTrace::LABEL_FLOW_DURATION = "d";
const char * NetworkTrace::LABEL_FLOW_DS_BYTE = "b"; // TODO - DEPRECATED
const char * NetworkTrace::LABEL_FLOW_NUMBER_KBYTES = "k";
const char * NetworkTrace::LABEL_FLOW_NUMBER_PACKETS = "n";
// - tag link_layer
const char * NetworkTrace::LABEL_LINK_LAYER = "L";
const char * NetworkTrace::LABEL_MAC_SRC = "s";
const char * NetworkTrace::LABEL_MAC_DST = "d";
// - tag network_layer
const char * NetworkTrace::LABEL_NETWORK_LAYER = "N";
const char * NetworkTrace::LABEL_TTL = "t";
const char * NetworkTrace::LABEL_SRC_IP = "s";
const char * NetworkTrace::LABEL_DST_IP = "d";
// - tag transport-layer
const char * NetworkTrace::LABEL_TRANSPORT_LAYER = "T";
const char * NetworkTrace::LABEL_SRCPORT = "s";
const char * NetworkTrace::LABEL_DSTPORT = "d";
const char * NetworkTrace::LABEL_SCTP_ASSOCIATION_ID = "i"; // TODO DEPRECATED
const char * NetworkTrace::LABEL_SCTP_MAX_STREAMS = "m";    // TODO DEPRECATED
// - tag application_layer
const char * NetworkTrace::LABEL_APPLICATION_LAYER = "A";
// - tag inter_packet_times
const char * NetworkTrace::LABEL_INTERPACKETTIMES = "I";
// - tag session_times
const char * NetworkTrace::LABEL_SESSION = "S";
const char * NetworkTrace::LABEL_SESSION_ON = "o";
const char * NetworkTrace::LABEL_SESSION_OFF = "f";
const char * NetworkTrace::LABEL_SESSION_NPACKETS = "n";
const char * NetworkTrace::LABEL_SESSION_NBYTES = "b";
// - tag packet_sizes/ps_mode1/ps_mode2
const char * NetworkTrace::LABEL_PACKETSIZES = "P";
const char * NetworkTrace::LABEL_PSMODE1 = "Q";
const char * NetworkTrace::LABEL_PSMODE2 = "R";
const char * NetworkTrace::LABEL_NPACKETS = "p";
const char * NetworkTrace::LABEL_NKBYTES = "q";
// - tag stochastic_model
const char * NetworkTrace::LABEL_STOCHASTIC_MODEL = "M";
const char * NetworkTrace::LABEL_STOCHASTIC_MODEL_NAME = "n";
const char * NetworkTrace::LABEL_PARAM1 = "p";
const char * NetworkTrace::LABEL_PARAM2 = "q";
const char * NetworkTrace::LABEL_AIC = "a";
const char * NetworkTrace::LABEL_BIC = "b";

// TODO Tiny Flow Object
const char * NetworkTrace::TAG_TINY_FLOW = "Y";
const char * NetworkTrace::PROP_TINYFLOW_PROTOCOL_LINK_LAYER = "l";
const char * NetworkTrace::PROP_TINYFLOW_PROTOCOL_NETWORK_LAYER = "n";
const char * NetworkTrace::PROP_TINYFLOW_NETWORK_ADDRESS_DESTINATION = "d";
const char * NetworkTrace::PROP_TINYFLOW_NETWORK_ADDRESS_SOURCE = "s";
const char * NetworkTrace::PROP_TINYFLOW_PROTOCOL_TRANSPORT = "t";
const char * NetworkTrace::PROP_TINYFLOW_THROUGHPUT = "h";
const char * NetworkTrace::PROP_TINYFLOW_NUMBER_OF_PACKETS_MODE1 = "m1";
const char * NetworkTrace::PROP_TINYFLOW_NUMBER_OF_PACKETS_MODE2 = "m2";
const char * NetworkTrace::PROP_TINYFLOW_AVERAGE_PACKET_SIZE_MODE1 = "p";
const char * NetworkTrace::PROP_TINYFLOW_AVERAGE_PACKET_SIZE_MODE2 = "q";

#endif


NetworkTrace::NetworkTrace()
{
	PLOG_DEBUG << "NetworkTrace() constructor default";
}

NetworkTrace::NetworkTrace(const string& fileName,
		const string& trafficGenEngine)
{
	PLOG_DEBUG << "NetworkTrace() file constructor;  args fileName:" << fileName
						<< ", trafficGenEngine:" << trafficGenEngine;
	// init vars
	long int nflows = 0;
	string strBuffer;
	unsigned int uintBuffer;
	unsigned long int lintBuffer;
	time_sec timeBuffer;
	port_number portBuffer = 0;
	Protocol pBuffer = Protocol();
	list<StochasticModelFit>* modelList = NULL;
	// init XML
	xml_document<> doc;
	xml_node<> * root_node;

	// Read the xml file into a vector
	std::ifstream theFile(fileName);
	std::vector<char> buffer((std::istreambuf_iterator<char>(theFile)),
			std::istreambuf_iterator<char>());
	buffer.push_back('\0');

	// Parse the buffer using the xml file parsing library into doc
	doc.parse<0>(&buffer[0]);

	// Find our root node
	root_node = doc.first_node(LABEL_TRACE);
	if (root_node == NULL)
	{
		PLOG_ERROR << ERRORMSG_BAD_VALUE << "File " << fileName
							<< " has no <" << LABEL_TRACE << "> root node: it "
							<< "does not exist or is a Compact Trace Descriptor"
							<< " in the other format (see CDT_V2 in Defines.h).";
		exit(ERROR_BAD_VALUE);
	}

	this->info_tracename = root_node->first_attribute(LABEL_TRACE_NAME)->value();
	this->info_commentaries = root_node->first_attribute(LABEL_COMMENTARIES)->value();
	this->info_captureDate = root_node->first_attribute(LABEL_CAPTURE_DATE)->value();

	charvet2type(root_node->first_attribute(LABEL_NUMBER_OF_FLOWS)->value(), nflows);

	uint fcounter = 0;
	for (xml_node<> * flow_node = root_node->first_node(LABEL_FLOW); flow_node;
			flow_node = flow_node->next_sibling())
	{

		/// Create flow
		NetworkFlow* netFlow = flows::NetworkFlowFactory::make_flow(trafficGenEngine);

		PLOG_VERBOSE << "Factoring flow[" << fcounter
							<< "]: flows::NetworkFlowFactory::make_flow("
							<< trafficGenEngine << ")";
		netFlow->setFlowId(fcounter);
		fcounter++;

		/// Flow Settings
		charvet2type(flow_node->first_attribute(LABEL_FLOW_START_DELAY)->value(),
				timeBuffer);
		netFlow->setFlowStartDelay(timeBuffer);

		charvet2type(flow_node->first_attribute(LABEL_FLOW_DURATION)->value(),
				timeBuffer);
		netFlow->setFlowDuration(timeBuffer);

		charvet2type(flow_node->first_attribute(LABEL_FLOW_DS_BYTE)->value(),
				uintBuffer);
		netFlow->setFlowDsByte(uintBuffer);

		charvet2type(flow_node->first_attribute(LABEL_FLOW_NUMBER_KBYTES)->value(),
				lintBuffer);
		netFlow->setNumberOfKbytes(lintBuffer);

		charvet2type(flow_node->first_attribute(LABEL_FLOW_NUMBER_PACKETS)->value(),
				lintBuffer);
		netFlow->setNumberOfPackets(lintBuffer);

		// Link layer
		xml_node<> * link_node = flow_node->first_node(LABEL_LINK_LAYER);
		pBuffer = Protocol(link_node->value());
		netFlow->setLinkProtocol(pBuffer.get());
		netFlow->setMacAddr(link_node->first_attribute(LABEL_MAC_SRC)->value(),
				link_node->first_attribute(LABEL_MAC_DST)->value());

		// Network layer
		xml_node<> * network_node = flow_node->first_node(LABEL_NETWORK_LAYER);
		pBuffer = Protocol(network_node->value());
		netFlow->setNetworkProtocol(pBuffer.get());
		netFlow->setNetworkSrcAddr(
				network_node->first_attribute(LABEL_SRC_IP)->value());
		netFlow->setNetworkDstAddr(
				network_node->first_attribute(LABEL_DST_IP)->value());
		charvet2type(network_node->first_attribute(LABEL_TTL)->value(), uintBuffer);
		netFlow->setNetworkTtl(uintBuffer);

		// Transport layer
		xml_node<> * transport_node = flow_node->first_node(LABEL_TRANSPORT_LAYER);

		pBuffer = Protocol(transport_node->value());
		netFlow->setTransportProtocol(pBuffer.get());

		charvet2type(transport_node->first_attribute(LABEL_SRCPORT)->value(),
				portBuffer);
		netFlow->setTransportSrcPort(portBuffer);

		charvet2type(transport_node->first_attribute(LABEL_DSTPORT)->value(),
				portBuffer);
		netFlow->setTransportDstPort(portBuffer);

		// Application
		xml_node<> * application_node = flow_node->first_node(
				LABEL_APPLICATION_LAYER);
		pBuffer = Protocol(application_node->value());
		netFlow->setApplicationProtocol(pBuffer.get());

		// Inter packet times
		xml_node<> * interpacket_node = flow_node->first_node(
				LABEL_INTERPACKETTIMES);

		modelList = new list<StochasticModelFit>;
		for (xml_node<> * model_node = interpacket_node->first_node(
				LABEL_STOCHASTIC_MODEL); model_node;
				model_node = model_node->next_sibling())
		{
			double p1 = 0;
			double p2 = 0;
			double aic = 0;
			double bic = 0;
			charvet2type(model_node->first_attribute(LABEL_PARAM1)->value(), p1);
			charvet2type(model_node->first_attribute(LABEL_PARAM2)->value(), p2);
			charvet2type(model_node->first_attribute(LABEL_AIC)->value(), aic);
			charvet2type(model_node->first_attribute(LABEL_BIC)->value(), bic);
			modelList->push_back(
					StochasticModelFit(
							model_node->first_attribute(LABEL_STOCHASTIC_MODEL_NAME)->value(), p1,
							p2, aic, bic));
		}
		netFlow->setInterDepertureTimeModels(modelList);

		// Sessions On/Off
		xml_node<> * session_node = flow_node->first_node(LABEL_SESSION);
		vector<time_sec>* onTimes = new vector<time_sec>;
		vector<time_sec>* offTimes = new vector<time_sec>;

		vector<unsigned int>* pktCounter = new vector<unsigned int>;
		vector<unsigned int>* fileSize = new vector<unsigned int>;

		charvet2type(session_node->first_attribute(LABEL_SESSION_ON)->value(),
				*onTimes);
		charvet2type(session_node->first_attribute(LABEL_SESSION_OFF)->value(),
				*offTimes);

		charvet2type(
				session_node->first_attribute(LABEL_SESSION_NPACKETS)->value(),
				*pktCounter);
		charvet2type(
				session_node->first_attribute(LABEL_SESSION_NBYTES)->value(),
				*fileSize);
		netFlow->setSessionTimesOnOff(onTimes, offTimes, pktCounter, fileSize);

		// Packet sizes
		xml_node<> * packetsizes_nodes = flow_node->first_node("packet_sizes");

		charvet2type(packetsizes_nodes->first_attribute("n_packets")->value(),
				lintBuffer);
		netFlow->setNumberOfPackets(lintBuffer);

		charvet2type(packetsizes_nodes->first_attribute("n_kbytes")->value(),
				lintBuffer);
		netFlow->setNumberOfKbytes(lintBuffer);

		long int npacketsm1 = 0;
		long int nkbytesm1 = 0;
		long int npacketsm2 = 0;
		long int nkbytesm2 = 0;
		list<StochasticModelFit>* psm1 = new list<StochasticModelFit>;
		list<StochasticModelFit>* psm2 = new list<StochasticModelFit>;

		// Packet size, mode 1
		xml_node<> * psmode1_node = packetsizes_nodes->first_node("ps_mode1");
		charvet2type(psmode1_node->first_attribute("n_packets")->value(),
				npacketsm1);
		charvet2type(psmode1_node->first_attribute("n_kbytes")->value(),
				nkbytesm1);
		for (xml_node<> * model_node = psmode1_node->first_node(
				"stochastic_model"); model_node;
				model_node = model_node->next_sibling())
		{
			double p1 = 0;
			double p2 = 0;
			double aic = 0;
			double bic = 0;
			charvet2type(model_node->first_attribute(LABEL_PARAM1)->value(), p1);
			charvet2type(model_node->first_attribute(LABEL_PARAM2)->value(), p2);
			charvet2type(model_node->first_attribute(LABEL_AIC)->value(), aic);
			charvet2type(model_node->first_attribute(LABEL_BIC)->value(), bic);
			psm1->push_back(
					StochasticModelFit(
							model_node->first_attribute(LABEL_STOCHASTIC_MODEL_NAME)->value(), p1,
							p2, aic, bic));
		}

		// Packet size, mode 2
		xml_node<> * psmode2_node = packetsizes_nodes->first_node(LABEL_PSMODE2);
		charvet2type(psmode2_node->first_attribute(LABEL_NPACKETS)->value(),
				npacketsm2);
		charvet2type(psmode2_node->first_attribute(LABEL_NKBYTES)->value(),
				nkbytesm2);
		for (xml_node<> * model_node = psmode2_node->first_node(
				LABEL_STOCHASTIC_MODEL); model_node;
				model_node = model_node->next_sibling())
		{
			double p1 = 0;
			double p2 = 0;
			double aic = 0;
			double bic = 0;
			charvet2type(model_node->first_attribute(LABEL_PARAM1)->value(), p1);
			charvet2type(model_node->first_attribute(LABEL_PARAM2)->value(), p2);
			charvet2type(model_node->first_attribute(LABEL_AIC)->value(), aic);
			charvet2type(model_node->first_attribute(LABEL_BIC)->value(), bic);
			psm2->push_back(
					StochasticModelFit(
							model_node->first_attribute(LABEL_STOCHASTIC_MODEL_NAME)->value(), p1,
							p2, aic, bic));
		}

		netFlow->setPacketSizeModel(psm1, psm2, nkbytesm1, nkbytesm2,
				npacketsm1, npacketsm2);

		/// Store flow on trace
		this->pushback_Netflow(netFlow);
		//netFlow->print();
	}

	PLOG_DEBUG << "NetworkTrace.getNumberOfFlows() = " << this->getNumberOfFlows();

}

NetworkTrace::~NetworkTrace()
{
	PLOG_DEBUG << "Destructor ~NetworkTrace().networkFlow.size() = "
						<< this->networkFlow.size();

	for (unsigned int i = 0; i < this->networkFlow.size(); i++)
	{
		PLOG_VERBOSE << "delete networkFlow[" << i << "]";
		delete this->networkFlow[i];
	}
	this->networkFlow.clear();

}

const std::string& NetworkTrace::getInfoCaptureDate() const
{
	return this->info_captureDate;
}

void NetworkTrace::setInfoCaptureDate(const std::string& infoCaptureDate)
{
	this->info_captureDate = infoCaptureDate;
}

const std::string& NetworkTrace::getInfoCaptureInterface() const
{
	return this->info_captureInterface;
}

void NetworkTrace::setInfoCaptureInterface(
		const std::string& infoCaptureInterface)
{
	this->info_captureInterface = infoCaptureInterface;
}

const std::string& NetworkTrace::getInfoCommentaries() const
{
	return this->info_commentaries;
}

void NetworkTrace::setInfoCommentaries(const std::string& infoCommentaries)
{
	this->info_commentaries = infoCommentaries;
}

const std::string& NetworkTrace::getInfoTracename() const
{
	return this->info_tracename;
}

void NetworkTrace::setInfoTracename(const std::string& infoTracename)
{
	this->info_tracename = infoTracename;
}

int NetworkTrace::writeToFile(void) const
{
	int returnFlag = 0;

	this->writeToFile(this->info_tracename);

	return returnFlag;
}

namespace
{

/**
 * Format a single value with a printf-style format, without a fixed-size
 * buffer: the output grows as needed (huge doubles such as 1e300 printed with
 * "%.15f" have more than 300 characters).
 */
template<typename T>
std::string formatValue(const char* fmt, T value)
{
	int n = std::snprintf(nullptr, 0, fmt, value);
	if (n <= 0)
	{
		return std::string();
	}
	std::string out(static_cast<size_t>(n), '\0');
	std::snprintf(&out[0], static_cast<size_t>(n) + 1, fmt, value);
	return out;
}

/**
 * Comma-separated list of values, each one formatted with fmt.
 */
template<typename T>
std::string joinValues(const std::vector<T>& values, const char* fmt)
{
	std::string out;
	for (size_t k = 0; k < values.size(); k++)
	{
		if (k > 0)
		{
			out += ",";
		}
		out += formatValue(fmt, values[k]);
	}
	return out;
}

}

int NetworkTrace::writeToFile(const std::string& fileName) const
{
	PLOG_DEBUG << "writeToFile:" << fileName;
	unsigned int nFlows = this->getNumberOfFlows();

	// rapidxml stores pointers to the strings it receives, so every value is
	// copied into the document's own memory pool, which lives as long as the
	// document and has no size limit.
	xml_document<> doc;
	auto poolStr = [&doc](const std::string& s)
	{
		return doc.allocate_string(s.c_str(), s.size() + 1);
	};
	auto addAttr = [&doc, &poolStr](xml_node<>* node, const char* name,
			const std::string& value)
	{
		node->append_attribute(doc.allocate_attribute(name, poolStr(value)));
	};
	auto addModel = [&doc, &addAttr](xml_node<>* parent,
			const StochasticModelFit& sf, const char* paramFmt)
	{
		xml_node<>* model = doc.allocate_node(node_element,
				LABEL_STOCHASTIC_MODEL);
		addAttr(model, LABEL_STOCHASTIC_MODEL_NAME, sf.strModelName());
		addAttr(model, LABEL_AIC, formatValue("%f", sf.aic()));
		addAttr(model, LABEL_BIC, formatValue("%f", sf.bic()));
		addAttr(model, LABEL_PARAM1, formatValue(paramFmt, sf.param1()));
		addAttr(model, LABEL_PARAM2, formatValue(paramFmt, sf.param2()));
		parent->append_node(model);
	};

	xml_node<>* decl = doc.allocate_node(node_declaration);
	decl->append_attribute(doc.allocate_attribute("version", "1.0"));
	decl->append_attribute(doc.allocate_attribute("encoding", "utf-8"));
	doc.append_node(decl);

	xml_node<>* trace = doc.allocate_node(node_element, LABEL_TRACE);
	addAttr(trace, LABEL_TRACE_NAME, this->info_tracename);
	addAttr(trace, LABEL_CAPTURE_DATE, this->info_captureDate);
	addAttr(trace, LABEL_COMMENTARIES, this->info_commentaries);
	addAttr(trace, LABEL_NUMBER_OF_FLOWS, formatValue("%u", nFlows));
	doc.append_node(trace);

	for (unsigned int i = 0; i < nFlows; i++)
	{
		NetworkFlow* nf = this->networkFlow[i];
		xml_node<>* flow = doc.allocate_node(node_element, LABEL_FLOW);

		// flow
		addAttr(flow, LABEL_FLOW_START_DELAY,
				formatValue("%f", nf->getFlowStartDelay()));
		addAttr(flow, LABEL_FLOW_DURATION,
				formatValue("%f", nf->getFlowDuration()));
		addAttr(flow, LABEL_FLOW_DS_BYTE, formatValue("%u", nf->getFlowDsByte()));
		addAttr(flow, LABEL_FLOW_NUMBER_KBYTES,
				formatValue("%ld", nf->getNumberOfKbytes()));
		addAttr(flow, LABEL_FLOW_NUMBER_PACKETS,
				formatValue("%ld", nf->getNumberOfPackets()));

		// Link layer
		xml_node<>* link_layer = doc.allocate_node(node_element,
				LABEL_LINK_LAYER);
		flow->append_node(link_layer);
		link_layer->value(poolStr(Protocol(nf->getLinkProtocol()).str()));
		addAttr(link_layer, LABEL_MAC_SRC, nf->getMacSrcAddr());
		addAttr(link_layer, LABEL_MAC_DST, nf->getMacDstAddr());

		// Network layer
		xml_node<>* network_layer = doc.allocate_node(node_element,
				LABEL_NETWORK_LAYER);
		flow->append_node(network_layer);
		network_layer->value(poolStr(Protocol(nf->getNetworkProtocol()).str()));
		addAttr(network_layer, LABEL_SRC_IP, nf->getNetworkSrcAddr());
		addAttr(network_layer, LABEL_DST_IP, nf->getNetworkDstAddr());
		addAttr(network_layer, LABEL_TTL, formatValue("%u", nf->getNetworkTtl()));

		// Transport layer
		xml_node<>* transport_layer = doc.allocate_node(node_element,
				LABEL_TRANSPORT_LAYER);
		flow->append_node(transport_layer);
		transport_layer->value(
				poolStr(Protocol(nf->getTransportProtocol()).str()));
		addAttr(transport_layer, LABEL_DSTPORT,
				formatValue("%u", nf->getTransportDstPort()));
		addAttr(transport_layer, LABEL_SRCPORT,
				formatValue("%u", nf->getTransportSrcPort()));
		if (nf->getTransportProtocol() == PROTOCOL__SCTP)
		{
			addAttr(network_layer, LABEL_SCTP_ASSOCIATION_ID,
					formatValue("%u", nf->getTransportSctpAssociationId()));
			addAttr(network_layer, LABEL_SCTP_MAX_STREAMS,
					formatValue("%u", nf->getTransportSctpMaxStreams()));
		}

		// Application layer
		xml_node<>* application_layer = doc.allocate_node(node_element,
				LABEL_APPLICATION_LAYER);
		flow->append_node(application_layer);
		application_layer->value(
				poolStr(Protocol(nf->getApplicationProtocol()).str()));

		// Inter packet times
		xml_node<>* interPacketTimes = doc.allocate_node(node_element,
				LABEL_INTERPACKETTIMES);
		unsigned int nFittings = nf->getNumberOfInterdepertureTimeModels();
		for (unsigned int j = 0; j < nFittings; j++)
		{
			addModel(interPacketTimes, nf->getInterDepertureTimeModel(j),
					"%.15f");
		}
		flow->append_node(interPacketTimes);

		// Session times
		xml_node<>* sessionOnOffTimes = doc.allocate_node(node_element,
				LABEL_SESSION);
		addAttr(sessionOnOffTimes, LABEL_SESSION_ON,
				joinValues(*nf->getSessionOnVector(), "%.8f"));
		addAttr(sessionOnOffTimes, LABEL_SESSION_OFF,
				joinValues(*nf->getSessionOffVector(), "%.8f"));
		addAttr(sessionOnOffTimes, LABEL_SESSION_NPACKETS,
				joinValues(*nf->getSessionOnPacketsVector(), "%u"));
		addAttr(sessionOnOffTimes, LABEL_SESSION_NBYTES,
				joinValues(*nf->getSessionOnBytesVector(), "%u"));
		flow->append_node(sessionOnOffTimes);

		// Packet size models
		xml_node<>* packetSizes = doc.allocate_node(node_element,
				LABEL_PACKETSIZES);
		flow->append_node(packetSizes);
		addAttr(packetSizes, LABEL_NPACKETS,
				formatValue("%ld", nf->getNumberOfPackets()));
		addAttr(packetSizes, LABEL_NKBYTES,
				formatValue("%ld", nf->getNumberOfKbytes()));

		// Packet sizes mode 1
		xml_node<>* packetSizeMode1 = doc.allocate_node(node_element,
				LABEL_PSMODE1);
		packetSizes->append_node(packetSizeMode1);
		addAttr(packetSizeMode1, LABEL_NPACKETS,
				formatValue("%ld", nf->getNpacketsMode1()));
		addAttr(packetSizeMode1, LABEL_NKBYTES,
				formatValue("%ld", nf->getNkbytesMode1()));
		unsigned int nPsM1Fittings = nf->getNumberOfPsMode1Models();
		for (unsigned int j = 0; j < nPsM1Fittings; j++)
		{
			addModel(packetSizeMode1, nf->getPacketSizeModelMode1(j), "%f");
		}

		// Packet sizes mode 2
		xml_node<>* packetSizeMode2 = doc.allocate_node(node_element,
				LABEL_PSMODE2);
		packetSizes->append_node(packetSizeMode2);
		addAttr(packetSizeMode2, LABEL_NPACKETS,
				formatValue("%ld", nf->getNpacketsMode2()));
		addAttr(packetSizeMode2, LABEL_NKBYTES,
				formatValue("%ld", nf->getNkbytesMode2()));
		unsigned int nPsM2Fittings = nf->getNumberOfPsMode2Models();
		for (unsigned int j = 0; j < nPsM2Fittings; j++)
		{
			addModel(packetSizeMode2, nf->getPacketSizeModelMode2(j), "%f");
		}

		// Reset data structure counters
		nf->resetCounters();

		trace->append_node(flow);
	}

	// Save to file
	std::ofstream file_stored(fileName.c_str());
	file_stored << doc;
	file_stored.close();
	doc.clear();

	return (0);
}

long int NetworkTrace::getNumberOfFlows() const
{
	return (this->networkFlow.size());
}

const std::string NetworkTrace::toString() const
{
	std::string tostring = this->info_tracename + this->info_captureDate
			+ this->info_commentaries;
	return (tostring);
}

int NetworkTrace::pushback_Netflow(NetworkFlow* vetNetFlow)
{
	this->networkFlow.push_back(vetNetFlow);
	return (0);
}

void NetworkTrace::setRandomSeed(std::uint64_t seed)
{
	// splitmix64: decorrelated per-flow seeds from one base seed
	for (size_t i = 0; i < this->networkFlow.size(); i++)
	{
		std::uint64_t z = seed + (i + 1) * 0x9E3779B97F4A7C15ULL;
		z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
		z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
		this->networkFlow[i]->setRandomSeed(z ^ (z >> 31));
	}
}

void NetworkTrace::setTerminationCriterion(flow_termination criterion,
		double maxExtension)
{
	for (size_t i = 0; i < this->networkFlow.size(); i++)
	{
		this->networkFlow[i]->setTerminationCriterion(criterion, maxExtension);
	}
}

int NetworkTrace::exec(const std::string& networkInterface)
{
	int size = this->getNumberOfFlows();
	int i = 0;
	std::thread* th_flw = new std::thread[size];

	PLOG_DEBUG << "NetworkTrace::exec() >> this->getNumberOfFlows():"
						<< this->getNumberOfFlows();

	for (i = 0; i < size; i++)
	{
		PLOG_VERBOSE << "Creating flow thread networkFlow[" << i
							<< "]->flowThread()";
		th_flw[i] = this->networkFlow[i]->flowThread(networkInterface);

	}
	for (i = 0; i < size; i++)
	{
		PLOG_VERBOSE << "Joining flow thread networkFlow[" << i
							<< "]->flowThread()";
		th_flw[i].join();
	}

	delete[] th_flw;

	return 0;

}

void NetworkTrace::server(const std::string& networkInterface)
{

	if (this->getNumberOfFlows() >= 0)
	{
		PLOG_VERBOSE << "Executing networkFlow[0]->server()";
		this->networkFlow[0]->server(networkInterface);
	}
	else
	{
		PLOG_ERROR << "Error while executing networkFlow[0]->server()."
							<< "Number of flow is: "
							<< this->getNumberOfFlows();
		exit(ERROR_NULL_POINTER);
	}
}

void NetworkTrace::clientServerIps(const char* filename,
		const char* etherInterface, bool set_mac)
{
	char localhost[CHAR_BUFFER];
	char ether[CHAR_BUFFER];
	int is_if_empty = strcmp(etherInterface, "");

	PLOG_DEBUG << "clientServerIps filename:" << filename
				<< ", etherInterface:" << etherInterface;
	if (is_if_empty == 0)
	{
		this->getLocalIfIp(ether, localhost);
	}
	else
	{
		this->getLocalIp(etherInterface, localhost);
	}

	this->setFileIpMac(filename, localhost, set_mac);
}

void NetworkTrace::clientServerIps(const char* serverIpAddr,
		const char* serverMacAddr, const char* etherInterface)
{
	uint nflows = uint(this->getNumberOfFlows());
	char localhost[CHAR_BUFFER];
	char ether[CHAR_BUFFER];
	int is_if_empty_ether = strcmp(etherInterface, "");
	int is_if_empty_mac = strcmp(serverMacAddr, "");

	if (is_if_empty_ether == 0)
	{
		this->getLocalIfIp(ether, localhost);
	}
	else
	{
		this->getLocalIp(etherInterface, localhost);
	}

	PLOG_DEBUG << "Is interface empty? " << is_if_empty_ether;
	PLOG_DEBUG << "Is MAC empty? " << is_if_empty_mac;

	for (uint i = 0; i < nflows; i++)
	{
		PLOG_DEBUG << "Changing flow " << i;

		this->networkFlow[i]->setNetworkSrcAddr(localhost);
		this->networkFlow[i]->setNetworkDstAddr(serverIpAddr);
		if (is_if_empty_mac != 0)
			this->networkFlow[i]->setMacDstAddr(serverMacAddr);

		PLOG_DEBUG << "Flow[" << i << "] IPsrc:"
							<< this->networkFlow[i]->getNetworkSrcAddr() << "IPdst:"
							<< this->networkFlow[i]->getNetworkDstAddr();
	}

}

inline int NetworkTrace::getLocalIfIp(char* interface, char* ipaddr)
{
	struct ifaddrs *ifaddr, *ifa;
	int s;
	char host[NI_MAXHOST];

	PLOG_ERROR << "getLocalIfIp for interface:" << interface <<
			", ipaddr:" << ipaddr;
	if (getifaddrs(&ifaddr) == -1)
	{
		PLOG_ERROR << "Error, cant execute getifaddrs()";
		exit(ERROR_BAD_VALUE);
	}

	for (ifa = ifaddr; ifa != NULL; ifa = ifa->ifa_next)
	{

		if (ifa->ifa_addr == NULL)
			continue;

		s = getnameinfo(ifa->ifa_addr, sizeof(struct sockaddr_in), host,
		NI_MAXHOST, NULL, 0, NI_NUMERICHOST);

		if ((strcmp(ifa->ifa_name, "lo") != 0)
				&& (ifa->ifa_addr->sa_family == AF_INET))
		{
			if (s != 0)
			{
				printf("getnameinfo() failed: %s\n", gai_strerror(s));
				return (-2);
			}
			strcpy(interface, ifa->ifa_name);
			strcpy(ipaddr, host);
			break;
		}
	}

	freeifaddrs(ifaddr);
	return (0);
}

inline int NetworkTrace::getLocalIp(const char* interface, char* ipaddr)
{
	struct ifaddrs *ifaddr, *ifa;
	int s;
	char host[NI_MAXHOST];

	if (getifaddrs(&ifaddr) == -1)
	{
		PLOG_ERROR << "Error, cant execute getifaddrs()";
		exit(ERROR_BAD_VALUE);
	}

	for (ifa = ifaddr; ifa != NULL; ifa = ifa->ifa_next)
	{
		if (ifa->ifa_addr == NULL)
			continue;

		s = getnameinfo(ifa->ifa_addr, sizeof(struct sockaddr_in), host,
		NI_MAXHOST, NULL, 0, NI_NUMERICHOST);

		if ((strcmp(ifa->ifa_name, interface) == 0)
				&& (ifa->ifa_addr->sa_family == AF_INET))
		{
			if (s != 0)
			{
				printf("getnameinfo() failed: %s\n", gai_strerror(s));
				return (-2);
			}

			strcpy(ipaddr, host);
			break;
		}
	}

	freeifaddrs(ifaddr);
	return (0);
}

void NetworkTrace::setFileIpMac(const char* filename, const char* localhost,
		bool set_mac)
{
	uint nflows = uint(this->getNumberOfFlows());
	CsvFile file_csv(filename);
	std::string ip_addr;
	std::string mac_addr;

	for (uint i = 0; i < nflows;)
	{
		do
		{
			ip_addr = file_csv.column(0);
			mac_addr = file_csv.column(1);
			this->networkFlow[i]->setNetworkSrcAddr(localhost);
			this->networkFlow[i]->setNetworkDstAddr(ip_addr);
			if (set_mac == true)
				this->networkFlow[i]->setMacDstAddr(mac_addr);
			i++;

			if (i >= nflows)
				break;
		} while (file_csv.next_line());
		file_csv.reset();
	}
}

void NetworkTrace::regression_tests()
{
	RegressionTests rt = RegressionTests();

	rt.printHeader("class NetworkTrace");
	rt.printTestResult("Read and Write to the XML", this->test_readWrite2XML());
	rt.printTestResult("test On/Off Vector sizes consistency",
			this->test_OnOffSizes());
	rt.printTestResult("FileIpMac", this->test_setFileIpMac());
	rt.printTestResult("Local IP", this->test_getLocalIp());
	rt.printTestResult("Destination IP and MAC", this->test_getDstIpMac());
}

bool NetworkTrace::test_readWrite2XML()
{
	SimitarWorkspace workspace = SimitarWorkspace();
	bool noError = true;
	FILE* in;
	char buff[CHAR_BUFFER];
	const char mode[] = "r";
	std::string the_command = "diff " + workspace.test_ctd_xml() + " "
			+ workspace.test_ctd_xml_copy2();
	char command[CHAR_LARGE_BUFFER];
	strcpy(command, the_command.c_str());
	//const char command[] =
	//		"diff data/regression-tests/test-trace.xml data/regression-tests/copy2-test-trace.xml";
	//const char command[] = "ls -lahn data/regression-tests/";

	//NetworkTrace tempTrace = NetworkTrace(
	//		"data/regression-tests/test-trace.xml", "D-ITG");
	//tempTrace.writeToFile("data/regression-tests/copy2-test-trace.xml");
	NetworkTrace tempTrace = NetworkTrace(workspace.test_ctd_xml(), "D-ITG");
	tempTrace.writeToFile(workspace.test_ctd_xml_copy2());

	if (!(in = popen(command, mode)))
	{
		return (false);
	}
	// If there is any differerence captured by diff, it prints in the
	// stdout, and exists indicating test failed
	while (fgets(buff, sizeof(buff), in) != NULL)
	{
		if (strcmp(buff, "") != 0)
		{
			fprintf(stderr, "diff:%s", buff);
			noError = false;
		}
	}
	pclose(in);

	return (noError);
}

bool NetworkTrace::test_OnOffSizes()
{
	SimitarWorkspace workspace = SimitarWorkspace();
	//NetworkTrace tempTrace = NetworkTrace(
	//		"data/regression-tests/test-trace.xml", "D-ITG");
	NetworkTrace tempTrace = NetworkTrace(workspace.test_ctd_xml(), "D-ITG");
	uint i = 0;
	vector<time_sec>* onvector;
	vector<time_sec>* offvector;
	vector<uint>* pktvector;
	vector<uint>* bytesvector;

	for (i = 0; i < tempTrace.networkFlow.size(); i++)
	{

		onvector = tempTrace.networkFlow[i]->getSessionOnVector();
		offvector = tempTrace.networkFlow[i]->getSessionOffVector();
		pktvector = tempTrace.networkFlow[i]->getSessionOnPacketsVector();
		bytesvector = tempTrace.networkFlow[i]->getSessionOnBytesVector();

		if (onvector->size() != pktvector->size())
		{
			cout << "flow[" << i << "]: OnVector.size()=" << onvector->size()
					<< " OnPacketsVector.size()=" << pktvector->size() << endl;
			return (false);
		}
		if (onvector->size() != bytesvector->size())
		{
			cout << "flow[" << i << "]: OnVector.size()=" << onvector->size()
					<< " OnBytesVector.size()=" << bytesvector->size() << endl;
			return (false);
		}
		if (unsigned(onvector->size() - 1) != unsigned(offvector->size()))
		{
			cout << "flow[" << i << "]: OnVector.size()=" << onvector->size()
					<< " OffVector.size()=" << offvector->size() << endl;
			return (false);
		}
	}

	return (true);

}

bool NetworkTrace::test_setFileIpMac()
{
	SimitarWorkspace workspace = SimitarWorkspace();
	//NetworkTrace tempTrace = NetworkTrace(
	//		"data/regression-tests/test-trace.xml", "D-ITG");
	NetworkTrace tempTrace = NetworkTrace(workspace.test_ctd_xml(), "D-ITG");

	//tempTrace.setFileIpMac("data/regression-tests/ipmac.txt", "10.1.1.1", true);
	tempTrace.setFileIpMac(workspace.test_ipmac_file().c_str(), "10.1.1.1",
			true);

	//tempTrace.writeToFile("changed-ips-macs-trace.xml");
	tempTrace.writeToFile(workspace.test_ctd_ipmac());

	return (true);
}

int NetworkTrace::getDstIpMac(uint& counter, const std::string& filename,
		std::string& ipAddr, std::string& macAddr)
{
	std::vector<std::pair<std::string, std::string>> addresses;
	std::ifstream file(filename);
	std::string line;
	while (std::getline(file, line))
	{
		if (line.empty())
		{
			continue;
		}
		const size_t comma = line.find(',');
		std::string ip = line.substr(0, comma);
		std::string mac = (comma == std::string::npos) ? "" : line.substr(comma + 1);
		if (mac == "-")
		{
			mac = "";
		}
		addresses.push_back(std::make_pair(ip, mac));
	}
	if (addresses.empty())
	{
		PLOG_WARN << "the file of addresses `" << filename
				<< "` is missing or empty; using 127.0.0.1";
		ipAddr = "127.0.0.1";
		macAddr = "";
		return (-1);
	}
	counter = counter % addresses.size();
	ipAddr = addresses[counter].first;
	macAddr = addresses[counter].second;
	counter = (counter + 1) % addresses.size();
	return (0);
}

bool NetworkTrace::test_getDstIpMac()
{
	SimitarWorkspace workspace = SimitarWorkspace();
	const std::string ipmac = workspace.test_ipmac_file();
	const std::string file = ipmac.substr(0, ipmac.rfind('/') + 1)
			+ "dst-ip-mac.csv";
	{
		std::ofstream out(file);
		out << "10.0.0.2,d6:7e:75:ce:db:30\n10.0.0.3,-\n";
	}
	uint counter = 0;
	std::string ip, mac;
	bool ok = this->getDstIpMac(counter, file, ip, mac) == 0
			&& ip == "10.0.0.2" && mac == "d6:7e:75:ce:db:30" && counter == 1;
	ok = ok && this->getDstIpMac(counter, file, ip, mac) == 0
			&& ip == "10.0.0.3" && mac == "" && counter == 0;
	ok = ok && this->getDstIpMac(counter, file, ip, mac) == 0
			&& ip == "10.0.0.2";
	std::remove(file.c_str());
	ok = ok && this->getDstIpMac(counter, file, ip, mac) == -1
			&& ip == "127.0.0.1";
	return (ok);
}

bool NetworkTrace::test_getLocalIp()
{
	char local_host[CHAR_BUFFER];
	char local_ether[CHAR_BUFFER];

	PLOG_DEBUG << "test_getLocalIp()";
	this->getLocalIfIp(local_ether, local_host);

	//cout << "localhost: " << local_host << endl;
	//cout << "ether: " << local_ether << endl;
	PLOG_DEBUG <<  "localhost: " << local_host;
	PLOG_DEBUG << "ether: " << local_ether ;


	return (true);
}

} // namespace core
} // namespace simitar
