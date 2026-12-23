/*
 * TraceDbManager.cpp
 *
 *  Created on: 28 de jul de 2017
 *      Author: anderson
 */

#include "db/TraceDbManager.h"

namespace simitar
{
namespace db
{

TraceDbManager::TraceDbManager(std::string databaseFile) :
		m_db(DatabaseSqlite3(databaseFile, true))
{
	//m_db = DatabaseSqlite3(databaseFile, true);
}

TraceDbManager::~TraceDbManager()
{
}

std::string TraceDbManager::getTraceData(std::string traceName,
		std::string field, std::string& data)
{
	this->m_db.max(field, "Traces", "", "", "", "", "traceName=\"" + traceName + "\"",
			data);
	//std::cout << ">>>> "<<  data << std::endl;

	return (data);
}

int TraceDbManager::getTraceData(std::string traceName, std::string field,
		int& data)
{
	return (this->m_db.max(field, "Traces", "", "", "", "",
			"traceName=\"" + traceName + "\"", data));
}

uint TraceDbManager::getTraceData(std::string traceName, std::string field,
		uint& data)
{
	return (this->m_db.max(field, "Traces", "", "", "", "",
			"traceName=\"" + traceName + "\"", data));
}

uint TraceDbManager::getNumberOfFlows(std::string traceName)
{
	int nflows;
	return (uint(
			this->m_db.max("flowID", "Flows", "Traces",
					"Traces.traceID=Flows.traceID", "", "",
					"traceName=\"" + traceName + "\"", nflows) + 1));
}

std::string TraceDbManager::getFlowData(std::string traceName, int flowID,
		std::string field, std::string& data)
{
	return (this->m_db.max(field, "Flows", "Traces", "Traces.traceID=Flows.traceID",
			"", "",
			" (Traces.traceName=\"" + traceName + "\" AND Flows.flowID="
					+ std::to_string(flowID) + " )", data));
}

int TraceDbManager::getFlowData(std::string traceName, int flowID,
		std::string field, int& data)
{
	int flowdata = 0;
	flowdata = this->m_db.max(field, "Flows", "Traces",
			"Traces.traceID=Flows.traceID", "", "",
			" (Traces.traceName=\"" + traceName + "\" AND Flows.flowID="
					+ std::to_string(flowID) + " )", flowdata);
	data = flowdata;
	return (flowdata);
}

uint TraceDbManager::getFlowData(std::string traceName, int flowID,
		std::string field, uint& data)
{
	uint flowdata = 0;
	flowdata = this->m_db.max(field, "Flows", "Traces",
			"Traces.traceID=Flows.traceID", "", "",
			" (Traces.traceName=\"" + traceName + "\" AND Flows.flowID="
					+ std::to_string(flowID) + " )", flowdata);
	data = flowdata;
	return (flowdata);
}

int TraceDbManager::getFlowPktData(std::string traceName, int flowID,
		std::string field, std::list<int>& dataList)
{
	return (this->m_db.join(field, "Packets", "Flows",
			"(Flows.flowID=Packets.flowID) AND (Flows.traceID=Packets.traceID)",
			"Traces", "Traces.traceID=Flows.traceID",
			"(Flows.flowID=" + std::to_string(flowID)
					+ " AND Traces.traceName=\"" + traceName + "\" )", dataList));
}

int TraceDbManager::getFlowPktData(std::string traceName, int flowID,
		std::string field, std::list<uint>& dataList)
{
	return (this->m_db.join(field, "Packets", "Flows",
			"(Flows.flowID=Packets.flowID) AND (Flows.traceID=Packets.traceID)",
			"Traces", "Traces.traceID=Flows.traceID",
			"(Flows.flowID=" + std::to_string(flowID)
					+ " AND Traces.traceName=\"" + traceName + "\" )", dataList));
}

int TraceDbManager::getFlowPktData(std::string traceName, int flowID,
		std::string field, std::list<double>& dataList)
{
	return (this->m_db.join(field, "Packets", "Flows",
			"(Flows.flowID=Packets.flowID) AND (Flows.traceID=Packets.traceID)",
			"Traces", "Traces.traceID=Flows.traceID",
			"(Flows.flowID=" + std::to_string(flowID)
					+ " AND Traces.traceName=\"" + traceName + "\" )", dataList));
}

int TraceDbManager::getFlowPktData(std::string traceName, int flowID,
		std::string field, std::list<std::string>& dataList)
{
	return (this->m_db.join(field, "Packets", "Flows",
			"(Flows.flowID=Packets.flowID) AND (Flows.traceID=Packets.traceID)",
			"Traces", "Traces.traceID=Flows.traceID",
			"(Flows.flowID=" + std::to_string(flowID)
					+ " AND Traces.traceName=\"" + traceName + "\" )", dataList));
}

int TraceDbManager::check_if_trace_exists_or_not_empty(std::string traceName)
{
	std::string str_ret;
	this->m_db.max("traceID", "Traces", "", "", "", "",
			"traceName=\"" + traceName + "\"", str_ret);
	if (str_ret == "")
	{
		PLOG_FATAL << ERRORMSG_GENERAL_IO_ERROR << " Database returned null std::string for the trace " << traceName;
		exit(ERROR_GENERAL_IO_ERROR);
	}
	return (SUCCESS);
}

} // namespace db
} // namespace simitar
