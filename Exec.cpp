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
	query(); }

void query() {
// [INITIALIZATION & LOADING]                                                                                    > INITIALIZATION & LOADING:
   cout << "WELCOME TO ENVELOPE.\n\n" << "LOAD EXISTING BUDGET? (Y/N): ";

   Budget budget(0.0); char loadChoice; cin >> loadChoice;                                                         
   if (loadChoice == 'Y' || loadChoice == 'y') {                                                                   // LOADING EXISTING BUDGET
      if (budget.LoadFromFile("budget.txt")) {                                                                       // load file
         cclear("BUDGET LOADED SUCCESSFULLY.", "(^_^)"); }
      else {
         cclear("COULD NOT LOAD BUDGET. STARTING NEW BUDGET.", "(o_O)"); } }                                         // create new budget if file fails to load

   if (budget.GetIncome() == 0.0) {                                                                                // CREATING NEW BUDGET
      cout << "ENTER YOUR INCOME TO GET STARTED: ";
      double income; cin >> income;                                                                                  // input user income
      if (cin.fail() || income <= 0) {
         iclear();
         cout << "INVALID INCOME. RESTART THE PROGRAM AND TRY AGAIN.\n"; return; }                                   // exit when user inputs invalid budget
      budget.SetIncome(income); }

// [MENU OPTION LAMBDAS]                                                                                         > MENU OPTION LAMBDAS:
   auto addCategories = [&]() {                                                                                    // ADD CATEGORIES (ENVELOPES):
      char choice = 'Y'; cclear();
      while (choice == 'Y' || choice == 'y') {
         cout << "ENTER ENVELOPE NAME: ";
         string categoryName; iclear(); getline(cin, categoryName);
         if (categoryName.empty()) {                                                                                 // cancel if empty category name provided
            cclear("ENVELOPE NAME CANNOT BE EMPTY."); continue; }

         cout << "ENTER AMOUNT TO ALLOCATE: ";
         double allocation; cin >> allocation;
         if (cin.fail() || allocation <= 0) { iclear(); cclear(); cout << "INVALID AMOUNT.\n"; continue; }

         if (allocation > budget.GetRemainingIncome()) {                                                             // check whether sufficient income remains
            cclear(); cout << "INSUFFICIENT FUNDS.\n"; }
         else {
            SpendingCategory category(categoryName, allocation);
            budget.AddCategory(category);
            cclear("ENVELOPE CREATED SUCCESSFULLY.", "(^_^)"); }

         cout << "\nCREATE ANOTHER ENVELOPE? (Y/N): ";                                                               // ask to create another category
         cin >> choice;
         if (choice != 'Y' && choice != 'y' && choice != 'N' && choice != 'n') {
            iclear();
            cclear("PLEASE ENTER Y OR N.");
            choice = 'Y'; continue; }
         cclear(); } };
   
   auto removeCategory = [&]() {                                                                                   // REMOVE CATEGORIES (ENVELOPES):
      cclear();
      if (budget.GetCategoryCount() == 0) {                                                                          // exit if no categories exist
         cclear("CANNOT REMOVE CATEGORIES: NO CATEGORIES EXIST.");
         return; }

      cout << "SELECT AN ENVELOPE TO DELETE:\n";
      for (int i = 0; i < budget.GetCategoryCount(); i++) {                                                          // display categories
         SpendingCategory& category = budget.GetCategory(i);
         cout << "  " << i + 1 << ". [>*<] <- " << category.GetName() << " (" <<dollars(category.GetAllocatedAmount()) << " remaining)\n"; }

      cout << "\nSELECTION: ";
      int selection; cin >> selection;                                                                               // get which category to delete
      if (selection < 1 || selection > budget.GetCategoryCount()) {                                                  // cancel if selection invalid
         cclear("INVALID SELECTION.", "('_-)"); return; }
      if (cin.fail()) {                                                                                              // cancel if input invalid
         iclear();
         cclear("INVALID INPUT.", "('_-)"); return; }

      budget.RemoveCategory(selection - 1);                                                                          // remove selection
      cclear("ENVELOPE DELETED SUCCESSFULLY.", "(*_*)"); };
 
   auto addPurchases = [&]() {                                                                                     // LOG PURCHASES:
      cclear();
      if (budget.GetCategoryCount() == 0) {                                                                          // cancel if no categories to add to
         cclear("CANNOT ADD PURCHASES: NO ENVELOPES EXIST.");
         return; }

      char choice = 'Y';
      while (choice == 'Y' || choice == 'y') {
         cout << "SELECT AN ENVELOPE:\n";

         for (int i = 0; i < budget.GetCategoryCount(); i++) {                                                       // display categories
            SpendingCategory& category = budget.GetCategory(i);
            cout << "  " << i + 1 << ". [>*<] <- " << category.GetName() << " (" << dollars(category.GetRemainingAmount()) << " remaining)\n"; }

         cout << "\nSELECTION: ";
         int selection; cin >> selection;                                                                            // get selection input
         if (cin.fail()) { iclear(); cclear(); cout << "INVALID INPUT.\n"; continue; }                               // cancel if input invalid
         if (selection < 1 || selection > budget.GetCategoryCount()) {                                               // cancel if selection invalid
            cclear("INVALID SELECTION.", "('_-)");
            continue; }
         SpendingCategory& category = budget.GetCategory(selection - 1);                                             // get selection instance

         iclear(); cout << "PURCHASE DESCRIPTION: ";
         string description; getline(cin, description);
         if (description.empty()) {
            cclear("PURCHASE DESCRIPTION CANNOT BE EMPTY."); continue; }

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
         cin >> choice;
         if (choice != 'Y' && choice != 'y' && choice != 'N' && choice != 'n') {
            iclear();
            cclear("PLEASE ENTER Y OR N.");
            choice = 'Y'; continue; }
         cclear(); } };

   auto removePurchase = [&]() {                                                                                   // REMOVE PURCHASES:
      cclear();
      if (budget.GetCategoryCount() == 0) {
         cclear("CANNOT REMOVE PURCHASES: NO ENVELOPES EXIST.");
         return; }

      cout << "SELECT AN ENVELOPE:\n";
      for (int i = 0; i < budget.GetCategoryCount(); i++) {
         SpendingCategory& category = budget.GetCategory(i);
         cout << "  " << i + 1 << ". [>*<] <- " << category.GetName() << endl; }

      cout << "\nSELECTION: ";
      int selection; cin >> selection;
      if (selection < 1 || selection > budget.GetCategoryCount()) {
         cclear("INVALID SELECTION.", "('_-)");
         return; }
      if (cin.fail()) {
         iclear();
         cclear("INVALID INPUT.", "('_-)"); return; }

      SpendingCategory& category = budget.GetCategory(selection - 1);
      if (category.GetPurchaseCount() == 0) {
         cclear();
         cclear("NO PURCHASES TO REMOVE FROM THIS ENVELOPE.", "(*.*)"); return; }

      cclear(); cout << "SELECT PURCHASE TO DELETE (" << category.GetName() << ")\n";
      for (int i = 0; i < category.GetPurchaseCount(); i++) {
         Transaction purchase = category.GetPurchase(i);
         cout << "  " << i + 1 << ". " << purchase.GetDescription() << " - " << dollars(purchase.GetAmount()) << endl; }

      cout << "\nSELECTION: ";
      int purchaseSelection; cin >> purchaseSelection;
      if (purchaseSelection < 1 || purchaseSelection > category.GetPurchaseCount()) {
         cclear("INVALID SELECTION.", "('_-)"); return; }
      if (cin.fail()) {
         iclear();
         cclear("INVALID INPUT.", "('_-)"); return; }

      category.RemovePurchase(purchaseSelection - 1);
      cclear("PURCHASE REMOVED SUCCESSFULLY.", "(^_^)"); };

   auto printSummary = [&]() {                                                                                     // DISPLAY BUDGET SUMMARY:
   cclear("HERE IS YOUR BUDGET SUMMARY...", "(^<^)");
   cout << "Total Income: " << dollars(budget.GetIncome());
   cout << "; Unallocated Income: " << dollars(budget.GetRemainingIncome()) << endl;
   for (int i = 0; i < budget.GetCategoryCount(); i++) {                                                             // display each category & info
      SpendingCategory& category = budget.GetCategory(i);
      cout << endl << category.GetName() << endl;
      cout << "  Allocated: " << dollars(category.GetAllocatedAmount());
      cout << "; Spent: " << dollars(category.GetAmountSpent());
      cout << ";  Remaining: " << dollars(category.GetRemainingAmount());
      cout << endl; }
   cout << "____________________________________________________________\n"; };

   auto viewCategoryDetails = [&]() {                                                                              // VIEW CATEGORY (ENVELOPE) DETAILS:
      cclear();
      if (budget.GetCategoryCount() == 0) {
      cclear("CANNOT VIEW ENVELOPES: NONE EXIST.", "(>_<)"); return; }

      cout << "SELECT AN ENVELOPE:\n";
      for (int i = 0; i < budget.GetCategoryCount(); i++) {
         SpendingCategory& category = budget.GetCategory(i);
         cout << "  " << i + 1 << ". [>*<] <- " << category.GetName() << endl; }

      cout << "\nSELECTION: ";
      int selection; cin >> selection;
      if (selection < 1 || selection > budget.GetCategoryCount()) {
         cclear("INVALID SELECTION.", "('_-)"); return; }
      if (cin.fail()) {
         iclear();
         cclear("INVALID INPUT.", "(>_')"); return; }

      SpendingCategory& category = budget.GetCategory(selection - 1); cclear();
      cout << "  /_\\\n [>-<] <- " << category.GetName() << "\n\n";
      cout << "Allocated: " << dollars(category.GetAllocatedAmount());
      cout << "; Spent: " << dollars(category.GetAmountSpent());
      cout << "; Remaining: " << dollars(category.GetRemainingAmount()) << endl;

      cout << "\nPurchase History:\n";
      if (category.GetPurchaseCount() == 0) {
          cout << "No purchases recorded.\n"; }
      else {
         for (int i = 0; i < category.GetPurchaseCount(); i++) {
            Transaction purchase = category.GetPurchase(i);
            cout << "  " << purchase.GetDescription() << " - " << dollars(purchase.GetAmount()) << endl; } }
      cout << "____________________________________________________________\n"; };
   
// [MAIN MENU LOOP]
   int choice = 0; cclear("WELCOME!", "(~v~)");
   while (choice != 8) { // list options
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
      if (cin.fail()) {
         iclear();
         cclear("INVALID INPUT. ENTER A NUMBER.", "('_-)"); continue; }
      if (choice < 1 || choice > 8) {
         cclear("INVALID SELECTION.", "('_-)"); continue; }

      switch (choice) { // execute options
         case 1: addCategories(); break;
         case 2: addPurchases(); break;
         case 3: printSummary(); break;
         case 4: viewCategoryDetails(); break;
         case 5: removePurchase(); break;
         case 6: removeCategory(); break;
         case 7:
            if (budget.SaveToFile("budget.txt")) {
               cclear("BUDGET SAVED SUCCESSFULLY.", "(^_^)"); }
            else {
               cclear("ERROR SAVING BUDGET.", "(-_-)"); } break;
         case 8: break;
         default: /* invalid selection */ break; } }
   
   }