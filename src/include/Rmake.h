#ifndef RMAKE_H
#define RMAKE_H

#include<SDL3/SDL.h>
#include "L_image.hpp"
#include "scene.hpp"
#include "camera.hpp"

class Rmake{
    public:
        L_image img;
        Rmake();
        int _exec();
        bool _Init();
        void _event(SDL_Event *event);
        void _loop();
        void _render();
        void _exit();
    private:
        void printVec(const SVec<double> &inputVec);

    private:

        scene p_scene;

        //L_image img;
        bool runs;
        SDL_Window *window;
        SDL_Renderer *renderer;
};


#endif