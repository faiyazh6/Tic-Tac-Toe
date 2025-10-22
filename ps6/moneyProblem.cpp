// Faiyaz Hasan
// Assignment Name: Problem Set 6
// File Name: hasan_week6_ps6.cpp
// A Mac was used to compile

#include "moneyProblem.h"

// Part 1
Money::Money(double value) {
  dollars = (int) value;
  double remVal = value - dollars;
  remVal *= 100;
  cents = (int) remVal;
}

void Money::set(double value) {
  dollars = (int) value;
  double remVal = value - dollars;
  remVal *= 100;
  cents = (int) remVal;
}

void Money::increase(int d, int c) {
  dollars += d;
  // checking if c is greater than 99
  if (c >= 100) {
      int numCents = c % 100;
      int numDollars = c / 100;
      dollars += numDollars;
      cents += numCents;
  }
  else {
      cents += c;
  }
}

void Money::decrease(int d, int c) {
  dollars -= d;
  // checking if c is greater than 99
  if (c >= 100) {
      int numCents = c % 100;
      int numDollars = c / 100;
      dollars -= numDollars;
      cents -= numCents;
  }
  else {
      cents -= c;
  }
}

Money& operator+=(Money& curr, const Money& m) {
  // this means we are referring to the instance on which we are calling the function
  curr.dollars += m.dollars;
  curr.cents += m.cents;
  if (curr.cents >= 100) {
    int numCents = curr.cents % 100;
    int numDollars = curr.cents / 100;
    curr.dollars += numDollars;
    curr.cents = numCents;
  }
  return curr;
}

Money& operator+=(Money& m, double value) {
  int numDollars = (int) value;
  double remVal = value - numDollars;
  remVal *= 100;
  int numCents = remVal;
  m.dollars += numDollars;
  m.cents += numCents;
  if (m.cents >= 100) {
    numCents = m.cents % 100;
    numDollars = m.cents / 100;
    m.dollars += numDollars;
    m.cents = numCents;
  }
  return m;
}

bool operator>(const Money& lhs, const Money& rhs) {
  double lhsVal = double(lhs.dollars) + (double(lhs.cents)/double(100));
  double rhsVal = double(rhs.dollars) + (double(rhs.cents)/double(100));
  return lhsVal > rhsVal;
}

bool operator<(const Money& lhs, const Money& rhs) {
  double lhsVal = double(lhs.dollars) + (double(lhs.cents)/double(100));
  double rhsVal = double(rhs.dollars) + (double(rhs.cents)/double(100));
  return lhsVal < rhsVal;
}

bool operator==(const Money& lhs, const Money& rhs) {
  double lhsVal = double(lhs.dollars) + (double(lhs.cents)/double(100));
  double rhsVal = double(rhs.dollars) + (double(rhs.cents)/double(100));
  return lhsVal == rhsVal;
}

bool operator!=(const Money& lhs, const Money& rhs) {
  double lhsVal = double(lhs.dollars) + (double(lhs.cents)/double(100));
  double rhsVal = double(rhs.dollars) + (double(rhs.cents)/double(100));
  return lhsVal != rhsVal;
}

void moneyProblem() {
  cout << "Testing money class:" << endl;
  cout << "Note: show method is tested everywhere because money is displayed using the show method." << endl;
  cout << endl;

  cout << "Testing default constructor:" << endl;
  cout << "Excepted dollars = 0 and cents = 0." << endl;
  Money* m1 = new Money();
  m1 -> show();
  cout << endl;

  cout << "Testing constructor where dollars and cents are entered:" << endl;
  cout << "Excepted dollars = 2 and cents = 65." << endl;
  Money* m2 = new Money(2, 65);
  m2 -> show();
  cout << endl;

  cout << "Testing constructor where only dollars are entered: (cents should be 0)" << endl;
  cout << "Excepted dollars = 2 and cents = 0." << endl;
  Money* m3 = new Money(2, 0);
  m3 -> show();
  cout << endl;

  cout << "Testing constructor that takes a double value: " << endl;
  cout << "Excepted dollars = 23 and cents = 39." << endl;
  double val = 23.39;
  Money* m4 = new Money(val);
  m4 -> show();
  cout << endl;

  cout << "Testing copy constructor:" << endl;
  cout << "Excepted dollars = 23 and cents = 39." << endl;
  Money* m5 = m4;
  m5 -> show();
  cout << endl;

  cout << "Testing set method that takes in dollar and cent values:" << endl;
  cout << "Excepted dollars = 4 and cents = 5." << endl;
  m1 -> set(3, 105);
  m1 -> show();
  cout << endl;

  cout << "Testing set method that takes in a double value:" << endl;
  cout << "Excepted dollars = 64 and cents = 70." << endl;
  val = 64.7;
  m1 -> set(val);
  m1 -> show();
  cout << endl;

  cout << "Testing increase method:" << endl;
  cout << "Excepted dollars = 78 and cents = 70." << endl;
  m1 -> increase(13, 100);
  m1 -> show();
  cout << endl;

  cout << "Testing decrease method:" << endl;
  cout << "Excepted dollars = 71 and cents = 70." << endl;
  m1-> decrease(5, 200);
  m1 -> show();
  cout << endl;

  cout << "Testing += overload that takes in a money object." << endl;
  *m1 += *m2;
  cout << "The money that was on the left hand side should increase from 71 dollars and 70 cents to "
    << "74 dollars and 35 cents and the money on the right hand size should stay at 2 dollars and 65 cents." << endl;
  cout << "Money on left hand side:" << endl;
  m1 -> show();
  cout << "Money on right hand side:" << endl;
  m2 -> show();
  cout << endl;

  cout << "Testing += overload that takes a double." << endl;
  *m1 += 3.5;
  cout << "Expected dollars = 77 and cents = 85." << endl;
  m1 -> show();
  cout << endl;

  cout << "Testing << operator by outputting the money object just seen above with <<:" << endl;
  cout << "Expected dollars = 77 and cents = 85." << endl;
  cout << *m1 << endl;
  cout << endl;

  cout << "Testing >> operator by inputting the fields in money object and outputting it " << endl;
  cout << "First enter the number of dollars and then enter the number of cents: " << endl;
  Money* m6 = new Money();
  cin >> *m6;
  m6 -> show();
  cout << endl;

  cout << "Testing > operator:" << endl;
  cout << "Expected output will be m1 is greater than m2 because m1 = 77.85 and m2 = 2.65:" << endl;
  if (*m1 > *m2) {
    cout << "m1 is greater than m2" << endl;
  }
  else {
    cout << "m1 is not greater than m2" << endl;
  }
  cout << endl;

  cout << "Testing < operator:" << endl;
  cout << "Expected output will be m2 is less than m1 because m1 = 77.85 and m2 = 2.65:" << endl;
  if (*m2 < *m1) {
    cout << "m2 is less than m1" << endl;
  }
  else {
    cout << "m2 is not less than m1" << endl;
  }
  cout << endl;

  cout << "Testing == operator" << endl;
  cout << "Expected output is that m1 is not equal to m2" << endl;
  if (*m1 == *m2) {
    cout << "m1 equals m2" << endl;
  }
  else {
    cout << "m1 does not equal m2" << endl;
  }
  cout << endl;

  cout << "Expected output should be m4 is equal to m5 because they are both 23.39." << endl;
  if (*m4 == *m5) {
    cout << "m4 equals m5" << endl;
  }
  else {
    cout << "m4 does not equal m5" << endl;
  }
  cout << endl;

  cout << "Testing != operator:" << endl;
  cout << "Expected output is m1 is not equal to m2:" << endl;
  if (*m1 != *m2) {
    cout << "m1 does not equal m2" << endl;
  }
  else {
    cout << "m1 equals m2" << endl;
  }
  cout << endl;

  cout << "Expected output is m4 equals to m5:" << endl;
  if (*m4 != *m5) {
    cout << "m4 does not equal m5" << endl;
  }
  else {
    cout << "m4 equals m5" << endl;
  }
  cout << endl;

  cout << "Testing destructor: 5 objects were created so they should be deleted." << endl;
  delete m1;
  delete m2;
  delete m3;
  delete m4;
  // m5 was just assigned to the allocation for m4 so it should not be deleted.
  delete m6;
}
