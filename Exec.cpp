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
	cout << "WELCOME TO ENVELOPE.\n\nENTER YOUR INCOME TO GET STARTED: ";
	double income; cin >> income; // COULD BE HARDENED BY INPUT FILTERING
	Budget budget(income);
   
   auto addCategories = [&]() {
      char choice = 'Y'; cclear();
      while (choice == 'Y' || choice == 'y') {
         cout << "ENTER ENVELOPE NAME: ";
         string categoryName; iclear(); getline(cin, categoryName);

         cout << "ENTER AMOUNT TO ALLOCATE: ";
         double allocation; cin >> allocation;
         if (cin.fail() || allocation <= 0) { iclear(); cclear(); cout << "INVALID AMOUNT.\n"; continue; }

         if (allocation > budget.GetRemainingIncome()) { // check whether sufficient income remains
            cclear(); cout << "INSUFFICIENT FUNDS.\n"; }
         else {
            SpendingCategory category(categoryName, allocation);
            budget.AddCategory(category);
            cclear("ENVELOPE CREATED SUCCESSFULLY.", "(^_^)"); }

         cout << "\nCREATE ANOTHER ENVELOPE? (Y/N): ";
         cin >> choice;  cclear(); } };
   
   auto removeCategory = [&]() {
      cclear();
      if (budget.GetCategoryCount() == 0) {
         cclear("CANNOT REMOVE CATEGORIES: NO CATEGORIES EXIST.");
         return; }

      cout << "SELECT AN ENVELOPE TO DELETE:\n\n";
      for (int i = 0; i < budget.GetCategoryCount(); i++) {
         SpendingCategory& category = budget.GetCategory(i);
         cout << i + 1 << ". " << category.GetName() << " - " << dollars(category.GetAllocatedAmount()) << endl; }

      cout << "\nSELECTION: ";
      int selection; cin >> selection;
      if (selection < 1 || selection > budget.GetCategoryCount()) {
         cout << "INVALID SELECTION.\n";
         return; }

      budget.RemoveCategory(selection - 1);
      cclear("ENVELOPE DELETED SUCCESSFULLY.", "(^_^)"); };
 
   auto addPurchases = [&]() {
      cclear();
      if (budget.GetCategoryCount() == 0) {
         cclear("CANNOT ADD PURCHASES: NO ENVELOPES EXIST.");
         return; }

      char choice = 'Y';
      while (choice == 'Y' || choice == 'y') {
         cout << "SELECT AN ENVELOPE:\n\n";

         for (int i = 0; i < budget.GetCategoryCount(); i++) {
            SpendingCategory& category = budget.GetCategory(i);
            cout << i + 1 << ". " << category.GetName() << " - " << dollars(category.GetRemainingAmount()) << " remaining\n"; }

         cout << "\nSELECTION: ";
         int selection; cin >> selection;
         if (cin.fail()) { iclear(); cclear(); cout << "INVALID INPUT.\n"; continue; }

         if (selection < 1 || selection > budget.GetCategoryCount()) {
            cclear("INVALID SELECTION.", "('_-)");
            continue; }

         SpendingCategory& category = budget.GetCategory(selection - 1);

         iclear(); cout << "PURCHASE DESCRIPTION: ";
         string description; getline(cin, description);

         cout << "PURCHASE AMOUNT: ";
         double amount; cin >> amount;
         if (cin.fail() || amount <= 0) { iclear(); cclear(); cout << "INVALID AMOUNT.\n"; continue; }

         if (amount > category.GetRemainingAmount()) {
            cclear("INSUFFICIENT ALLOCATED FUNDS.", "(-_-)"); }
         else {
            Transaction purchase(description, amount);
            category.AddPurchase(purchase);
            cclear("PURCHASE ADDED SUCCESSFULLY.", "(^_^)"); }

         cout << "\nADD ANOTHER PURCHASE? (Y/N): ";
         cin >> choice; cclear(); } };

   auto removePurchase = [&]() {
      cclear();
      if (budget.GetCategoryCount() == 0) {
         cclear("CANNOT REMOVE PURCHASES: NO ENVELOPES EXIST.");
         return; }

      cout << "SELECT AN ENVELOPE:\n\n";
      for (int i = 0; i < budget.GetCategoryCount(); i++) {
         SpendingCategory& category = budget.GetCategory(i);
         cout << i + 1 << ". " << category.GetName() << endl; }

      cout << "\n\nSELECTION: ";
      int selection; cin >> selection;

      if (selection < 1 || selection > budget.GetCategoryCount()) {
         cclear("INVALID SELECTION.", "('_-)");
         return; }

      SpendingCategory& category = budget.GetCategory(selection - 1);
      if (category.GetPurchaseCount() == 0) {
         cclear();
         cout << "NO PURCHASES TO REMOVE FROM THIS ENVELOPE.\n";
         return; }

      cclear(); cout << "PURCHASE HISTORY - " << category.GetName() << "\n\n";
      for (int i = 0; i < category.GetPurchaseCount(); i++) {
         Transaction purchase = category.GetPurchase(i);
         cout << i + 1 << ". " << purchase.GetDescription()
            << " - " << dollars(purchase.GetAmount()) << endl; }

      cout << "\nPURCHASE TO REMOVE: ";
      int purchaseSelection; cin >> purchaseSelection;
      if (purchaseSelection < 1 || purchaseSelection > category.GetPurchaseCount()) {
         cclear("INVALID SELECTION.", "('_-)");
         return; }

      category.RemovePurchase(purchaseSelection - 1);
      cclear("PURCHASE REMOVED SUCCESSFULLY.", "(^_^)"); };

   auto printSummary = [&]() {
   cclear("HERE IS YOUR BUDGET SUMMARY...", "(^<^)");
   for (int i = 0; i < budget.GetCategoryCount(); i++) {
      SpendingCategory& category = budget.GetCategory(i);
      cout << category.GetName() << endl;
      cout << "  Allocated: " << dollars(category.GetAllocatedAmount()) << endl;
      cout << "  Spent:     " << dollars(category.GetAmountSpent()) << endl;
      cout << "  Remaining: " << dollars(category.GetRemainingAmount()) << endl;
      cout << endl; }
   cout << "TOTAL INCOME: " << dollars(budget.GetIncome()) << endl;
   cout << "UNALLOCATED INCOME: " << dollars(budget.GetRemainingIncome()) << endl; };

   auto viewCategoryDetails = [&]() {
       cclear();
       if (budget.GetCategoryCount() == 0) {
          cclear("CANNOT VIEW ENVELOPES: NONE EXIST.", "(>_<)");
           return; }

       cout << "SELECT AN ENVELOPE:\n\n";
       for (int i = 0; i < budget.GetCategoryCount(); i++) {
           SpendingCategory& category = budget.GetCategory(i);
           cout << i + 1 << ". [>*<] <- " << category.GetName() << endl; }

       cout << "\nSELECTION: ";
       int selection; cin >> selection;

       if (selection < 1 || selection > budget.GetCategoryCount()) {
           cclear("INVALID SELECTION.", "('_-)");
           return; }

       SpendingCategory& category = budget.GetCategory(selection - 1); cclear();
       cout << "CATEGORY: " << category.GetName() << "\n\n";
       cout << "ALLOCATED: " << dollars(category.GetAllocatedAmount()) << endl;
       cout << "SPENT: " << dollars(category.GetAmountSpent()) << endl;
       cout << "REMAINING: " << dollars(category.GetRemainingAmount()) << endl;

       cout << "\nPURCHASE HISTORY\n\n";
       if (category.GetPurchaseCount() == 0) {
           cout << "NO PURCHASES RECORDED.\n"; }
       else {
           for (int i = 0; i < category.GetPurchaseCount(); i++) {
               Transaction purchase = category.GetPurchase(i);
               cout << i + 1 << ". " << purchase.GetDescription()
                    << " - " << dollars(purchase.GetAmount()) << endl; } } };
   
   int choice = 0; cclear("WELCOME!", "(~v~)");
   while (choice != 8) {
      //cclear();
      cout << "\nACTIONS:\n";
      cout << "  1. Create Envelope\n";
      cout << "  2. Log Purchase\n";
      cout << "  3. View Budget Summary\n";
      cout << "  4. View Envelope Details\n";
      cout << "  5. Remove Purchase\n";
      cout << "  6. Delete Envelope\n";
      cout << "  7. Save Budget\n";
      cout << "  8. Exit\n\n";
      cout << "What would you like to do? ";

      cin >> choice;
      switch (choice) {
         case 1: addCategories(); break;
         case 2: addPurchases(); break;
         case 3: printSummary(); break;
         case 4: viewCategoryDetails(); break;
         case 5: removePurchase(); break;
         case 6: removeCategory(); break;
         case 7: /* save budget */ break;
         case 8: break;
         default: /* invalid selection */ break; } }
   
   }