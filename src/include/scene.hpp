#ifndef SCENE_H
#define SCENE_H

#include <memory>
#include<vector>
#include<SDL3/SDL.h>
#include "L_image.hpp"
#include "camera.hpp"
#include "sphereobj.hpp"
#include "lightpoint.hpp"

class scene{
    public:
        scene();

        bool render(L_image &img);

    private:
        
    private:
        //cam used
        SRT::camera t_camera;
        
        std::vector<std::shared_ptr<SRT::baseobj>> m_obj;

        std::vector<std::shared_ptr<SRT::light>> m_light;
};



#endif