int main()
{
	freopen("towns.txt", "r", stdin);

	gtowns = readTowns();

	cout<<"Initial:\n"; 
	printOrderInfo(gtowns);

	cout<<"\n\nSingle starting point, greedy algorithm:\n";
	vector<Town*> answer1 = findArrangement_JumpToClosest();
	printOrderInfo(answer1);

	cout<<"\n\nMultiple starting point, greedy algorithm:\n";
	vector<Town*> answer2 = findArrangement_JumpToClosest_TryAllStartingPoints();
	printOrderInfo(answer2);

	//TODO: precompute distances.

	size_t generations=50000, organisms=50;
	cout<<"\n\nPrimitive evolution ("<<generations<<" generations, "<<organisms<<" organisms)";
	vector<Town*> answer3 = findArrangement_Evolution_Primitive_Multithreaded<Organism_Primitive_2>
		(generations, organisms, 25, 4);
	cout<<"\n";
	printOrderInfo(answer3);

	cout<<"\n\nDone.\n\n";
}