#include <fstream>
#include <iomanip>
#include <string>
using namespace std;
#include "Budget.h"


Budget::Budget(double iInc) {
	totalIncome = iInc; }

Budget::~Budget() {
	for (SpendingCategory* category : categories) {
		delete category; }
	categories.clear(); }

double Budget::GetIncome() {
	return totalIncome; }

void Budget::SetIncome(double nInc) {
	totalIncome = nInc; }

void Budget::AddCategory(SpendingCategory& nCat) {
	categories.push_back(new SpendingCategory(nCat)); }

SpendingCategory& Budget::GetCategory(int index) {
	return *categories.at(index); }

void Budget::RemoveCategory(int index) {
	delete categories.at(index);
	categories.erase(categories.begin() + index); }

int Budget::GetCategoryCount() {
	return static_cast<int>(categories.size()); }

double Budget::GetAllocatedTotal() {
	double total = 0.0;
	for (SpendingCategory* category : categories) {
		total += category->GetAllocatedAmount(); }
	return total; }

double Budget::GetRemainingIncome() {
	return totalIncome - GetAllocatedTotal(); }

bool Budget::SaveToFile(string filename) {
   ofstream file(filename);
   if (!file.is_open()) { return false; }

   file << "ENVELOPE_BUDGET_SAVE\n";
   file << totalIncome << '\n';
   file << categories.size() << '\n';

   for (SpendingCategory* category : categories) {
      file << quoted(category->GetName()) << '\n';
      file << category->GetAllocatedAmount() << '\n';
      file << category->GetPurchaseCount() << '\n';
      for (int i = 0; i < category->GetPurchaseCount(); i++) {
         Transaction purchase = category->GetPurchase(i);
         file << quoted(purchase.GetDescription()) << '\n';
         file << purchase.GetAmount() << '\n'; } }

   return file.good(); }

bool Budget::LoadFromFile(string filename) {
   ifstream file(filename);
   if (!file.is_open()) { return false; }

   string header;
   if (!(file >> header) || header != "ENVELOPE_BUDGET_SAVE") {
      return false; }

   double income; int categoryCount;
   if (!(file >> income >> categoryCount) || categoryCount < 0) {
      return false; }

   vector<SpendingCategory*> loadedCategories;
   auto cleanup = [&]() {
      for (SpendingCategory* category : loadedCategories) {
         delete category; }
      loadedCategories.clear(); };

   for (int i = 0; i < categoryCount; i++) {
      string name; double allocation; int purchaseCount;
      if (!(file >> quoted(name) >> allocation >> purchaseCount) || purchaseCount < 0) {
         cleanup();
         return false; }

      SpendingCategory* category = new SpendingCategory(name, allocation);
      loadedCategories.push_back(category);

      for (int j = 0; j < purchaseCount; j++) {
         string description; double amount;
         if (!(file >> quoted(description) >> amount)) {
            cleanup();
            return false; }
         Transaction purchase(description, amount);
         category->AddPurchase(purchase); } }

   for (SpendingCategory* category : categories) { // replace existing budget data after successful load
      delete category; }

   categories = loadedCategories;
   loadedCategories.clear();
   totalIncome = income;

   return true; }