#include <thread>
#include <atomic>
#include <queue>
#include <condition_variable>
class RenderThreadPool
{
public:
	RenderThreadPool(unsigned noOfThreads) :terminate(false)
	{
		threads.reserve(noOfThreads);
		for (unsigned i = 0; i < noOfThreads; ++i)
		{
			threads.
				push_back(std::thread(&RenderThreadPool::threadLoop, this));
		}
	}
	~RenderThreadPool()
	{
		// std::unique_lock<std::mutex> lock (mx);
		terminate = true;
		notifier.notify_all();
		for (std::thread & t : threads)
			t.join();
	}

#define FUNC_TYPE void()
	// template <class F, class ...Args> explicit thread(F&& f, Args&&...
	// args);
	void addJob(std::function < FUNC_TYPE > job)
	{
		std::unique_lock < std::mutex > lock(mx);
		jobs.push(job);
		notifier.notify_one();
	}

private:
	std::mutex mx;
	std::vector < std::thread > threads;
	std::queue < std::function < FUNC_TYPE > >jobs;
	std::condition_variable notifier;
	std::atomic < bool > terminate;

	void threadLoop()
	{
		std::function < FUNC_TYPE > task;
		for (;;)
		{
			for (;;)
			{
				std::unique_lock < std::mutex > lock(mx);

				if (!jobs.empty())
				{
					task = jobs.front();
					jobs.pop();
					break;
				}
				else if (terminate)
					return;

				notifier.wait(lock);
			}
			task();
		}

	}
};
