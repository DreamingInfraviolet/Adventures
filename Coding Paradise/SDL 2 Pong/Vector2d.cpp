#include <math.h>
#include <SDL2/SDL.h>
#include "vector2d.h"

Vector2d::Vector2d () {x=0; y=0;}
Vector2d::Vector2d (double x_, double y_) {x=x_; y=y_;}
Vector2d Vector2d::operator + (Vector2d a) {return Vector2d (x+a.x, y+a.y);}
Vector2d Vector2d::operator + (double a) {return Vector2d (x+a, y+a);}
Vector2d Vector2d::operator - (Vector2d a) {return Vector2d (x-a.x, y-a.y);}
Vector2d Vector2d::operator - (double a) {return Vector2d (x-a, y-a);}
Vector2d Vector2d::operator * (Vector2d a) {return Vector2d (x*a.x, y*a.y);}
Vector2d Vector2d::operator * (double a) {return Vector2d (x*a, y*a);}
Vector2d Vector2d::operator / (double a) {return Vector2d (x/a, y/a);}
void Vector2d ::normalise () {double len = sqrt (x*x+y*y); x/=len; y/=len;}
double Vector2d::length () {return sqrt (x*x+y*y);}
double Vector2d::lengthSquared () {return x*x+y*y;}