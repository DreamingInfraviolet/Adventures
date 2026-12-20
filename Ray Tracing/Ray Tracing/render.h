
#pragma once
class Pixel
{
public:
	unsigned char b, g, r, a;
	Pixel()
	{
		//clear();
	}
	Pixel(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_ = 255)
	{
		b = b_;
		g = g_;
		r = r_;
		a = a_;
	}
	void clear()
	{
		r = 0;
		g = 0;
		b = 0;
		a = 255;
	}
};

class NearPlane
{
private:
	float distance_, height_, width_, fov_;
public:
	NearPlane(){}
	void initialise(float fov, float screenw, float screenh)
	{
		this->fov_ = fov;
		float halfFov = fov / 2.f;
		float aspectRatio = screenh / screenw;

		width_ = 2;
		height_ = 2 * aspectRatio;
		distance_ = cos(halfFov) / sin(halfFov);
	}

	float width() const { return width_; }
	float height() const { return height_; }
	float distance() const { return distance_; }
	float fov() const { return fov_; }
};

struct RenderThreadInfo
{
	unsigned startY;
	unsigned endY;
	unsigned startZ;
	unsigned endZ;

};

class Display;

class Renderer
{
	Display* display;
	NearPlane* nearPlane;
	World* world;
	Pixel* screenPixels;
	float screenw, screenh;
	unsigned screenWidthInteger;
	unsigned screenPixelsCount;
	unsigned blockSize;
	unsigned maxRenderBlockX;
	unsigned maxRenderBlockY;

	void iterateRenderBlocks()
	{
		unsigned index = 0;
		RenderThreadInfo *rtis = new RenderThreadInfo[maxRenderBlockX * maxRenderBlockY];//can be optimised out. need only for for each thread.
		{
			RenderThreadPool renderpool(std::thread::hardware_concurrency() * 2);
			for (unsigned x = 0; x < maxRenderBlockX; ++x)
			{
				for (unsigned y = 0; y < maxRenderBlockY; ++y)
				{
					if (y>maxRenderBlockY || x>maxRenderBlockX || index >= screenPixelsCount / (20 * 20))
					{
						index = 0;
					}
					rtis[index].startZ = y * blockSize; rtis[index].endZ = y * blockSize + blockSize;
					rtis[index].startY = x * blockSize; rtis[index].endY = x * blockSize + blockSize;

					// Removing this makes things faster, but I don't remember what this is for!!
					if (rtis[index].endZ >= 600 || rtis[index].endY >= 800)
					{
						rtis[index].startZ = 0;
					}
					RenderThreadInfo* rti = &rtis[index];
					renderpool.addJob([=]() {iterateRenderBlock(rti); });
					++index;
				}
			}
		}
		delete[]rtis;
	}

	void iterateRenderBlock(RenderThreadInfo* rti)
	{
		for (unsigned y = rti->startY; y < rti->endY; ++y)
		{
			float yVectorComponent = (nearPlane->width() / screenw) * y - nearPlane->width() / 2;
			for (unsigned z = rti->startZ; z < rti->endZ; ++z)
			{
				float zVectorComponent = nearPlane->height() / 2 - (nearPlane->height() / screenh) * z;
				math::vec3 colour = (math::vec3(nearPlane->distance(), yVectorComponent, zVectorComponent));
				if (z>=600 || y >= 800)
				{
					z = 0;
				}
				setPixel(y, z, Pixel(colour.x * 255, colour.y * 255, colour.z * 255));
			}
		}
	}

	//returns colour in the range [0,1]
	math::vec3 renderRay(const math::vec3& ray)
	{
		math::vec3 colour;
		RayIntersectionData intersectionData = determineRayTriangleIntersection(math::vec3(0, 0, 0), ray, world->testTri);

		if (intersectionData.intersects)
		{
			colour.x = intersectionData.barycentricPos.x;
			colour.y = intersectionData.barycentricPos.y;
			colour.z = intersectionData.barycentricPos.z;
		}
		else
		{
			colour.x = 0;
			colour.y = 0;
			colour.z = 0;
		}
		return colour;
	}

	void setPixel(unsigned pos, const Pixel& px)
	{
		screenPixels[pos] = px;
	}
	void setPixel(unsigned posx, unsigned posy, const Pixel& px)
	{
		screenPixels[posx + posy*screenWidthInteger] = px;
	}


	void clear()
	{
		for (unsigned i = 0; i < screenPixelsCount; i += 5)
		{
			screenPixels[i].clear();
			screenPixels[i + 1].clear();
			screenPixels[i + 2].clear();
			screenPixels[i + 3].clear();
			screenPixels[i + 4].clear();
		}
	}


public:
	Renderer()
	{
		screenPixels = nullptr;
		world = nullptr;
		nearPlane = nullptr;
	}

	bool initialise(Descriptors* desc, Display* dis)
	{
		nearPlane = new NearPlane;
		if (!nearPlane)		return false;

		world = new World;
		if (!world)			return false;

		world->initialise();
		screenw = desc->displayDesc.screenw;
		screenh = desc->displayDesc.screenh;
		nearPlane->initialise(desc->renderDesc.fov, screenw, screenh);
		screenWidthInteger = desc->displayDesc.screenw;
		screenPixelsCount = screenw*screenh;
		blockSize = desc->renderDesc.renderBlockSize;
		display = dis;

		screenPixels = new Pixel[screenPixelsCount];
		if (!screenPixels)	return false;

		maxRenderBlockX = desc->displayDesc.screenw / blockSize;
		maxRenderBlockY = desc->displayDesc.screenh / blockSize;

		return true;
	}

	void shutdown()
	{
		if (world)
		{
			world->shutdown();
			delete world;
		}
		if (nearPlane) delete nearPlane;
	}


	Pixel* frame()
	{
		iterateRenderBlocks(); //draw
		return screenPixels; //return image
	}
};