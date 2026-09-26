#include "Rmake.h"
#include "scene.hpp"
#include "../include/vector.h"

Rmake::Rmake(){
    runs = true;
    window = nullptr;
    renderer = nullptr;
}

bool Rmake::_Init()
{
    SDL_Log("_Init called");

    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return false;
    }

    window = SDL_CreateWindow("Raytracer",1280,720,SDL_WINDOW_HIGH_PIXEL_DENSITY);

    if (!window)
    {
        SDL_Log("Window creation failed: %s", SDL_GetError());
        SDL_Quit();
        return false;
    }

    renderer = SDL_CreateRenderer(window, nullptr);

    if (!renderer)
    {
        SDL_Log("Renderer creation failed: %s", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return false;
    }

    img.initialize(1280, 720, renderer);

    SDL_SetRenderDrawColor(renderer, 0,0,0,0);
    SDL_RenderClear(renderer);

    p_scene.render(img);

    img.display();

    SDL_RenderPresent(renderer);

    /*
    //cam class
    SRT::camera test;
    test.setPosition(SVec<double>(std::vector<double>{0.0,0.0,0.0}));
    test.setLook(SVec<double>(std::vector<double>{0.0,3.0,0.0}));
    test.setUp(SVec<double>(std::vector<double>{0.0,0.0,1.0}));
    test.setHsize(1.0);
    test.setLength(1.0);
    test.setAspect(1.0);
    test.UpdateCameraGeometry();

    //disp cam vectors
    auto CentreScreen = test.GetCentre();
    auto screenU = test.GetU();
    auto screenV = test.GetV();

    //disp terminal
    std::cout << "Camera Centre:" << std::endl;
    printVec(CentreScreen);
    std::cout << "\nCamera U vector: " << std::endl;
    printVec(screenU);
    std::cout << "\nCamera V vector:"  << std::endl;
    printVec(screenV);
    */
    return true;
}

int Rmake::_exec(){
    SDL_Event event;
    if(!_Init()){
        return -1;
    }
    while(runs){
        while(SDL_PollEvent(&event) != 0){
            _event(&event);
        }
        _loop();
        _render();
    }
    return 0;
}
void Rmake::_event(SDL_Event *event){
    if(event->type == SDL_EVENT_QUIT) runs = false;
}
void Rmake::_loop(){

}
void Rmake::_render()
{
    /*(SDL_RenderClear(renderer);

    p_scene.render(img);

    img.display();

    SDL_RenderPresent(renderer);*/


}
void Rmake::_exit(){
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    window = nullptr;
    SDL_Quit();
}

//private 

void Rmake::printVec(const SVec<double> &inputVec){
    int rows =inputVec.GetNumDims();
    for(int row = 0; row<rows; ++row){
        std::cout <<std::fixed << std::setprecision(3) << inputVec.GetElement(row) <<std::endl;
    }
}

















