#include "../include/scene.hpp"

scene::scene(){
    t_camera.setPosition(SVec<double>{std::vector<double>{0.0,-10.0,0.0}});
    t_camera.setLook(SVec<double>{std::vector<double>{0.0,0.0,0.0}});
    t_camera.setUp(SVec<double>{std::vector<double>{0.0,0.0,1.0}});
    t_camera.setHsize(0.25);
    t_camera.setAspect(16.0/9.0);
    t_camera.UpdateCameraGeometry();
}

bool scene::render(L_image &img){
    int Sx = img.getSx();

    int Sy = img.getSy();

    //loop over each pixel
    SRT::ray camera;
    SVec<double> point_of_int(3);
    SVec<double> locNormal (3);
    SVec<double> locColor (3);
    double facX = 1.0 /(static_cast<double>(Sx) /2.0);
    double facY = 1.0 / (static_cast<double>(Sy) /2.0);
    double mnDist = 1e6;
    double mxDist = 0.0;

    for(int x = 0; x<Sx;++x){
        for(int y = 0; y<Sy;++y){
            //normalize x&y coord
            double normX = (static_cast<double>(x) * facX)  - 1.0;
            double normY = (static_cast<double>(y) * facY) - 1.0;

            //ray generation for pixel
            t_camera.RayGen(normX, normY, camera);

            //test for valid intersection
            bool intvalid = t_sphere.test_int(camera, point_of_int, locNormal, locColor);

            //if valid change color to red
            if(intvalid){
                //dist between cam and intersection point
                double dist = (point_of_int - camera.m_point1).norm();
                if(dist > mxDist){
                    mxDist = dist;
                }
                if(dist < mnDist){
                    mnDist = dist;
                }
                img.pixel(x, y, 255.0 - ((dist-9.0)/0.94605) * 255.0, 0.0,0.0);
            }else{
                img.pixel(x,y,0.0,0.0,0.0);
            }
        }
    }
    std::cout << "Min Distance: " << mnDist << std::endl;
    std::cout << "Max Distance: " << mxDist << std::endl;
    return true;
}

