#include "scene.hpp"


scene::scene(){

}

bool scene::render(L_image &img){
    int Sx = img.getSx();

    int Sy = img.getSy();

    for(int x = 0; x<Sx;++x){
        for(int y = 0; y<Sy;++y){
            double red = (static_cast<double>(x)/static_cast<double>(Sx) * 255.0);
            double green = (static_cast<double>(y)/static_cast<double>(Sy) * 255.0);
            img.pixel(x,y,red, green, 0.0);
        }
    }
    return true;
}

