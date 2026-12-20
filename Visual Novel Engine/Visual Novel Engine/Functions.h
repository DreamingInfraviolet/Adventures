#pragma once
#include <set>
#include <string>
namespace Functions
{
	double pow_func(double a, double b);

	long random_func(long a, long b);
	double random_func(double a, double b);

	std::set<std::string> functions = { "pow", "random" };
}
