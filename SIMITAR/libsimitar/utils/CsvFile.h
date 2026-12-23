/*
 * CsvFile.h
 *
 *  Created on: 3 de ago de 2017
 *      Author: anderson
 */

#ifndef CSVFILE_H_
#define CSVFILE_H_

#include <iterator>
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>

namespace simitar
{
namespace utils
{

/**
 * @brief One row of a comma-separated file, stored as a vector of cells.
 */
class CSVRow
{
public:
	/**
	 * @brief Returns the cell at the given column.
	 * @param index Zero-based column index (not bounds-checked).
	 * @return Reference to the cell content.
	 */
	std::string const& operator[](std::size_t index) const;

	/**
	 * @brief Returns the number of cells in the row.
	 * @return Number of cells.
	 */
	std::size_t size() const;

	/**
	 * @brief Reads one line from the stream and splits it at commas into cells.
	 * A trailing comma produces a final empty cell.
	 * @param str Input stream.
	 */
	void readNextRow(std::istream& str);

private:
	/**
	 * Cells of the row.
	 */
	std::vector<std::string> m_data;
};

/**
 * @brief Reads the next line of a stream into a CSVRow.
 * @param str Input stream.
 * @param data Row that receives the cells of the line.
 * @return The input stream.
 */
std::istream& operator>>(std::istream& str, CSVRow& data);

/**
 * @brief Input iterator over the rows of a comma-separated stream.
 * A default-constructed iterator marks the end of the stream.
 */
class CSVIterator
{
public:
	/// Iterator category (input iterator).
	typedef std::input_iterator_tag iterator_category;
	/// Type of the elements (CSVRow).
	typedef CSVRow value_type;
	/// Type of the distance between iterators.
	typedef std::size_t difference_type;
	/// Pointer to an element.
	typedef CSVRow* pointer;
	/// Reference to an element.
	typedef CSVRow& reference;

	/**
	 * @brief Builds an iterator over a stream and reads its first row.
	 * @param str Input stream; if it is not in a good state the iterator equals the end iterator.
	 */
	CSVIterator(std::istream& str);

	/**
	 * @brief Builds the end iterator.
	 */
	CSVIterator();

	/**
	 * @brief Reads the next row; at end of stream the iterator becomes the end iterator.
	 * @return Reference to this iterator.
	 */
	// Pre Increment
	CSVIterator& operator++();

	/**
	 * @brief Reads the next row and returns the iterator state before the read.
	 * @return Copy of this iterator before the increment.
	 */
	// Post increment
	CSVIterator operator++(int);

	/**
	 * @brief Returns the current row.
	 * @return Reference to the current row.
	 */
	CSVRow const& operator*() const;

	/**
	 * @brief Gives member access to the current row.
	 * @return Pointer to the current row.
	 */
	CSVRow const* operator->() const;

	/**
	 * @brief Equality: true if both are the same object or both are end iterators.
	 * @param rhs Iterator to compare with.
	 * @return True if equal.
	 */
	bool operator==(CSVIterator const& rhs);

	/**
	 * @brief Inequality, the negation of operator==.
	 * @param rhs Iterator to compare with.
	 * @return True if not equal.
	 */
	bool operator!=(CSVIterator const& rhs);

private:

	std::istream* m_str;
	CSVRow m_row;
};


/**
 * @brief Sequential reader of a comma-separated file, one line at a time.
 */
class CsvFile
{
public:
	/**
	 * @brief Opens the file and reads its first line.
	 * @param filename Path of the CSV file.
	 */
	CsvFile(const char* filename);

	/**
	 * @brief Reopens the file and positions the reader on its first line again.
	 */
	void reset();

	/**
	 * @brief Advances to the next line of the file.
	 * @return True if a line was read, false at end of file.
	 */
	bool next_line();

	/**
	 * @brief Returns a column of the current line.
	 * @param i Zero-based column index.
	 * @return Content of the column, as text.
	 */
	std::string column(uint i);

private:
	std::string _filename;
	CSVIterator _loop;
	std::ifstream _file;

};

} // namespace utils
} // namespace simitar

#endif /* CSVFILE_H_ */
