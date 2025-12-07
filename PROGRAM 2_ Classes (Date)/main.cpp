#include <iostream>
#include <string>
#include <vector> 

using namespace std;

class Date {
 private:
   int day;
   int month;
   string monthName;
   int year;

 public:
   // creates the date January 1st, 2000.
   // default object
   Date(); // DONE

   /* parameterized constructor: month number, day, year 
       - e.g. (3, 1, 2010) will construct the date March 1st, 2010

       If any of the arguments are invalid (e.g. 15 for month or 32 for day)
       then the constructor will construct instead a valid Date as close
       as possible to the arguments provided - e.g. in above example,
       Date(15, 32, 2010), the Date would be corrected to Dec 31st, 2010.
       In case of such invalid input, the constructor will issue a console error message: 

       Invalid date values: Date corrected to 12/31/2010.
       (with a newline at the end).

       INFO for how to do function directly below this, not above. 
   */
  // creates object with user assigned days, month, year
   Date(int m, int d, int y); // DONE


   /* parameterized constructor: month name, day, year
      - e.g. (December, 15, 2012) will construct the date December 15th, 2012

       If the constructor is unable to recognize the string argument as a valid month name,
       then it will issue a console error message: 

       Invalid month name: the Date was set to 1/1/2000.
       (with a newline at the end).
 
       If the day argument is invalid for the given month (but the month name was valid),
       then the constructor will handle this error in the same manner as the other
       parameterized constructor. 

       This constructor will recognize both "december" and "December"
       as month name.
   */
   Date(const string &mn, int d, int y);


   /* Outputs to the console (cout) a Date exactly in the format "3/15/2012". 
      Does not output a newline at the end.
   */
   void printNumeric() const;


   /* Outputs to the console (cout) a Date exactly in the format "March 15, 2012".
      The first letter of the month name is upper case, and the month name is
      printed in full - January, not Jan, jan, or january. 
      Does not output a newline at the end.
   */
   void printAlpha() const;

 private:

   /* Returns true if the year passed in is a leap year, otherwise returns false.
   */
   bool isLeap(int y) const;


   /* Returns number of days allowed in a given month
      -  e.g. daysPerMonth(9, 2000) returns 30.
      Calculates February's days for leap and non-leap years,
      thus, the reason year is also a parameter.
   */
   int daysPerMonth(int m, int y) const;

   /* Returns the name of a given month
      - e.g. name(12) returns the string "December"
   */
   string name(string m) const;

   /* Returns the number of a given named month
      - e.g. number("March") returns 3
   */
   int number(const string &mn) const;
};


// Implement the Date member functions here
// Constructors -=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=--=-=-=-=-=-=-
   Date::Date(){
      day = 1;
      year = 2000;
      month = 1;
      monthName = "January";
   }

   Date::Date(int m, int d, int y){
      bool validD = true;
      bool validM = true;
      year = y;

      // NEED TO CHANGE IF STATEMENTS TO MAKE SURE THAT IF THE MONTH IS CLOSER TO 12+, 
      // MONTH IS 12. IF MONTH IS 1-, THEN THE MONTH IS 1. WE CAN'T USE COMBINED COMPARISONS
      // checks if the month given is february, and then checks if the year is leap year
      // to check if the day should be 29 or 28 condition

      if(m > 12) {
         month = 12;
         validM = false;
         monthName = "December";
      }
      else if(m < 1){
         month = 1;
         validM = false;
         monthName = "January";
      }
      else{
        monthName = name(to_string(m)); 
        month = number(monthName);

      }
      
      
      // daysPerMonth is outputting wrong number. 
      //cout << daysPerMonth(m, y) << endl;
      if(d > daysPerMonth(month, y)){
         day = daysPerMonth(month, y);
         validD = false;
      }
      else if (d < 1) {
         day = 1;
         validD = false;
      }
      else{
         day = d;
      }

      // if anything is invalid, then this if statement will catch that output that
      // there was an invalid input and then everything is arleady auto set to default
      if(!(validM) || !(validD)){
         cout << "Invalid date values: Date corrected to " << month << "/" << day << "/" << year << "." << endl; 
      }
      // if there are no flags caught, we will assign month, day, year accordingly
      else{
         month = m;
         day = d;
      }

   }

   Date::Date(const string &mn, int d, int y){
      string tempMn = "";
      int monthInt;
      bool foundMonth = false;
      bool validD = true;
      year = y;
      
      // this will create the string into lower case so we can compare it, regardless of what user inputs
      for(unsigned int i = 0; i < mn.size(); i++){
         tempMn.push_back(tolower(mn.at(i)));
      }

      for(unsigned int i = 1; i < 13 && (foundMonth == false); i++){
         // temp mn is lower
         // name to string's return is not lower
         if(name(to_string(i)) == tempMn){
            // if the month is found to be valid, then we will assign mn to monthName.
            foundMonth = true;
            // need to check if mn is in proper format to get passed into number function
            // in order to return correct value
            monthInt = number(mn);
         }
      }

      if(foundMonth == false){
         day = 1;
         month = 1;
         year = 2000;
         monthName = "January";
         cout << "Invalid month name: the Date was set to " << month << "/" << day << "/" << year << "." << endl; 
      }
      else{
         if(d > daysPerMonth(monthInt, y)){
            day = daysPerMonth(monthInt, y);
            validD = false;
         }
         else if(d < 1){
            day = 1;
            validD= false;
         }

         // we already know that the month is valid because we have reached this point.
         // in order to get here, the month has to be valid.
         
         // NEED TO CHANGE THIS SO THE CODE GETS CORRECTED TO CLOSEST VALID DATE, NOT RESETTED DATE
         if(validD == false){
            cout << "Invalid date values: Date corrected to " << monthInt << "/" << day << "/" << year << "." << endl; 
            monthName = mn;
            month = monthInt;
         }
         else{
            day = d;
            year = y;
            monthName = mn;
            for(unsigned int i = 0; i < 1; i++){
               monthName.at(i) = toupper(monthName.at(i));
            }
            month = monthInt;
         }
      }
   }

   // Month int is not declared when we call upon the 2nd constructor, so we get nothing. 
   void Date::printNumeric() const{
         cout << month << "/" << day << "/" << year;
      }

      // Make sure it is printed uppercase in month name, no abbreviation
   void Date::printAlpha() const{
         string tMonthName;
         // just makes sure that the beginning letter is capitalized
         tMonthName = monthName;
         tMonthName.at(0) = toupper(tMonthName.at(0));
         cout << tMonthName << " " << day << ", " << year;
      }

   bool Date::isLeap(int y) const{
      if(((y % 4 == 0) && (y % 100 != 0)) || (y % 400 == 0)){
         return true;
      }
      else{
         return false;
      }
   }

   int Date::daysPerMonth(int m, int y) const{
      if(m == 2){
         if(isLeap(y)){
            return 29;
         }
         else{
            return 28;
         }
      }
      else if(((m == 1) || (m == 3) || (m == 5) || (m == 7) || (m == 8) || (m == 10) || (m == 12)) || (m == 0)){
         return 31;
      }
      else{
         return 30;
      }
   }

   string Date::name(string m) const{
      vector<string> monthsLower = {"january" , "february", "march", "april", "may", "june", "july", "august", "september", "october", "november", "december"};
      vector<string> monthNumber = {"1", "2", "3", "4", "5", "6","7", "8", "9", "10", "11", "12"};
      string currMonth;
   
      for(unsigned int i = 0; i < monthNumber.size(); i++){
         if(m == monthNumber.at(i)){
            // currMonth = monthsLower.at(i);
            // currMonth.at(0) = toupper(currMonth.at(0));
            // return currMonth;
            return monthsLower.at(i);
         }
      }
      return "January";
   }

   int Date::number(const string &mn) const{
      vector<string> months = {"january" , "february", "march", "april", "may", "june", "july", "august", "september", "october", "november", "december"};
      vector<int> monthNumber = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};
      string tempString;

      for(unsigned int i = 0; i < mn.size(); i++){
         tempString.push_back(tolower(mn.at(i)));
      }
      
      for(unsigned int i = 0; i < months.size(); i++){
         if(tempString == months.at(i)){
            return monthNumber.at(i);
         }
      }
      return -1;
   }


/*
problem is that the month that is getting returned is not correctly capitalized. 

*/

// Don't change the code below this line.
// You may comment them out if you want to build your own test harness
// while in develope mode, but you will need these to pass tets in submit mode.

Date getDate();

int main() {
   
   Date testDate;
   testDate = getDate();
   cout << endl;
   cout << "Numeric: ";
   testDate.printNumeric();
   cout << endl;
   cout << "Alpha:   ";
   testDate.printAlpha();
   cout << endl;
   
   return 0;
}

Date getDate() {
   int choice;
   unsigned monthNumber, day, year;
   string monthName;

   cout << "Which Date constructor? (Enter 1, 2, or 3)" << endl
      << "1 - Month Number" << endl
      << "2 - Month Name" << endl
      << "3 - default" << endl;
   cin >> choice;
   cout << endl;

   if (choice == 1) {
      cout << "month number? ";
      cin >> monthNumber;
      cout << endl;
      cout << "day? ";
      cin >> day;
      cout << endl;
      cout << "year? ";
      cin >> year;
      cout << endl;
      return Date(monthNumber, day, year);
   } else if (choice == 2) {
      cout << "month name? ";
      cin >> monthName;
      cout << endl;
      cout << "day? ";
      cin >> day;
      cout << endl;
      cout << "year? ";
      cin >> year;
      cout << endl;
      return Date(monthName, day, year);
   } else {
      return Date();
   }
}
