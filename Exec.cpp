#include <iostream>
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
   
   char choice = 'Y';
   while (choice == 'Y' || choice == 'y') {
      cout << "ENTER A SPENDING CATEGORY: ";
      string categoryName; cin.ignore(); getline(cin, categoryName);

      cout << "ENTER AMOUNT TO ALLOCATE: ";
      double allocation; cin >> allocation;

      if (allocation > budget.GetRemainingIncome()) { // check whether sufficient income remains
         cclear(); cout << "INSUFFICIENT FUNDS.\n"; }
      else {
         SpendingCategory category(categoryName, allocation);
         budget.AddCategory(category);
         cclear(); cout << "CATEGORY ADDED SUCCESSFULLY.\n"; }

      cout << "\nADD ANOTHER CATEGORY? (Y/N): ";
      cin >> choice; }

   cclear(); cout << "\nBUDGET CATEGORIES\n"; // test preview
   for (int i = 0; i < budget.GetCategoryCount(); i++) {
      SpendingCategory& category = budget.GetCategory(i);
      cout << category.GetName() << ": " << dollars(category.GetAllocatedAmount()) << endl; }
   cout << "\nUNALLOCATED INCOME: " << dollars(budget.GetRemainingIncome()) << endl; }