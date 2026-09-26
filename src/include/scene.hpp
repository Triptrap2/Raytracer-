#ifndef SCENE_H
#define SCENE_H

#include<vector>
#include<SDL3/SDL.h>
#include "L_image.hpp"
#include "camera.hpp"
#include "sphereobj.hpp"

class scene{
    public:
        scene();

        bool render(L_image &img);

    private:
        
    private:
        //cam used
        SRT::camera t_camera;
        //sphere
        SRT::sphereobj t_sphere;
};



#endif