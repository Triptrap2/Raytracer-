#include "L_image.hpp"
#include "scene.hpp"

L_image::L_image(){
    img_sx = 0;
    img_sy = 0;
    img_renderer = nullptr;
    img_Texture = nullptr;
    img_surface = nullptr;
}

L_image::~L_image(){
    if(img_Texture != nullptr) {
        SDL_DestroyTexture(img_Texture); 
        img_Texture = nullptr;
    }
    if(img_surface != nullptr) SDL_DestroySurface(img_surface);
}

void L_image:: initialize(const int Sx, const int Sy, SDL_Renderer *renderer){
    framebuffer.resize(Sx * Sy);
    uploadBuffer.resize(Sx * Sy);   

    img_sx = Sx;
    img_sy = Sy;

    img_renderer = renderer;

    initTexture();
}

void L_image::pixel(const int x, const int y, const double red, const double green, const double blue){
    pixel_color &p = framebuffer [y* img_sx + x];
    p.r = red;
    p.g = green;
    p.b = blue;
}

int L_image::getSx(){
    return img_sx;
}
int L_image::getSy(){
    return img_sy;
}

void L_image::display()
{
    for (int y = 0; y < img_sy; ++y)
    {
        for (int x = 0; x < img_sx; ++x)
        {
            const pixel_color &p = framebuffer[y * img_sx + x];

            uploadBuffer[y * img_sx + x] = convert_color(p.r, p.g, p.b);
        }
    }

    SDL_UpdateTexture(img_Texture,nullptr,uploadBuffer.data(),img_sx * sizeof(Uint32));

    SDL_RenderTexture(img_renderer,img_Texture,nullptr,nullptr);
}

void L_image::initTexture()
{
    img_Texture = SDL_CreateTexture(img_renderer,SDL_PIXELFORMAT_RGBA8888,SDL_TEXTUREACCESS_STREAMING,img_sx,img_sy);

SDL_Log("Texture = %p", (void*)img_Texture);

if (!img_Texture)
{
    SDL_Log("Texture error: %s", SDL_GetError());
}
}

Uint32 L_image::convert_color(
    const double red,
    const double green,
    const double blue)
{
    Uint8 r = static_cast<Uint8>(red);
    Uint8 g = static_cast<Uint8>(green);
    Uint8 b = static_cast<Uint8>(blue);

    return (r << 24) | (g << 16) | (b << 8) | 255u;
}