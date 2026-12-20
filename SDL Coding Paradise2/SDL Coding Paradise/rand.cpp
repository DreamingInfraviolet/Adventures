#include "rand.h"


inline double NumberTranslateRange (const double& n, const double& x, const double& y, const double& a, const double& b)
{
	//if (y==x) return 0.;
	return (n-x)/(y-x)*(b-a)+a;
}

int Random (int min, int max)
{
	using namespace std;
	static mt19937 generator;
	uniform_int_distribution<long> dist (min, max);
	generator.seed(chrono::system_clock::now().time_since_epoch().count()+rand()%2000);
	return dist (generator);
}

double limIntMin = (double)std::numeric_limits<int>::min();
double limIntMax = (double)std::numeric_limits<int>::max();

double Random (double min, double max)
{
	using namespace std;
	return (double)NumberTranslateRange (Random (std::numeric_limits<int>::min(), std::numeric_limits<int>::max()), limIntMin, limIntMax, min, max);
}

float Random (float min, float max)
{
	using namespace std;
	return (float)NumberTranslateRange (Random (std::numeric_limits<int>::min(), std::numeric_limits<int>::max()), limIntMin, limIntMax, min, max);
}