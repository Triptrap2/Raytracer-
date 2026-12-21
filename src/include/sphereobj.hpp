#ifndef SPHEREOBJ_H
#define SPHEREOBJ_H

#include "baseobj.hpp"
#include "vector.h"
#include "gtransform.hpp"

namespace SRT{
    class sphereobj : public baseobj{
        public:
            //def const (defines unit sphere at origin)
            sphereobj();

            //override dest
            virtual ~sphereobj() override;

            //override func to test intersections

            virtual bool test_int(const SRT::ray &raycast, SVec<double> &point_of_int, SVec<double> &locNormal, SVec<double> &locColor) override;

    };
}

#endif