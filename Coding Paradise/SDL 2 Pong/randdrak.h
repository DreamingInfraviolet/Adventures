#pragma once
#include <random>
#include <chrono>
#include <limits>
int _MTRandom (int min, int max);
//Translates a number from one range to another.(range [x,y] to [a,b])
double NumberTranslateRange (const double& n, const double& x, const double& y, const double& a, const double& b);
int Random(int min, int max);
double Random (const double min, const double max);