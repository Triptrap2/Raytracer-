#ifndef BASEOBJ_H
#define BASEOBJ_H

#include "vector.h"
#include "ray.hpp"
#include "gtransform.hpp"

namespace SRT{
    class baseobj{
        public:
            //const & dest
            baseobj();
            virtual ~baseobj();

            //func for testing intersections
            virtual bool test_int(const ray &raycast, SVec<double> &point_of_int, SVec<double> &locNormal, SVec<double> &locColor);

            //func to set transform matrix

            void SetTransformMatrix(const SRT::gtfm &transformMatrix){
                m_transformMatrix = transformMatrix;
            }
            //func for testing 2 points being equal

            bool close(const double c1, const double c2);

            SVec<double> s_baseColor {3};

            //gtransform applied to obj
            SRT::gtfm m_transformMatrix;
    };
}

#endif