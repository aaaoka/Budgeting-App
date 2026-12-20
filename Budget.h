#pragma once
#include <vector>
#include <string>
using namespace std;
#include "SpendingCategory.h"

class Budget {
	public:
		Budget(double iInc);
		~Budget();
		double GetIncome();
		void SetIncome(double nInc);
		void AddCategory(SpendingCategory& nCat);
		SpendingCategory& GetCategory(int index);
		void RemoveCategory(int index);
		int GetCategoryCount();
		double GetAllocatedTotal();
		double GetRemainingIncome();
		bool SaveToFile(string filename);
		bool LoadFromFile(string filename);
	private:
		double totalIncome;
		vector<SpendingCategory*> categories; };