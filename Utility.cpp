#include "Utility.h"
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <limits>
using namespace std;

string dollars(double amt) { // convert a double to a dollar string
   ostringstream oss;
   if (amt < 0) { oss << "-"; amt = -amt; }
   oss << "$" << std::fixed << std::setprecision(2) << amt;
   return oss.str(); }

void cclear(string msg, string face) { // clears console, decorates screen, & emoticon
   std::cout << "\x1B[2J\x1B[H" << std::flush;
   string spacer = "____________________________________________________________";
   if (msg != "") {
      cout << "ENVELOPE BUDGETING SYSTEM\n" << spacer << "\n\n " << face << "  <{\"" << msg << "\"}\n" << spacer << "\n\n";
   }
   else {
      cout << "ENVELOPE BUDGETING SYSTEM\n" << spacer << "\n\n ('v')\n" << spacer << "\n\n"; } }

void iclear() {  // prevents leftover input from affecting next input
   cin.clear();
   cin.ignore(numeric_limits<streamsize>::max(), '\n'); }