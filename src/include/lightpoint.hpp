#ifndef LIGHTPOINT_H
#define LIGHTPOINT_H
#include "light.hpp"
namespace SRT{
    class lightpoint : public light{
        public:
            lightpoint();
            virtual ~lightpoint() override;
            virtual bool calclight( const SVec<double> &point_of_int, const SVec<double> &locNormal, const std:: vector<std::shared_ptr<SRT::baseobj>> &m_obj, 
                                    const std::shared_ptr<SRT::baseobj> &currObj, SVec<double> &color,
                                    double &intensity) override;                                   
    };
}
#endif