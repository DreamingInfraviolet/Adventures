int main()
{
	freopen("towns.txt", "r", stdin);

	gtowns = readTowns();
	freopen("out.txt", "w", stdout);

	cout << "Initial:\n";
	printOrderInfo(gtowns);

	cout << "\n\nSingle starting point, greedy algorithm:\n";
	vector<Town*> answer1 = findArrangement_JumpToClosest();
	printOrderInfo(answer1);

	cout << "\n\nMultiple starting point, greedy algorithm:\n";
	vector<Town*> answer2 = findArrangement_JumpToClosest_TryAllStartingPoints();
	printOrderInfo(answer2);

	//TODO: precompute distances.

	cout << "\n\nSingle starting point, top n:\n";
	vector<Town*> answer3 = findArrangement_SelectNClosest(2, 0);
	
	printOrderInfo(answer3);

	cout << "\n\nDone.\n\n";
	system("PAUSE");
}