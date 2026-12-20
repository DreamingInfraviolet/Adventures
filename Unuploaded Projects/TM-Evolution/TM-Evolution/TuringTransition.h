#pragma once

struct TuringTransition
{
	enum class HeadMovement { Left, Right, Stay, COUNT };
	HeadMovement movement;
	unsigned target;
	unsigned affectedSrcTape, affectedDstTape;
	char oldChar, newChar;
};