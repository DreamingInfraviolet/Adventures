#include <randdrak.h>
#include <SDL2/SDL.h>
using namespace std;

int _MTRandom (int min, int max)
{
	using namespace std;
	static mt19937 generator;
	uniform_int_distribution<int> dist (min, max);
	generator.seed (chrono::system_clock::now().time_since_epoch().count());
	return dist(generator);
}

//Translates a number from one range to another.(range [x,y] to [a,b])
double NumberTranslateRange (const double& n, const double& x, const double& y, const double& a, const double& b)
{
	if (y==x) return 0.;
	return (n-x)/(y-x)*(b-a)+a;
}
int Random(int min, int max)
{
	return _MTRandom (min,max);
}

double Random (const double min, const double max)
{
	return NumberTranslateRange(_MTRandom (numeric_limits<int>::min(), numeric_limits<int>::max()), numeric_limits<int>::min(), numeric_limits<int>::max(), min, max);
}
