/*
 * ListUtils.h
 *
 * Function templates on lists and C vectors, shared by the analyzer and the
 * model fitting. They were member templates of DataProcessor.
 */

#ifndef LISTUTILS_H_
#define LISTUTILS_H_

#include <list>

namespace simitar
{
namespace utils
{

using std::list;

/**
 * @brief
 * Take as input a vector <T> vet[], its first and last position to be
 * sorted. After the execution vet[] will be sorted.
 *
 * @param vet C vector
 * @param left fist position of the C vector to be sorted, usually 0.
 * @param right last position of the C vector to be sorted, usually size-1;
 */
template<typename T> void quickSort(T* vet, int left, int right);

/**
 * @brief
 * Evaluate the mode (the most frequent value) of a list list<T>
 *
 * @param theList
 * @return
 */
template<typename T> T mode(list<T>* theList);

/**
 * @brief Converts a list<T> to a C vector.
 * Converts a list<T> to a C vector.
 * @param theList
 * @return
 */
template<typename T> T* list_to_cvector(list<T>* theList);

/**
 * @brief Delete a C vector
 * @param c_vet pointer to the C vector
 */
template<typename T> void delete_cvector(T* c_vet);

/**
 * @brief Compare two C vectors T.
 * Compare two C vectors of types T. If they are equal, returns "true". If
 * they are not, returns "false".
 *
 * @param vet1
 * @param vet2
 * @param size
 * @return
 */
template<typename T> bool isEqual(const T* vet1, const T* vet2,
		const int size);
/**
 * \brief convert a C vector T to a list<T>
 *
 * @param theList pointer to an empty list
 * @param vet pointer to a C vector
 * @param size size of the C vector
 */
template<typename T> void vectorC_to_list(list<T>* theList, T* vet,
		int size);

template<typename T>
inline bool isEqual(const T* vet1, const T* vet2,
		const int size)
{
	for (int i = 0; i < size; i++)
	{
		if (vet1[i] != vet2[i])
		{
			return (false);
		}
	}

	return (true);
}

template<typename T>
inline void vectorC_to_list(list<T>* theList,
		T* vet, int size)
{
	for (int i = 0; i < size; i++)
	{
		theList->push_back(vet[i]);
	}
}

template<typename T>
inline void quickSort(T* vet, int left, int right)
{
	int p = left;
	int i = 0;
	T ch = 0;
	int j = 0;

	for (i = left + 1; i <= right; i++)
	{
		j = i;
		if (vet[j] < vet[p])
		{
			ch = vet[j];
			while (j > p)
			{
				vet[j] = vet[j - 1];
				j--;
			}
			vet[j] = ch;
			p++;
		}
	}
	if (p - 1 >= left)
		quickSort(vet, left, p - 1);
	if (p + 1 <= right)
		quickSort(vet, p + 1, right);
}

template<typename T>
inline T mode(list<T>* theList)
{
	T* vet;
	int listSize = theList->size();
	int i = 0;
	T candidate = 0;
	T prev = 0;
	int counter = 0;
	int largerCounter = 0;
	T mode = 0;
	vet = new T[listSize];

	if (listSize == 0)
	{
		return (0);
	}

	i = 0;

	for (typename list<T>::iterator it = theList->begin(); it != theList->end();
			it++)
	{
		vet[i] = *it;
		i++;
	}

	quickSort(vet, 0, listSize - 1);

	prev = vet[0];
	largerCounter = 0;
	for (i = 0; i < listSize; i++)
	{
		candidate = vet[i];
		if (candidate == prev)
		{
			counter++;
			if (counter > largerCounter)
			{
				largerCounter = counter;
				mode = vet[i];
			}
		}
		else
			counter = 1;

		prev = vet[i];
	}

	delete[] vet;

	return (mode);
}

template<typename T>
inline T* list_to_cvector(list<T>* theList)
{
	int listSize = theList->size();
	T* vet;
	int i = 0;

	vet = new T[listSize];
	if (listSize == 0)
	{
		return (0);
	}

	i = 0;
	for (typename list<T>::iterator it = theList->begin(); it != theList->end();
			it++)
	{
		vet[i] = *it;
		i++;
	}

	return (vet);
}

template<typename T>
inline void delete_cvector(T* c_vet)
{
	delete[] c_vet;
}

} // namespace utils
} // namespace simitar

#endif /* LISTUTILS_H_ */
