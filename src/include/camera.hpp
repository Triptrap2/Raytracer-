#ifndef CAMERA_H
#define CAMERA_H

#include "vector.h"
#include "ray.hpp"

namespace SRT{
    class camera{
        public:
        //def constructor
        camera();

        //set parameters
        void setPosition(const SVec<double> &newPosition);
        void setLook(const SVec<double> &newLook);
        void setUp (const SVec<double> &upVec);
        void setHsize(double newSize);
        void setLength (double newLength);
        void setAspect(double newAspect);

        //return parameters
        SVec<double> GetPosition();
        SVec<double> GetLook();
        SVec<double> GetUp();
        SVec<double> GetU();
        SVec<double> GetV();
        SVec<double> GetCentre();
        double GetLength();
        double GetHsize();
        double GetAspect();

        //generate ray
        bool RayGen (float screen_x, float screen_y, SRT::ray &camera_ray);

        //update camera geometry
        void UpdateCameraGeometry();

        private:
            SVec<double> m_cameraPosition{3};
            SVec<double> m_cameraLook{3};
            SVec<double> m_cameraUp{3};
            double m_cameraLength;
            double m_cameraHsize;
            double m_cameraAspect;

            SVec<double> m_alignVector{3};
            SVec<double> m_projectionScreenU{3};
            SVec<double> m_projectionScreenV{3};
            SVec<double> m_projectionCentre{3};
    };
}

#endif