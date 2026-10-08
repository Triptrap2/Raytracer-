#include "light.hpp"

SRT::light::light(){}
SRT::light::~light(){}

bool SRT::light::calclight( const SVec<double> &point_of_int, const SVec<double>&locNormal, 
                            const std::vector<std::shared_ptr<SRT::baseobj>>&m_obj, const std::shared_ptr<SRT::baseobj>&currObj,
                            SVec<double>&color, double &intensity){
    return false;
}