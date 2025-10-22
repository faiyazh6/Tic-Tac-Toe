#include <iostream>
#include <math.h>
#include <iomanip>
#include <string>
#include <vector>
#include <iostream>
#include <string>

using namespace std;

class Money {
  private:
    // initialized dollars and cents
    int dollars;
    int cents;

  public:
    // Default constructor
    Money() {
      dollars = 0;
      cents = 0;
    }

    // constructor that sets cents = 0
    Money(int d, int c = 0) {
      dollars = d;
      cents = c;
    }

    // constructor that takes double as a param
    Money(double value);

    // copy constructor of Money
    Money(const Money &m2) {dollars = m2.dollars; cents = m2.cents; }

    // destructor of Money
    ~Money() {
      cout << "My wallet is now empty." << endl;
    }

    // “set” method to set the amount of dollars and cents using individual integer values
    void set(int d, int c) {
      dollars = d;
      cents = c;
    }

    // “set” method to set the amount of dollars and cents using a double
    void set(double value);

    // "increase" method
    void increase(int d = 0, int c = 0);

    // "decrease method"
    void decrease(int d = 0, int c = 0);

    void show() {
      // displying the total amount
      double totalAmount = double(dollars) + (double(cents)/double(100));
      cout << "$" << fixed << setprecision(2) << totalAmount << endl;
    }

    friend Money& operator+=(Money& curr, const Money& m);

    friend Money& operator+=(Money& m, double value);

    friend istream &operator>>(istream& is, Money& m) {
      is>> m.dollars >> m.cents;
      return is;
    }

    friend ostream& operator<<(ostream& os, const Money&m) {
      double total = double(m.dollars) + (double(m.cents)/double(100));
      os << "$" << fixed << setprecision(2) << total << endl;
      return os;
    }

    friend bool operator>(const Money& lhs, const Money& rhs);

    friend bool operator<(const Money& lhs, const Money& rhs);

    friend bool operator==(const Money& lhs, const Money& rhs);

    friend bool operator!=(const Money& lhs, const Money& rhs);
};

void moneyProblem();
