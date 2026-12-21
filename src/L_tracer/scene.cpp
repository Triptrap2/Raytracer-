#include "../include/scene.hpp"

scene::scene(){
    t_camera.setPosition(SVec<double>{std::vector<double>{0.0,-10.0,0.0}});
    t_camera.setLook(SVec<double>{std::vector<double>{0.0,0.0,0.0}});
    t_camera.setUp(SVec<double>{std::vector<double>{0.0,0.0,1.0}});
    t_camera.setHsize(0.25);
    t_camera.setAspect(16.0/9.0);
    t_camera.UpdateCameraGeometry();

    //create sphere
    m_obj.push_back(std::make_shared<SRT::sphereobj>(SRT::sphereobj()));
    m_obj.push_back(std::make_shared<SRT::sphereobj>(SRT::sphereobj()));
    m_obj.push_back(std::make_shared<SRT::sphereobj>(SRT::sphereobj()));

    //modify objects
    SRT::gtfm test1, test2, test3;
    test1.set_tfm(SVec<double>{std::vector<double>{-1.5,0.0,0.0}}, SVec<double>{std::vector<double>{0.0,0.0,0.0}},SVec<double>{std::vector<double>{0.5,0.5,0.75}});
    test2.set_tfm(SVec<double>{std::vector<double>{0.0,0.0,0.0}}, SVec<double>{std::vector<double>{0.0,0.0,0.0}},SVec<double>{std::vector<double>{0.75,0.75,0.75}});
    test3.set_tfm(SVec<double>{std::vector<double>{1.5,0.0,0.0}}, SVec<double>{std::vector<double>{0.0,0.0,0.0}},SVec<double>{std::vector<double>{0.5,0.33,0.75}});

    m_obj.at(0) -> SetTransformMatrix(test1);
    m_obj.at(1) -> SetTransformMatrix(test2);
    m_obj.at(2) -> SetTransformMatrix(test3);

    m_obj.at(0) -> s_baseColor = SVec<double>{std::vector<double>{0.0,0.0,225.0}};
    m_obj.at(1) -> s_baseColor = SVec<double>{std::vector<double>{0.0,128.0,0.0}};
    m_obj.at(2) -> s_baseColor = SVec<double>{std::vector<double>{255.0,0.0,0.0}};
    //create light source

    m_light.push_back(std::make_shared<SRT::lightpoint> (SRT::lightpoint()));
    m_light.at(0) -> m_loc = SVec<double> {std::vector<double> {5.0,-10.0,-5.0}};
    m_light.at(0)-> m_color  = SVec<double>{std::vector<double> {255.0,255.0,255.0}};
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
            
            //test intersection for all obj in scene
            for(auto currentobj : m_obj){
                bool intvalid = currentobj -> test_int(camera, point_of_int, locNormal, locColor);
                //if valid change color to red
                if(intvalid){
                    //hardcoded light source
                    double intensity;
                    SVec<double> color {3};
                    bool validlight = false;
                    for(auto currlight : m_light){
                        validlight = currlight -> calclight(point_of_int, locNormal, m_obj, currentobj, color, intensity);
                    }
                    //dist between cam and intersection point
                    double dist = (point_of_int - camera.m_point1).norm();
                    if(dist > mxDist){
                        mxDist = dist;
                    }
                    if(dist < mnDist){
                        mnDist = dist;
                    }
                    /*img.pixel(x, y, 255.0 - ((dist-9.0)/0.94605) * 255.0, 0.0,0.0);
                    }else{
                        img.pixel(x,y,0.0,0.0,0.0);
                    }*/
                    if(validlight){
                        //img.pixel(x,y,255.0*intensity, 0.0,0.0);
                        img.pixel(x,y,locColor.GetElement(0) * intensity, locColor.GetElement(1) * intensity, locColor.GetElement(2)* intensity);
                    }else{
                        img.pixel(x,y,0.0,0.0,0.0);
                    }
                }
            //test for valid intersection
            //bool intvalid = t_sphere.test_int(camera, point_of_int, locNormal, locColor);
            }
        }
    }
    std::cout << "Min Distance: " << mnDist << std::endl;
    std::cout << "Max Distance: " << mxDist << std::endl;
    return true;
}

