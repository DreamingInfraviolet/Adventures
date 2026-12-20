#pragma once

class Mutatable
{
public:
	virtual void mutate(double chance, bool mutateAtLeastOnce) = 0;
};