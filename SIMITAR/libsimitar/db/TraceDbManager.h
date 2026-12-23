/*
 * TraceDbManager.h
 *
 *  Created on: 28 de jul de 2017
 *      Author: anderson
 */

#ifndef TRACEDBMANAGER_H_
#define TRACEDBMANAGER_H_

#include <string>
#include <string.h>
#include <list>

#include "db/DatabaseSqlite3.h"
#include "utils/PlogMacros.h"

namespace simitar
{
namespace db
{

/**
TODO 1: CHECHAR SE O TRACE EXISTE, SE NÃO SAIR COM MENSAGEM DE ERRO
TODO 2: CHECAR SE FLOWS DO TRACE EXISTEM, SE NÃO SAIR COM MENSAGEM DE ERRO
TODO 3: CHECAR SE AS LISTAS ESTÃO VAZIS ANTES DE USALAS. SE ISSO OCORRER É UM BUG, REPORTAR
 */

/**
 Algumas queries que podem ser uteis
 SELECT Packets.seq, Packets.traceID, Packets.flowID FROM Packets
 	 INNER JOIN Flows ON (Flows.flowID=Packets.flowID) AND (Flows.traceID=Packets.traceID)
 	 INNER JOIN Traces ON Traces.traceID=Flows.traceID
 WHERE (Flows.flowID=0 AND Traces.traceName="arboc" );

 -- query para pegar a lista de protocolos do trace arboc
SELECT 	protocolNetwork FROM Flows
	INNER JOIN Traces ON Traces.traceID=Flows.traceID
WHERE traceName="arboc";

-- query para pegar o protocolo de rede to trace "arboc" do flow 1
SELECT 	protocolNetwork FROM Flows INNER JOIN Traces ON Traces.traceID=Flows.traceID WHERE traceName="arboc" AND flowID=1;

 */

/**
 * @brief Read-only access to the traces stored in the SIMITAR SQLite
 * database (tables Traces, Flows and Packets).
 *
 * Each query selects the rows of one trace by its name and, for flow and
 * packet data, of one flow by its flowID.
 */
class TraceDbManager
{
public:

	/**
	 * Constructor of the Trace database manager.
	 * It retrieve requested data form the database.
	 */
	TraceDbManager(std::string databaseFile);

	/**
	 * Destructor.
	 */
	virtual ~TraceDbManager();

	/**
	 * @brief Number of flows of a trace, computed as MAX(Flows.flowID) + 1.
	 * @param traceName name of the trace (Traces.traceName).
	 * @return the number of flows of the trace.
	 */
	uint getNumberOfFlows(std::string traceName);

	/**
	 * @brief Read one column of the Flows table for one flow of a trace, as text.
	 * @param traceName name of the trace (Traces.traceName).
	 * @param flowID identifier of the flow inside the trace (Flows.flowID).
	 * @param field name of the column of the Flows table to read.
	 * @param data receives the value read.
	 * @return the value read (same as data).
	 */
	std::string getFlowData(std::string traceName, int flowID,
			std::string field, std::string& data);

	/**
	 * @brief Read one column of the Flows table for one flow of a trace, as an int.
	 * @param traceName name of the trace (Traces.traceName).
	 * @param flowID identifier of the flow inside the trace (Flows.flowID).
	 * @param field name of the column of the Flows table to read.
	 * @param data receives the value read.
	 * @return the value read (same as data).
	 */
	int getFlowData(std::string traceName, int flowID,
			std::string field, int& data);

	/**
	 * @brief Read one column of the Flows table for one flow of a trace, as an unsigned int.
	 * @param traceName name of the trace (Traces.traceName).
	 * @param flowID identifier of the flow inside the trace (Flows.flowID).
	 * @param field name of the column of the Flows table to read.
	 * @param data receives the value read.
	 * @return the value read (same as data).
	 */
	uint getFlowData(std::string traceName, int flowID,
			std::string field, uint& data);

	/**
	 * @brief Read one column of the Packets table for every packet of one
	 * flow of a trace, converted to int.
	 * @param traceName name of the trace (Traces.traceName).
	 * @param flowID identifier of the flow inside the trace (Flows.flowID).
	 * @param field name of the column of the Packets table to read.
	 * @param dataList list where the values are appended, one per packet,
	 * in the order returned by the database.
	 * @return DATABASE_SQLITE3_SUCCSESS.
	 */
	int getFlowPktData(std::string traceName, int flowID,
			std::string field, std::list<int>& dataList);

	/**
	 * @brief Read one column of the Packets table for every packet of one
	 * flow of a trace, converted to unsigned int.
	 * @param traceName name of the trace (Traces.traceName).
	 * @param flowID identifier of the flow inside the trace (Flows.flowID).
	 * @param field name of the column of the Packets table to read.
	 * @param dataList list where the values are appended, one per packet,
	 * in the order returned by the database.
	 * @return DATABASE_SQLITE3_SUCCSESS.
	 */
	int getFlowPktData(std::string traceName, int flowID,
			std::string field, std::list<uint>& dataList);

	/**
	 * @brief Read one column of the Packets table for every packet of one
	 * flow of a trace, converted to double.
	 * @param traceName name of the trace (Traces.traceName).
	 * @param flowID identifier of the flow inside the trace (Flows.flowID).
	 * @param field name of the column of the Packets table to read.
	 * @param dataList list where the values are appended, one per packet,
	 * in the order returned by the database.
	 * @return DATABASE_SQLITE3_SUCCSESS.
	 */
	int getFlowPktData(std::string traceName, int flowID,
			std::string field, std::list<double>& dataList);

	/**
	 * @brief Read one column of the Packets table for every packet of one
	 * flow of a trace, as text.
	 * @param traceName name of the trace (Traces.traceName).
	 * @param flowID identifier of the flow inside the trace (Flows.flowID).
	 * @param field name of the column of the Packets table to read.
	 * @param dataList list where the values are appended, one per packet,
	 * in the order returned by the database.
	 * @return DATABASE_SQLITE3_SUCCSESS.
	 */
	int getFlowPktData(std::string traceName, int flowID,
			std::string field, std::list<std::string>& dataList);
private:

	/**
	 * Read one column of the Traces table for a trace, as text.
	 * @param traceName name of the trace (Traces.traceName).
	 * @param field name of the column of the Traces table to read.
	 * @param data receives the value read.
	 * @return the value read (same as data).
	 */
	std::string getTraceData(std::string traceName, std::string field,
			std::string& data);

	/**
	 * Read one column of the Traces table for a trace, as an int.
	 * @param traceName name of the trace (Traces.traceName).
	 * @param field name of the column of the Traces table to read.
	 * @param data receives the value read.
	 * @return the value read (same as data).
	 */
	int getTraceData(std::string traceName, std::string field, int& data);

	/**
	 * Read one column of the Traces table for a trace, as an unsigned int.
	 * @param traceName name of the trace (Traces.traceName).
	 * @param field name of the column of the Traces table to read.
	 * @param data receives the value read.
	 * @return the value read (same as data).
	 */
	uint getTraceData(std::string traceName, std::string field, uint& data);

	// members

	DatabaseSqlite3 m_db;
	std::string flowTable = "Flows";
	std::string traceTable = "Traces";
	std::string packetTable = "Packets";

	// private methods
	// Exit with ERROR_GENERAL_IO_ERROR if the trace is not in the Traces table.
	int check_if_trace_exists_or_not_empty(std::string traceName);

};

} // namespace db
} // namespace simitar

#endif /* TRACEDBMANAGER_H_ */
