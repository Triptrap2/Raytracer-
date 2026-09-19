#include "../include/ray.hpp"

SRT::ray::ray(const SVec<double> &point1, const SVec<double> &point2)
{    
    m_point1 = point1;
    m_point2 = point2;
    m_lab = m_point2 - m_point1;
}

SVec<double>SRT::ray::ray::GetPoint1() const{
    return m_point1;
}
SVec<double>SRT::ray::ray::GetPoint2()const{
    return m_point2;
}


