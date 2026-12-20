


////////////////////////////////////////////////////////////////////////////////////////


vector<Town*> findArrangement_JumpToClosest(unsigned startingTown=0)
{
	vector<Town*> out;

	out.reserve(gtowns.size());
	out.push_back(gtowns[startingTown]);

	vector<Town*> available = gtowns;
	available.erase(available.begin()+startingTown);

	while(available.size())
	{
		size_t index = out.back()->findClosestIndex(available);
		out.push_back(available[index]);
		available.erase(available.begin()+index);
	}

	return out;
}


////////////////////////////////////////////////////////////////////////////////////////


vector<Town*> findArrangement_JumpToClosest_TryAllStartingPoints()
{
	vector<Town*> bestSolution = findArrangement_JumpToClosest(0);
	float bestDistance = findTotalDistance(bestSolution);

	for(size_t i = 1; i < gtowns.size(); ++i)
	{
		vector<Town*> solution = findArrangement_JumpToClosest(i);

		float distance = findTotalDistance(solution);
		if(distance < bestDistance)
		{
			bestSolution = solution;
			bestDistance = distance;
		}
	}


	return bestSolution;
}


////////////////////////////////////////////////////////////////////////////////////////



//For each x[i] in the array, swap with x[Chromosome[i]]
typedef vector<int> Chromosome;


#define PRIMITIVE_MUTATION_RATE_INVERSE 1000

struct Organism_Primitive
{
	Chromosome chromosome;
	mutable bool needsUpdating;
	mutable float performance;

	Organism_Primitive()
	{
		//randomly initialise chromosome
		chromosome.resize(gtowns.size());
		for(size_t i = 0; i < chromosome.size(); ++i)
			chromosome[i]=rand(0, gtowns.size()-1);

		needsUpdating = true;
		performance = 0.f;
	}

	bool operator < (const Organism_Primitive& o) const
	{
		return findPerformance()<o.findPerformance();
	}


	float findPerformance() const
	{
		if(needsUpdating)
			{
				needsUpdating=false;
				return performance = 1.f/(1.f+findTotalDistance(applyToTowns()));
			}
		else
			return performance;
	}


	//Apples its internal state to a town list
	virtual vector<Town*> applyToTowns() const
	{
		vector<Town*> out = gtowns;
		for(size_t i = 0; i < out.size(); ++i)
			swap(out[i], out[chromosome[i]]);
		return out;
	}

	virtual void mutate()
	{
		needsUpdating = true;
		for(size_t i = 0; i < chromosome.size(); ++i)
		{
			if(rand(0,PRIMITIVE_MUTATION_RATE_INVERSE)==0)
			{
				//Mutate gene:

				if(rand(0,1))
					chromosome[i] = (chromosome[i]+gtowns.size()-1) % gtowns.size();
				else
					chromosome[i] = (chromosome[i]+gtowns.size()+1) % gtowns.size();
			}
		}
	}
};




template <class Org>
vector<Town*> findArrangement_Evolution_Primitive(size_t generations, size_t organismCount, size_t topToKeep)
{
	static mutex mx;
	static int _id = 0;
	int id = _id;
	++_id;

	vector<Org> organisms;
	organisms.resize(organismCount);

	if(id==0)
	{
		cout<<"Running genetic simulation... \n";
		cout<<"Format: id:(percentage completed, best answer);\n";
	}
 

	for(size_t i = 0; i < generations; ++i)
	{
		//take the best half
		sort(organisms.rbegin(), organisms.rend());
		vector<Org> best (organisms.begin(), organisms.begin()+topToKeep);

		//Update organisms
		organisms = best;
		organisms.resize(organismCount);

		if(i%1000==0)
		{
			lock_guard<mutex> lock (mx);
			Org& bestOne = best.front();
			cerr<<id<<":("<<(float(i)/generations*100.f)<<", "<<findTotalDistance(organisms.front().applyToTowns())<<"); ";
		}
	}

	//Get best solution:
	sort(organisms.begin(), organisms.end());
	return organisms.back().applyToTowns();
};

template <class Org>
vector<Town*>  findArrangement_Evolution_Primitive_Multithreaded(size_t generations, size_t organismCount, size_t topToKeep, size_t noOfSimulations=4)
{
	vector<future<vector<Town*> > > futures;

	for(size_t i = 0; i < noOfSimulations; ++i)
		futures.push_back(async(launch::async, findArrangement_Evolution_Primitive<Org>, generations, organismCount, topToKeep) );

	//Quit threads and find best:
	vector<Town*> bestAnswer = futures[0].get();
	float bestDistance = findTotalDistance(bestAnswer);

	for(size_t i = 1; i < noOfSimulations; ++i)
	{
		vector<Town*> answer = futures[i].get();
		float distance = findTotalDistance(answer);
		if(distance < bestDistance)
		{
			bestDistance = distance;
			bestAnswer=answer;
		}
	}

	return bestAnswer;
}


////////////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////////////