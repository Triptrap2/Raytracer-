#ifndef LIGHT_H
#define LIGHT_H

#include<memory>
#include "vector.h"
#include "ray.hpp"
#include "baseobj.hpp"

namespace SRT{
    class light{
        public:
            light();
            virtual ~light();

            virtual bool calclight(const SVec<double> &point_of_int, const SVec<double>&locNormal, const std::vector<std::shared_ptr<SRT::baseobj>> &m_obj, 
                                const std::shared_ptr<SRT::baseobj>&currObj, SVec<double> &color, double &intensity);
        
        public:
            SVec<double> m_color{3};
            SVec<double> m_loc {3};
            double m_intensity;
    };
}
#endif