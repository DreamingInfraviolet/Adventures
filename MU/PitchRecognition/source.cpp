#include <iostream>
#include <mutex>
#include <condition_variable>
#include <deque>
#include <atomic>
#include <vector>
#include <algorithm>
#include <cassert>

template <typename T>
class ThreadedQueue
{
private:
	std::mutex              mMutex;
	std::condition_variable mCondition;
	std::deque<T>           mQueue;
	std::atomic<bool>       mEndOfInput = false;
public:

	/** Feeds an element into the queue */
	void enqueue(T const& value)
	{
		{
			std::unique_lock<decltype(mMutex)> lock(mMutex);
			mQueue.push_front(value);
		}
		mCondition.notify_one();
	}
	
	/** Takes an element from the queue */
	T dequeue()
	{
		std::unique_lock<decltype(mMutex)> lock(mMutex);
		mCondition.wait(lock, [&] { return !mQueue.empty(); });
		T answer(std::move(mQueue.back()));
		mQueue.pop_back();
		return answer;
	}

	/** Signals that there will be no more input */
	void endInput()
	{
		mEndOfInput = true;
	}

	/** Returns true if there is input or if endInput() was not called */
	bool expectsInput()
	{
		return mQueue.size() || !mEndOfInput;
	}
};

template<class T>
class PipelineNode
{
public:
	virtual T* execute(T* buffer, int leftContext, int rightContext) = 0;
};

template <class T>
class Pipeline
{
//	std::vector<PipelineNode<T>> mChain;
public:
	std::vector<T>& result()
	{
		return std::vector<T>();
	}

	void submit(T* buffer, size_t leftContext, size_t rightContext)
	{
		std::cout << "\nLeft context: ";
		for (int i = 0; i < leftContext; ++i)
			std::cout << buffer[i] << " ";
		std::cout << "\nValue: " << buffer[leftContext];
		std::cout << "\nRight context: ";
		for (int i = leftContext + 1; i < leftContext + 1 + rightContext; ++i)
			std::cout << buffer[i] << " ";
	}
};

template <class T>
class ContextBuffer
{
public:
	//enum class State { One, Two, Three, Four, Five };
	// 1. Build up context
	// mElementsReceived > mMaxContext    -> 2
	// finalise                           -> 4
	//  0  0  0  0  0
	//  0  0  0  0  1
	//  0  0  0  1  2

	// 2. Start processing. No past context to begin with
	// mElementsReceived > mBuffer.size() -> 3
	// finalise                           -> 4
	//  0  0 |1| 2  3
	//  0  1 |2| 3  4

	// 3. Past context filled in. Full power!
	// finalise                           -> 4
	//  1  2 |3| 4  5
	//  2  3 |4| 5  6

	// 4. Future context starts shrinking
	// finalise:completed                 -> 5
	//  3  4 |5| 6  0
	//  4  5 |6| 0  0

	// 5. Remaining context is discarded. This stage doesn't have to be executed.
	// clear                              -> 1
	//  5  6  0  0  0	
	//  6  0  0  0  0
	//  0  0  0  0  0

	// States 2, 3, 4 can be combined:
	// left context = min(mElementsReceived - (mBuffer.size() - 1) / 2 - 1, mMaxContext)
	// right context = min(mElementsReceived, mMaxContext) - finalising ? (iFinalise + 1) : 0

	// State 5 can be avoided by automatic clearing

	// So...
	enum class State { One, Two, Three };
	// 1. Build up context
	// mElementsReceived > mMaxContext    -> 2
	// finalise                           -> 2
	//  0  0  0  0  0
	//  0  0  0  0  1
	//  0  0  0  1  2

	// 2. Start processing. No past context to begin with
	//  0  0 |1| 2  3
	//  0  1 |2| 3  4
	//  1  2 |3| 4  5
	//  2  3 |4| 5  6
	//  3  4 |5| 6  0
	//  4  5 |6| 0  0
	// clear

private:
	State mState;
	std::vector<int> mBuffer;
	size_t mElementsReceived;
	size_t mMaxContext;
	Pipeline<T>& mOutput;

	/** Shifts the entire buffer left, setting the rightmost element to newElement */
	void shiftRight(const T& newElement)
	{
		for (size_t i = mBuffer.size() - 1; i > 0; --i)
			mBuffer[i] = std::move(mBuffer[i - 1]);
		mBuffer[0] = newElement;
	}

	/** Returns the left and right context sizes */
	std::pair<int, int> getContext(int finalisationIndex = -1)
	{
		int leftContext = std::min(mElementsReceived, mMaxContext) - (finalisationIndex + 1);
		int rightContext = std::min(mElementsReceived - getMiddleIndex() - 1, mMaxContext);
		return std::make_pair(leftContext, rightContext);
	}

	/** Returns the index of the middle element */
	int getMiddleIndex()
	{
		return (mBuffer.size() - 1) / 2;
	}

	/** Submits the middle element with the necessarry context */
	void submitOutput(int finalisationIndex = -1)
	{
		int middleIndex = getMiddleIndex();
		auto context = getContext(finalisationIndex);
		auto* ptr = (&mBuffer[0]) + middleIndex - context.first;
		mOutput.submit(ptr, context.first, context.second);
	}

public:

	/** Creates a new context buffer with a given output and maximum context margins */
	ContextBuffer(Pipeline<T>& output, int maxContext)
		: mOutput(output)
	{
		reset();
		mBuffer.resize(maxContext * 2 + 1);
		mMaxContext = maxContext;
	}

	/** Submits all remaining elements in the buffer that haven't been submitted and resets the object */
	void finalise()
	{
		for (int i = 0; i < std::min(mMaxContext, mElementsReceived); ++i)
		{
			shiftRight(T());
			submitOutput(i);
		}
		reset();
	}

	/** Inserts a new element into the buffer */
	template<class T>
	friend ContextBuffer<T>& operator << (ContextBuffer<T>& cb, const T& t);

	/** Resets the internal state, allowing for a new batch of input */
	void reset()
	{
		mElementsReceived = 0;
		mMaxContext = 0;
		mBuffer.clear();
		mState = State::One;
	}
};

template<class T>
ContextBuffer<T>& operator << (ContextBuffer<T>& cb, const T& t)
{
	++cb.mElementsReceived;	
	cb.shiftRight(t);

	if (cb.mState == ContextBuffer<T>::State::One && cb.mElementsReceived > cb.mMaxContext)
		cb.mState = ContextBuffer<T>::State::Two;

	if (cb.mState == ContextBuffer<T>::State::Two)
		cb.submitOutput();

	return cb;
}

void processingThread(ThreadedQueue<int>* queue)
{
	int maxContext = 2;
	Pipeline<int> pipeline;
	ContextBuffer<int> cb(pipeline, maxContext);

	while (queue->expectsInput())
	{
    	int n = queue->dequeue();
		cb << n;
	}

	cb.finalise();
	std::vector<int> result = pipeline.result();
}

int main()
{
	// Create thread-local queue
	ThreadedQueue<int> queue;

	// Launch second thread to process data
	std::thread thread(processingThread, &queue);

	// Feed data into thread. Speed of threads may differ as the queue adjusts itself dynamically.
	// @TODO: Optimisation: send data in batches
	for (int i = 0; i < 6; ++i)
	{
		queue.enqueue(i);
	}

	// Signal that the second thread should not expect any further input
	queue.endInput();
		
	// Wait for the thread to finish
	if(thread.joinable())
		thread.join();

	// Wait for key press
	system("PAUSE");
}