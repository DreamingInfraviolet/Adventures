#pragma once
#include <map>
#include <string>
#include "Expression.h"

namespace Variables
{
	typedef unsigned char Type;
	typedef std::pair<Type, void*> ValType;

	typedef std::map <std::string, std::pair<Type, char*> > VariableContainer;

	//Meta information about the type being pointed to.
	extern const Type STRING=0;
	extern const Type INT = 1;
	extern const Type FLOAT = 2;
	extern const Type BOOL = 3;

	//The types used internally.
	typedef long internal_INT;
	typedef bool internal_BOOL;
	typedef double internal_FLOAT;
	typedef std::string internal_STRING;

	class Value
	{
	protected:
		ValType val;
	public:

		Value()
		{
			val.first = INT;
			val.second = new internal_INT(0);
		}

		void init(Type type, void* data)
		{
			clear();
			val.first = type;
			val.second = data;
		}

		void clear()
		{
			if (val.second != nullptr)
			{
				switch (val.first)
				{
				case INT:
					delete (internal_INT*)val.second;
					break;
				case FLOAT:
					delete (internal_FLOAT*)val.second;
					break;
				case STRING:
					delete (internal_STRING*)val.second;
					break;
				case BOOL:
					delete (internal_BOOL*)val.second;
					break;
				}
			}
		}

		~Value()
		{
			clear();
		}

		void setType(Type t)
		{
			val.first=t;
		}
		void setValue(void* v)
		{
			clear(); //delete present value, if it exists
			val.second = v;
		}

		Type getType() const
		{
			return val.first;
		}
		void* getValue() const
		{
			return val.second;
		}
	};


	class Variable : public Value
	{
	private:
		unsigned handle;
		//ValType val; (inherited)

	public:

		Variable()
		{
		}
		Variable(const Value& v)
		{
			val.first = v.getType();
			val.second = v.getValue();
		}

		void setHandle(unsigned handle_)
		{
			handle = handle_;
		}

		unsigned getHandle()
		{
			return handle;
		}
	};

}