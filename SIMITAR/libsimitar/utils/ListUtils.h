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
 * @param theList Pointer to the list; it is not modified.
 * @return Most frequent value (the smallest one on ties), or 0 if the list is empty.
 */
template<typename T> T mode(list<T>* theList);

/**
 * @brief Converts a list<T> to a C vector.
 * Converts a list<T> to a C vector.
 * @param theList Pointer to the list to copy.
 * @return Newly allocated array (free it with delete_cvector()), or a null
 *         pointer if the list is empty.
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
 * @param vet1 First C vector.
 * @param vet2 Second C vector.
 * @param size Number of elements to compare.
 * @return True if the first size elements are equal.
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

/**
 * @brief Definition of isEqual(); see the declaration above.
 */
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

/**
 * @brief Definition of vectorC_to_list(); appends the elements of vet to theList.
 */
template<typename T>
inline void vectorC_to_list(list<T>* theList,
		T* vet, int size)
{
	for (int i = 0; i < size; i++)
	{
		theList->push_back(vet[i]);
	}
}

/**
 * @brief Definition of quickSort(); sorts vet[left..right] in place, in ascending order.
 */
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

/**
 * @brief Definition of mode(); copies the list to an array, sorts it and
 * counts runs of equal values.
 */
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

/**
 * @brief Definition of list_to_cvector(); see the declaration above.
 */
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

/**
 * @brief Definition of delete_cvector(); releases the array with delete[].
 */
template<typename T>
inline void delete_cvector(T* c_vet)
{
	delete[] c_vet;
}

} // namespace utils
} // namespace simitar

#endif /* LISTUTILS_H_ */
