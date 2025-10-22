#include <iostream>
#include <math.h>
#include <iomanip>
#include <string>
#include <vector>
#include <iostream>
#include <string>

using namespace std;

void safeArrayProblemExtraCredit();

int main() {
  safeArrayProblemExtraCredit();
  return 0;
}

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

    void addItems(int howMany, int value = 0);

    int at(int index);

    void put(int index, int data);

    void put(int index, int* data, int howMany);

    void copyTo(vector<int> &v) {
      for (int i = 0; i < sizeOfLst; i++) {
        v.push_back(listOfInts[i]);
      }
    }

    int size() {
      return sizeOfLst;
    }

    void clear() {
      delete[] listOfInts;
      listOfInts = nullptr;
      sizeOfLst = 0;
    }
};

class ArrayBoundsException {
  private:
    SafeArray* s;
    int index;
  public:
    ArrayBoundsException(SafeArray& arr, int idx) {
      // Since the instance of ArrayBoundsException is deleted once we
      // come out of the try catch block and consequently the SafeArray also ends up
      // being deleted (which we don't want), we have to allocate memory for the safe
      // array within the ArrayBoundsException class
      s = new SafeArray();
      *s = arr;
      index = idx;
    }
    void what() {
      cout << "A boundary error has occured. " << endl;
      cout << "The current size of the SafeArray is " << s -> size() << endl;
      cout << "The index trying to be accessed is " << index << endl;
      cout << endl;
    }
};

// add items
void SafeArray::addItems(int howMany, int value) {
  int newSize = sizeOfLst + howMany;
  int* newLst = new int[newSize];
  for (int i = 0; i < sizeOfLst; i++) {
    newLst[i] = listOfInts[i];
  }
  for (int i = sizeOfLst; i < newSize; i++) {
    newLst[i] = value;
  }
  // free the memory
  delete[] listOfInts;
  listOfInts = newLst;
  sizeOfLst = newSize;
}

// at method
int SafeArray::at(int index) {
  if (index < 0 || index >= sizeOfLst) {
    throw ArrayBoundsException(*this, index);
  }
  return listOfInts[index];
}

void SafeArray::put(int index, int data) {
  if (index < 0 || index >= sizeOfLst) {
    throw ArrayBoundsException(*this, index);
  }
  listOfInts[index] = data;
}

void SafeArray::put(int index, int* data, int howMany) {
  if (index < 0 || index >= sizeOfLst) {
    throw ArrayBoundsException(*this, index);
  }
  for (int i = index; i < index + howMany; i++) {
    if (i < 0 || i >= sizeOfLst) {
      throw ArrayBoundsException(*this, index);
    }
    listOfInts[i] = data[i-index];
  }
}

void safeArrayProblemExtraCredit() {

  cout << "Initalizing a safearray of size 5 with the elements 6 5 9 3 10." << endl;
  int arr[] = {6, 5, 9, 3, 10};
  SafeArray* s2 = new SafeArray(arr, 5);
  cout << "Expected size is 5" << endl;
  cout << "Size is " << s2 -> size() << endl;
  cout << endl;

  cout << "Testing the at method" << endl;
  cout << "Expected value at location 2 (which is the third element) is 9: " << endl;
  int num = s2 -> at(2);
  cout << "The output is " << num << endl;
  cout << endl;

  cout << "Testing the at method" << endl;
  cout << "Expected value at location -1 (invalid location) should throw an exception: " << endl;
  try {
    int num = s2 -> at(-1);
  }
  catch (ArrayBoundsException& e) {
    cout << "Calling the what() function within the exception" << endl;
    e.what();
  }

  cout << "Testing the put method" << endl;
  cout << "Expected value at location 5 (which is the sixth element and so out of bounds) should throw an exception: " << endl;
  try {
    s2 -> put(5, 20);
  }
  catch (ArrayBoundsException& e) {
    cout << "Calling the what() function within the exception" << endl;
    e.what();
  }

  cout << "Deleting the array that was created." << endl;
  delete s2;
}
