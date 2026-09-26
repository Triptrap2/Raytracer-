#ifndef RAY_H
#define RAY_H

#include "vector.h"

namespace SRT
{
    class ray{
        public:
            ray(); 
            ray(const SVec<double> &point1,const SVec<double> &point2);
            SVec<double> GetPoint1() const;
            SVec<double> GetPoint2() const;

        public:
            SVec<double> m_point1{3};
            SVec<double> m_point2{3};
            SVec<double> m_lab{3};
    };
}

#endif