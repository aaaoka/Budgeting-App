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