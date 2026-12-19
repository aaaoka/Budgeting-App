#include <iostream>
#include <limits>
using namespace std;
#include "Exec.h"
#include "Budget.h"
#include "BudgetTemplate.h"
#include "Transaction.h"
#include "SpendingCategory.h"
#include "Utility.h"

void exec() {
	//test();
	query(); }

void test() { //random anything to test
	//cout << "NOT BROKEN (YET)";

	Transaction myYar("F*rtnite card", 19.68);
	//cout << "$" << myYar.GetAmount() << " " << myYar.GetDescription() << "... who WANTS it..?";

	SpendingCategory myJoy("Intoxicants", 2000.00);

	{ for (int i = 0; i < 3000; ++i) { myJoy.AddPurchase(myYar); } }
	cout << myJoy.GetName() << ", " << dollars(myJoy.GetAllocatedAmount()) << endl << dollars(myJoy.GetAmountSpent()); }

void query() {
	cout << "WELCOME TO ENVELOPE.\n\nENTER YOUR INCOME TO GET STARTED: "; // COULD BE HARDENED BY INPUT FILTERING
	double income; cin >> income;
	Budget budget(income);
	cclear(); cout << dollars(budget.GetIncome()) << " entered.\n\n"; /* test line */
   
   auto addCategories = [&]() {
      char choice = 'Y';
      while (choice == 'Y' || choice == 'y') {
         cout << "ENTER A SPENDING CATEGORY: ";
         string categoryName; iclear(); getline(cin, categoryName);

         cout << "ENTER AMOUNT TO ALLOCATE: ";
         double allocation; cin >> allocation;

         if (allocation > budget.GetRemainingIncome()) { // check whether sufficient income remains
            cclear(); cout << "INSUFFICIENT FUNDS.\n"; }
         else {
            SpendingCategory category(categoryName, allocation);
            budget.AddCategory(category);
            cclear(); cout << "CATEGORY ADDED SUCCESSFULLY.\n"; }

         cout << "\nADD ANOTHER CATEGORY? (Y/N): ";
         cin >> choice; } };

   auto addPurchases = [&]() {
      char choice = 'Y';
      while (choice == 'Y' || choice == 'y') {
         cout << "SELECT A SPENDING CATEGORY:\n\n";

         for (int i = 0; i < budget.GetCategoryCount(); i++) {
            SpendingCategory& category = budget.GetCategory(i);
            cout << i + 1 << ". " << category.GetName() << " - " << dollars(category.GetRemainingAmount()) << " remaining\n"; }

         cout << "\nCATEGORY NUMBER: ";
         int selection; cin >> selection;
         if (cin.fail()) { iclear(); cclear(); cout << "INVALID INPUT.\n"; continue; }

         if (selection < 1 || selection > budget.GetCategoryCount()) {
            cout << "INVALID CATEGORY.\n";
            continue; }

         SpendingCategory& category = budget.GetCategory(selection - 1);

         cin.ignore(); cout << "PURCHASE DESCRIPTION: ";
         string description; getline(cin, description);

         cout << "PURCHASE AMOUNT: ";
         double amount; cin >> amount;
         if (cin.fail()) { iclear(); cclear(); cout << "INVALID INPUT.\n"; continue; }

         if (amount > category.GetRemainingAmount()) {
            cclear(); cout << "INSUFFICIENT CATEGORY FUNDS.\n"; }
         else {
            Transaction purchase(description, amount);
            category.AddPurchase(purchase);
            cclear(); cout << "PURCHASE ADDED SUCCESSFULLY.\n"; }

         cout << "\nADD ANOTHER PURCHASE? (Y/N): ";
         cin >> choice; } };

   addCategories();

   addPurchases();

   cclear(); cout << "\nBUDGET CATEGORIES\n"; // test preview
   for (int i = 0; i < budget.GetCategoryCount(); i++) {
      SpendingCategory& category = budget.GetCategory(i);
      cout << category.GetName() << ": " << dollars(category.GetAllocatedAmount()) << endl; }
   cout << "\nUNALLOCATED INCOME: " << dollars(budget.GetRemainingIncome()) << endl; }