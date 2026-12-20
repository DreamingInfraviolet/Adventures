

namespace Name
{
	template <class T>
	class Small
	{
		T stuff;
		public:

		Small();

		Small(int x);
	};
}

namespace Name
{
	template <class T> Small<T>::Small()
	{
		stuff=1;
	}

	template <class T> Small<T>::Small(int x)
	{
		stuff=x;
	}

}

int main()
{
	Name::Small<int> s;
}