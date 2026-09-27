#include "../include/camera.hpp"
#include "../include/ray.hpp"
#include <math.h>

SRT::camera::camera(){
    //def cons
    m_cameraPosition = SVec<double> {std::vector<double> {0.0, -10.0, 0.0}};
    m_cameraLook = SVec<double> {std::vector<double> {0.0,0.0,0.0}};
    m_cameraUp = SVec<double>{std::vector<double> {0.0,0.0,1.0}};
    m_cameraLength = 1.0;
    m_cameraAspect = 1.0;
}

void SRT::camera::camera::setPosition(const SVec<double> &newPosition){
    m_cameraPosition = newPosition;
}

void SRT::camera::camera::setLook(const SVec<double> &newLook){
    m_cameraLook = newLook;
}
void SRT::camera::camera::setUp(const SVec<double> &UpVec){
    m_cameraUp = UpVec;
}

void SRT::camera::camera::setLength(double newLength){
    m_cameraLength = newLength;
}
void SRT::camera::camera::setHsize(double newHSize){
    m_cameraHsize = newHSize;
}
void  SRT::camera::camera::setAspect(double newAspect){
    m_cameraAspect = newAspect;
}

//return stats
SVec<double> SRT::camera::GetPosition(){
    return m_cameraPosition;
}
SVec<double> SRT::camera::GetLook(){
    return m_cameraLook;
}
SVec<double> SRT::camera::GetUp(){
    return m_cameraUp;
}
double SRT::camera::GetLength(){
    return m_cameraLength;
}
double SRT::camera::GetHsize(){
    return m_cameraHsize;
}
double SRT::camera::GetAspect(){
    return m_cameraAspect;
}
SVec<double> SRT::camera::GetU(){
    return m_projectionScreenU;
}
SVec<double> SRT::camera::GetV(){
    return m_projectionScreenV;
}
SVec<double> SRT::camera::GetCentre(){
    return m_projectionCentre;
}

//camera geometry

void SRT::camera::UpdateCameraGeometry(){
    //vec camera -> lookat
    m_alignVector = m_cameraLook - m_cameraPosition;
    m_alignVector.Normalize();

    //U & V calc
    m_projectionScreenU = SVec<double>::cross(m_alignVector, m_cameraUp);
    m_projectionScreenU.Normalize();
    m_projectionScreenV = SVec<double>::cross(m_projectionScreenU, m_alignVector);
    m_projectionScreenV.Normalize();

    //centre of screen
    m_projectionCentre = m_cameraPosition + (m_cameraLength*m_alignVector);
    
    //update u&v to match size&aspect
    m_projectionScreenU = m_projectionScreenU* m_cameraHsize;
    m_projectionScreenV = m_projectionScreenV *(m_cameraHsize/m_cameraAspect);

}

bool SRT::camera::RayGen(float screen_x, float screen_y, SRT::ray &camera_ray){
    //calc screen point
    SVec<double> screenWorldP1 = m_projectionCentre + (m_projectionScreenU*screen_x);
    SVec<double> screenWorldCoord = screenWorldP1 + (m_projectionScreenV * screen_y);

    //compute ray with points and camera position
    camera_ray.m_point1 = m_cameraPosition;
    camera_ray.m_point2 = screenWorldCoord;
    camera_ray.m_lab = screenWorldCoord - m_cameraPosition;
    return true;
}