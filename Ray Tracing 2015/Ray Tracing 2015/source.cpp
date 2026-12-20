#include "matrixd.h"
#include "movable.h"
#include "vertex.h"
#include "transformable.h"
#include <vector>
#include <assert.h>


class Light : public Movable
{
protected:
	math::vec3 mIntensity;
	math::vec3 mColour;
public:
	Light();

	void intensity(const math::vec3& intensity);
	math::vec3 intensity();
	void colour(const math::vec3& colour);
	math::vec3 colour();
};

class PointLight : public Light
{
public:
	PointLight();

	void radius(const float radius)
	{
		setScale(radius);
	}
	float radius()
	{
		return getScale();
	}
};

class SpotLight : Light
{
private:
	float mAngle;

public:
	SpotLight();

	float angle();
	void angle(const float angle);

	math::Quaternion orientation()
	{
		return getRot();
	}

	void orientation(const math::Quaternion& q)
	{
		setRot(q);
	}
};

class DirectionalLight : Light
{
public:
	math::Quaternion orientation()
	{
		return getRot();
	}
	void orientation(const math::Quaternion& q)
	{
		setRot(q);
	}
};

class RenderTarget
{
private:
	int mWidth, mHeight;

public:
	virtual ~RenderTarget()
	{
		destroy();
	}

	bool create(int width, int height)
	{
		mWidth = width;
		mHeight = height;
		return true;
	}

	void destroy()
	{

	}

	int width()
	{
		return mWidth;
	}

	int height()
	{
		return mHeight;
	}
};

class Camera : Movable
{
public:
	void lookAt(const math::vec3& point);
};

class Line
{
private:
	math::vec3 mPosition;
	math::vec3 mVector;

public:
	math::vec3 position();
	void position(const math::vec3& position);
	math::vec3 vector();
	void vector(const math::vec3& vector);
	math::vec3 interpolate(const float parameter); //return pos at t
};

class Triangle3D
{
private:
	Vertex3D mV1, mV2, mV3;

public:
	Vertex3D v1();
	Vertex3D v2();
	Vertex3D v3();
	void v1(const Vertex3D& v);
	void v2(const Vertex3D& v);
	void v3(const Vertex3D& v);

	math::vec3 interpolate(float barycentric1, float barycentric2);
	math::vec3 interpolate(float barycentric1, float barycentric2, float barycentric3);
};




class Sphere : public Movable
{
private:
	float mRadius;
public:
	float radius();
	void radius(float radius);
};

#include "texture2d.h"


class PixelRGBA
{
public:
	char r, g, b, a;
};

class PixelRGB
{
public:
	char r, g, b;
};

class Instance
{

};

class Material
{

};

#include "immediateio.h"





class SDL
{
public:
	SDL()
	{

	}

	bool initialise()
	{
		return true;
	}

	void shutdown()
	{

	}

	void setActiveRenderTarget(RenderTarget* target) //Just this image to display to screen
	{

	}

	void flip();
};


template<class T>
class FixedStack
{
private:
	size_t mSize;
	size_t mTop;
	T* mData;

public:
	FixedStack(size_t size, const T& value = T())
	{
		assert(size != 0);

		mData = new T[size];
		mSize = size;
		mTop = 0;

		for (size_t i = 0; i < mSize; ++i)
			mData[i] = value;
	}

	void push(const T t)
	{
		if (!full())
			mData[mTop++] = std::move(t);
	}

	T pop()
	{
		if (!empty())
			return std::move(mData[--mTop]);
		else
			return T();
	}

	T& peek()
	{
		if (empty())
			assert(0);
		else
			return mData[mTop - 1];
	}

	bool full()
	{
		return mTop == mSize;
	}

	bool empty()
	{
		return mTop == 0;
	}
};


class ThreadWorker
{
public:
	template <typename TaskType>
	void perform(TaskType task);
};

/**
* TaskFunction: TaskOutput* func (TaskInput* in);
* FreeThreadCallback: TaskInput* callback (); //NULL if to stop.
* TaskComletedCallback: void callback (TaskOutput* output);
*/
template <typename TaskInput, typename TaskOutput, typename TaskFunction,
		  typename FreeThreadCallback, typename TaskCompletedCallback>
class ThreadQueue
{
private:
	TaskFunction* func;
	FreeThreadCallback* ftcallback;
	TaskCompletedCallback* tccallback;

public:
	ThreadQueue(int count, TaskFunction func, FreeThreadCallback ftc, TaskCompletedCallback tcc)
	{

	}

	void start(){}
	void join(){}

#define CREATE_THREAD_QUEUE(name, count, TaskInput, TaskOutput, func, ftc, tcc) ThreadQueue<TaskInput, TaskOutput, \
	decltype(func), decltype(ftc), decltype(tcc)> name (count, func, ftc, tcc);
};

class SceneObject : public Transformable
{
public:
	enum Type { TRIANGLE, SPHERE };

private:
	Type mType;

protected:
	SceneObject(Type type);

public:
	Type type();
};


class Scene
{
public:
	bool initialise()
	{
		return true;
	}

	void shutdown()
	{
		
	}
};

#include <cstdlib>

class System
{
private:
	SDL mSDL;
	RenderTarget mTarget;
	Scene mScene;

	struct
	{
		RenderTarget* target;
		std::vector<bool>* squaresCovered;
		int width, height; //w and h of rendertarget blocks
		size_t topmostSquareMarker; //Pin to top of square + 1
	} ThreadCoordModule;

	struct RenderInput{};
	struct RenderOutput{};

	static RenderOutput* renderTask(RenderInput* input)
	{
		return NULL;
	}

	static RenderInput* FreeThreadCallback() //NULL if to stop.
	{
		return NULL; 
	}

	static void TaskCompletedCallback(RenderOutput* TaskCompletedCallback)
	{

	}

	bool render()
	{
		//////////////////////////////////////////////////////// 3 ////////////////////////////////////////////////////////
		//Send out rays, and collect the result.

		int xBlocks = mTarget.width() / 20;
		int yBlocks = mTarget.height() / 20;
		int noOfBlocks = xBlocks*yBlocks;

		RenderTarget* targets; //Split image into grid.
		targets = new RenderTarget[noOfBlocks];

		std::vector<bool> squaresCovered; //Indicates which squares were already covered.
		squaresCovered.resize(noOfBlocks, false);

		ThreadCoordModule = { targets, &squaresCovered , xBlocks, yBlocks, (size_t)noOfBlocks}; //last seen here :p

		CREATE_THREAD_QUEUE(queue, 5, RenderInput, RenderOutput, renderTask, FreeThreadCallback, TaskCompletedCallback);
		queue.start();
		queue.join();

		///////////////////////////////////////////////////////////////////////////////////////////////////////////////////

		return true;
	}

public:
	bool initialise()
	{
		//////////////////////////////////////////////////////// 1 ////////////////////////////////////////////////////////
		//Initialise display & file out.

		if (!mSDL.initialise())
			return false;
		if (!mTarget.create(800, 600))
			return false;

		mSDL.setActiveRenderTarget(&mTarget);

		//freopen("log.txt", "w", stdout);
		//freopen("logerr.txt", "w", stderr);

		///////////////////////////////////////////////////////////////////////////////////////////////////////////////////

		//////////////////////////////////////////////////////// 2 ////////////////////////////////////////////////////////
		//Initialise scene and objects.

		if (!mScene.initialise())
			return false;

		///////////////////////////////////////////////////////////////////////////////////////////////////////////////////

		return true;
	}

	bool run()
	{
		if(!render())
			return false;
		return true;
	}

	void shutdown()
	{
		//////////////////////////////////////////////////////// 7 ////////////////////////////////////////////////////////
		//Shutdown

		mScene.shutdown();
		mTarget.destroy();
		mSDL.shutdown();
		
		///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	}
};


int main()
{
	System system;
	if (!system.initialise())
		return 1;
	system.run();
	system.shutdown();
}