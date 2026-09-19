#ifndef L_IMAGE_H
#define L_IMAGE_H

#include<vector>
#include<string>
#include<SDL3/SDL.h>

struct pixel_color{
    double r, g , b;
};

class L_image{
    public:
        L_image();
        ~L_image();

        void initialize(const int Sx, const int Sy, SDL_Renderer *renderer);

        void pixel(const int x, const int y, const double red, const double green, const double blue);

        void display();

        int getSx();
        int getSy();

    private:
        Uint32 convert_color(const double red, const double green, const double blue);
        void initTexture();

    private:
        std::vector<pixel_color> framebuffer;
        std::vector<Uint32> uploadBuffer;

        int img_sx, img_sy;

        SDL_Renderer *img_renderer;
        SDL_Texture *img_Texture;
        SDL_Surface *img_surface;
};

#endif