#pragma once
#include "Expression.h"
#include "Variables.h"

namespace Actions
{
	typedef unsigned char ActionType;



	class Action
	{
	public:
		virtual bool perform() = 0;
	};

	/**
	*Performs an assignment action, assigning a value to a variable. Deletes expression when destroyed.
	*/
	class Assignment : public Action
	{
	public:
		Variables::Variable* var=nullptr;
		Expression* exp=nullptr;

		Assignment() {}
		Assignment(Variables::Variable* v, Expression* e)
		{
			if (v == nullptr)
			{
				Error("Invalid variable pointer.");
			}
			var = v;
			exp = e;
		}

		bool perform()
		{
			var->setValue(exp->evaluate());
			if (var->getValue() == nullptr)
			{
				Error("Unable to assign value. Invalid expression.\n");
				return false;
			}
			return true;
		}
		~Assignment()
		{
			if (exp != nullptr)
				delete exp;
		}
	};

}