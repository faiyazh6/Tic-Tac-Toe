#include <iostream>
#include <math.h>
#include <iomanip>
#include <string>
#include <vector>
#include <iostream>
#include <string>

using namespace std;

class SafeArray {
  private:
    int* listOfInts;
    int sizeOfLst;

  public:
    // Default constructor
    SafeArray() {
      listOfInts = nullptr;
      sizeOfLst = 0;
    }

    // copy constructor
    SafeArray(const SafeArray &s2) {listOfInts = s2.listOfInts; sizeOfLst = s2.sizeOfLst; }

    // constructor with initializer list
    SafeArray(int* lst, int numElem) {
      listOfInts = new int[numElem];
      sizeOfLst = numElem;
      // pointing to the item in the array that we want to modify
      for (int i = 0; i < numElem; i++) {
        listOfInts[i] = lst[i];
      }
    }

    // destructor
    ~SafeArray() {
      delete[] listOfInts;
      cout << "Deleting items" << endl;
    }

    // return size of list
    int size() {
      return sizeOfLst;
    }

    // add items
    void addItems(int howMany, int value = 0);

    // at method
    int at(int index);

    // put data at location index
    void put(int index, int data);

    // put a range of data values into safe array
    void put(int index, int* data, int howMany);

    // copy safe array to a vector
    void copyTo(vector<int> &v);

    // clear all items from safe array
    void clear();
};

void safeArrayProblem();
