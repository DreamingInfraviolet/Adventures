#pragma once
#include "Scene.h"
#include "Variables.h"
#include "SectionContainer.h"

class GameState
{
public:
	SectionContainer sections;
};

class GameStateRaw
{
public:
	SectionContainerRaw sections;
};