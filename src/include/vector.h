#ifndef SVEC_H
#define SVEC_H

#include <stdexcept>
#include <iostream>
#include <iomanip>
#include <math.h>
#include <vector>

template <class T>
class SVec
{
	public:
		SVec();
		
		SVec(int numDims);
		
		SVec(std::vector<T> inputData);
		
		~SVec();	
		
		//returns parameter of vectors
		int GetNumDims() const;
		
		T GetElement(int index) const;
		void SetElement(int index, T value);


		//calc length
		T norm();
		
		SVec<T> Normalized();

        //normalized copy of vector
		void Normalize();
		
		//overloaded operators
		SVec<T> operator+ (const SVec<T> &rhs) const;		
		SVec<T> operator- (const SVec<T> &rhs) const;
		SVec<T> operator* (const T &rhs) const;
		
		//friend functions
		template <class U> friend SVec<U> operator* (const U &lhs, const SVec<U> &rhs);
		
		//static functions
		static T dot(const SVec<T> &a, const SVec<T> &b);
		static SVec<T> cross(const SVec<T> &a, const SVec<T> &b);
		
	private:
		std::vector<T> m_vectorData;
		int m_nDims;
		
};
//def constructor
template <class T>
SVec<T>::SVec()
{
	m_nDims = 0;
	m_vectorData = std::vector<T>();
}

template <class T>
SVec<T>::SVec(int numDims)
{
	m_nDims = numDims;
	m_vectorData = std::vector<T>(numDims, static_cast<T>(0.0));
}

template <class T>
SVec<T>::SVec(std::vector<T> inputData)
{
	m_nDims = inputData.size();
	m_vectorData = inputData;
}

template <class T>
SVec<T>::~SVec()
{
	//empty destructor
}

template <class T>
int SVec<T>::GetNumDims() const
{
	return m_nDims;
}

template <class T>
T SVec<T>::GetElement(int index) const
{
	return m_vectorData[index];
}

template <class T>
void SVec<T>::SetElement(int index, T value)
{
	m_vectorData[index] = value;
}

template <class T>
T SVec<T>::norm()
{
	T cumulativeSum = static_cast<T>(0.0);
	for (int i=0; i<m_nDims; ++i)
		cumulativeSum += (m_vectorData.at(i) * m_vectorData.at(i));
		
	return sqrt(cumulativeSum);
}

template <class T>
SVec<T> SVec<T>::Normalized()
{
	T vecNorm = this->norm();
	
	//normalized version of the vector.
	SVec<T> result(m_vectorData);
	return result * (static_cast<T>(1.0) / vecNorm);
}

//normalize the vector in place.
template <class T>
void SVec<T>::Normalize()
{
	T vecNorm = this->norm();
	
	for (int i=0; i<m_nDims; ++i)
	{
		T temp = m_vectorData.at(i) * (static_cast<T>(1.0) / vecNorm);
		m_vectorData.at(i) = temp;
	}
}
//OVERLOADED OPERATORS
template <class T>
SVec<T> SVec<T>::operator+ (const SVec<T> &rhs) const
{
	//number of dimensions match
	if (m_nDims != rhs.m_nDims)
		throw std::invalid_argument("Dimensions dont match");
	
	SVec<T> resultData (m_nDims);
	for (int i=0; i<m_nDims; ++i)
		resultData.SetElement(i, (m_vectorData.at(i) + rhs.m_vectorData.at(i)));
		
	return resultData;	
}

template <class T>
SVec<T> SVec<T>::operator- (const SVec<T> &rhs) const
{
	if (m_nDims != rhs.m_nDims)
		throw std::invalid_argument("Dimensions dont match");
	
	SVec<T> resultData (m_nDims);
	for (int i=0; i<m_nDims; ++i)
		resultData.SetElement(i, (m_vectorData.at(i) - rhs.m_vectorData.at(i)));
		
	return resultData;	
}

template <class T>
SVec<T> SVec<T>::operator* (const T &rhs) const
{
	//scalar multiplication
	SVec<T> resultData (m_nDims);
	for (int i=0; i<m_nDims; ++i)
		resultData.SetElement(i, (m_vectorData.at(i) * rhs));
		
	return resultData;	
}

template <class T>
SVec<T> operator* (const T &lhs, const SVec<T> &rhs)
{
	//scalar multiplication
	std::vector<T> resultData (rhs.m_nDims);
	for (int i=0; i<rhs.m_nDims; ++i)
		resultData.at(i) = (lhs * rhs.m_vectorData.at(i));
		
	SVec<T> result(resultData);
	return result;	
}


template <class T>
T SVec<T>::dot(const SVec<T> &a, const SVec<T> &b)
{
	//check dimension matchin
	if (a.m_nDims != b.m_nDims)
		throw std::invalid_argument("Dimension should match to calculate");
	
	// Compute the dot product.
	T cumulativeSum = static_cast<T>(0.0);
	for (int i=0; i<a.m_nDims; ++i)
		cumulativeSum += a.m_vectorData.at(i) * b.m_vectorData.at(i);
	
	return cumulativeSum;
}

template <class T>
SVec<T> SVec<T>::cross(const SVec<T> &a, const SVec<T> &b)
{
	if (a.m_nDims != b.m_nDims)
		throw std::invalid_argument("Dimension should match to calculate cross");
	
	//check if dimension number is 3
	if (a.m_nDims != 3)
		throw std::invalid_argument("Only possible for 3 dimensions");
	
	//cross product
	std::vector<T> resultData;
	resultData.push_back((a.m_vectorData.at(1) * b.m_vectorData.at(2)) - (a.m_vectorData.at(2) * b.m_vectorData.at(1)));
	resultData.push_back(-((a.m_vectorData.at(0) * b.m_vectorData.at(2)) - (a.m_vectorData.at(2) * b.m_vectorData.at(0))));
	resultData.push_back((a.m_vectorData.at(0) * b.m_vectorData.at(1)) - (a.m_vectorData.at(1) * b.m_vectorData.at(0)));

	SVec<T> result(resultData);
	return result;
}

#endif