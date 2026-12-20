#ifndef RENDERDRAK
#define RENDERDRAK


#include "CImg.h"
#include "MathDrak.h"
#include "VectorDrak.h"
using namespace cimg_library;

void Renderer (int height,int  width) 
{



CImg<unsigned char>  theImage(width,height,1,3,1);    // create image size width x height x 1,3 channels (RGB) default colour white


Vertice Camera (0, 0, 0);

Ray CameraRay (0, 0, 0, 0, 1, 0);

long double NearPlaneDistance = 1;
long double NearPlaneHeight = 2;
long double NearPlaneWidth = 2.4;



long double MovingIntervalX = atangent (NearPlaneHeight / (height * NearPlaneDistance));
long double RayAngleX = -(atangent ((NearPlaneWidth/2) / NearPlaneDistance)); //-1 to compensate for code looping.

long double MovingIntervalY = atangent (NearPlaneWidth / (width * NearPlaneDistance));
long double RayAngleY = atangent ((NearPlaneHeight/2) / NearPlaneDistance);

long double u; //Test stuff for hit detection.
long double v;

//Main Loop:
////////////////////////////////////////////////////////////////////////////////////////////////////////
for (int y = 0; y < height; y ++)
{
CameraRay.direction [2] = RayAngleY; //Set ray direction y (difference in axis, so z is set in reality to compensate).

for (int i = 0; i < width; i++) 
{
CameraRay.direction [0] = RayAngleX;
//Do stuff.



theImage (i, y, 1) = 255;






//

RayAngleX += MovingIntervalX; //Move ray right.
}
RayAngleY -= MovingIntervalY; //Moves ray down.

CImgDisplay main_disp(theImage); // display it for each y change.
}

////////////////////////////////////////////////////////////////////////////////////////////////////////





}


#endif