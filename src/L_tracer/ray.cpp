#include "../include/ray.hpp"

SRT::ray::ray(){
    m_point1 = SVec<double>{std::vector<double>{0.0,0.0,0.0}};
    m_point2 = SVec<double>{std::vector<double>{0.0,0.0,1.0}};
}
SRT::ray::ray(const SVec<double> &point1, const SVec<double> &point2)
{    
    m_point1 = point1;
    m_point2 = point2;
    m_lab = m_point2 - m_point1;
}

SVec<double>SRT::ray::GetPoint1() const{
    return m_point1;
}
SVec<double>SRT::ray::GetPoint2()const{
    return m_point2;
}


