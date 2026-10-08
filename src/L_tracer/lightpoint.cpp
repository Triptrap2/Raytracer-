#include "lightpoint.hpp"
#include "light.hpp"

SRT::lightpoint::lightpoint(){
    m_color = SVec<double> { std::vector<double> { 1.0,1.0,1.0 }};
    m_intensity = 1.0;
}

SRT::lightpoint::~lightpoint(){}

bool SRT::lightpoint::calclight(    const SVec<double> &point_of_int, const SVec<double> &locNormal, const std:: vector<std::shared_ptr<SRT::baseobj>> &m_obj, 
                                    const std::shared_ptr<SRT::baseobj> &currObj, SVec<double> &color,
                                    double &intensity){
    //vector point to the light from intersection point
    SVec<double> dir_light = m_loc - point_of_int;
    dir_light.Normalize();

    //starting point
    SVec<double> s_point = point_of_int;

    //angle betn light ray vector and local normal(unit vector)
    double theta = acos(SVec<double>::dot(locNormal, dir_light));

    //no light computation if normal is away from light source
    if(theta > 1.5708){
        //no light
        color = m_color;
        intensity = 0.0;
        return false;
    }else{
        color = m_color;
        intensity = m_intensity * (1.0 - (theta / 1.5708));
        return true;
    }
    
}