#pragma once

struct DisplayDesc
{
	unsigned screenw;
	unsigned screenh;
};

struct RenderDesc
{
	float fov;
	unsigned renderBlockSize;
};

struct Descriptors
{
	DisplayDesc displayDesc;
	RenderDesc renderDesc;
};