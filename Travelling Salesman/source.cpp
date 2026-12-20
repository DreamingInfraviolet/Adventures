#include <iostream>
#include <string>
#include <stdio.h>
#include <sstream>
#include <vector>
#include <algorithm>
#include <thread>
#include <mutex>
#include <future>
#include "matrixd.h"

using namespace std;
using namespace math;

#include "rand.h"
#include "town.h"
vector<Town*> gtowns;
#include "util.h"
#include "approaches.h"



//adds preference for closer towns
struct Organism_Primitive_2 : public Organism_Primitive
{
	//Chromosome chromosome;
	//mutable bool needsUpdating;
	//mutable float performance;

	vector<Town*> townsByDistance;

	Organism_Primitive_2()
	{
		//randomly initialise chromosome
		chromosome.resize(gtowns.size());
		for(size_t i = 0; i < chromosome.size(); ++i)
			chromosome[i]=rand(0, gtowns.size()-1);

		needsUpdating = true;
		performance = 0.f;
	}

	virtual void mutate()
	{
		needsUpdating = true;
		for(size_t i = 0; i < chromosome.size(); ++i)
		{
			if(rand(0,PRIMITIVE_MUTATION_RATE_INVERSE)==0)
			{
				//Mutate gene:
				//chromosome[i] = gtowns[chromosome[i]]->townsByDistance[(rand(0,
				//	townsByDistance.size())*townsByDistance.size())%townsByDistance.size()]->id()-1;
			}
		}
	}

	virtual vector<Town*> applyToTowns() const
	{
		vector<Town*> out = gtowns;
		for(size_t i = 0; i < out.size()-1; ++i)
			swap(out[chromosome[i]], out[chromosome[i+1]]);
		return out;
	}

};






#include "mainfunc.h"