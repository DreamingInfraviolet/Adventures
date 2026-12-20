class File
{
public:
	File()
	{
	}
	bool initialise()
	{
#ifndef WIN32
		freopen("log.txt", "w", stdout);
#endif
		return true;
	}
	void shutdown()
	{
	}
};