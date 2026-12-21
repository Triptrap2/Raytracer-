#include "sphereobj.hpp"
#include <cmath>

// def const
SRT::sphereobj::sphereobj(){}
//def dest
SRT::sphereobj::~sphereobj(){}

bool SRT::sphereobj::test_int(const SRT::ray &raycast, SVec<double>&point_of_int, SVec<double>&locNormal, SVec<double>&locColor){
    //cpy ray and apply backward transform

    SRT::ray bwd_ray = m_transformMatrix.apply(raycast, SRT::bwd_tfm);
    //vals of a,b,c
    SVec<double> vhat = bwd_ray.m_lab;
    vhat.Normalize();

    //a = sq of magnitude of direction of raycast as its a unit vector therefore a is always 1

    //calc b
    double b = 2.0 * SVec<double>::dot(bwd_ray.m_point1, vhat);
    //calc c
    double c = SVec<double>::dot(bwd_ray.m_point1, bwd_ray.m_point1) - 1.0;

    double testint = (b*b) - 4.0 *c;

    SVec<double> intpoint;

    if(testint > 0.0){
        double sqrtnum = sqrtf(testint);
        double t1 = (-b + sqrtnum) / 2.0;
        double t2 = (-b - sqrtnum)/2.0;

        //if t1 or t2 are neg then its behind cam
        if(t1 < 0.0 || t2 < 0.0){
            return false;
        }else{
            //calc which intersection point is close to cam
            if(t1 < t2){
                intpoint = bwd_ray.m_point1 + (vhat * t1);
            }
            else{
                intpoint = bwd_ray.m_point1 + (vhat * t2);
            }
            //transform in world coordinates
            point_of_int = m_transformMatrix.apply(intpoint, SRT::fwd_tfm);

            //calc locNormal 
            SVec<double> objOrigin = SVec<double>{std::vector<double>{0.0,0.0,0.0}};
            SVec<double> newObjOrigin = m_transformMatrix.apply(objOrigin, SRT::fwd_tfm);
            locNormal = point_of_int - newObjOrigin;
            locNormal.Normalize();

            //return base color
            locColor = s_baseColor;
        }
        return true;
    }else{
        return false;
    }
}