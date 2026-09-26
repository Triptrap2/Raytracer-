#include "../include/baseobj.hpp"
#include<math.h>

#define EPSILON 1e-21f;

//def const
SRT::baseobj::baseobj(){}
//def dest
SRT::baseobj::~baseobj(){}

//testing intersections
bool::SRT::baseobj::test_int(const ray &raycast, SVec<double> &point_of_int, SVec<double> &locNormal, SVec<double>&locColor){
    return false;
}

//testing 2 float points to being close to equal
bool::SRT::baseobj::close(const double c1, const double c2){
    return fabs(c1-c2) < EPSILON;
}



