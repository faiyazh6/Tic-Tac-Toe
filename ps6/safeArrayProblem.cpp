#include "safeArrayProblem.h"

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

int SafeArray::at(int index) {
  if (index < 0 || index >= sizeOfLst) {
    throw string("Out of bounds");
  }
  return listOfInts[index];
}

void SafeArray::put(int index, int data) {
  if (index < 0 || index >= sizeOfLst) {
    throw string("Out of bounds");
  }
  listOfInts[index] = data;
}

void SafeArray::put(int index, int* data, int howMany) {
  if (index < 0 || index >= sizeOfLst) {
    throw string("Out of bounds");
  }
  for (int i = index; i < index + howMany; i++) {
    if (i < 0 || i >= sizeOfLst) {
      throw string("Out of bounds");
    }
    listOfInts[i] = data[i-index];
  }
}

void SafeArray::copyTo(vector<int> &v) {
  for (int i = 0; i < sizeOfLst; i++) {
    v.push_back(listOfInts[i]);
  }
}

void SafeArray::clear() {
  delete[] listOfInts;
  listOfInts = nullptr;
  sizeOfLst = 0;
}

void safeArrayProblem() {
  cout << "Testing Safe Array:" << endl;
  cout << "Testing default constructor and the size method:" << endl;
  cout << "Expected size is 0" << endl;
  SafeArray* s1 = new SafeArray();
  cout << "Size is: " << s1 -> size() << endl;
  cout << endl;

  cout << "Testing constructor with initalizer list" << endl;
  int arr[] = {1, 2, 3, 4};
  SafeArray* s2 = new SafeArray(arr, 4);
  cout << "Expected size is 4" << endl;
  cout << "Size is " << s2 -> size() << endl;
  cout << endl;

  cout << "Testing copy constructor" << endl;
  SafeArray* s3 = s2;
  cout << "Expected size is 4" << endl;
  cout << "Size is " << s3 -> size() << endl;
  cout << "Expected values are 1 2 3 4" << endl;
  cout << "First value is " << s3 -> at(0) << endl;
  cout << "Second value is " << s3 -> at(1) << endl;
  cout << "Third value is " << s3 -> at(2) << endl;
  cout << "Fourth value is " << s3 -> at(3) << endl;
  cout << endl;

  cout << "Testing add items and copy to method:" << endl;
  cout << "Adding 3 more items with value = 2" << endl;
  s2 -> addItems(3, 2);
  cout << "Expected size is 7 and the items shoudl be 1 2 3 4 2 2 2" << endl;
  cout << "Size is " << s2 -> size() << endl;
  cout << "Copying the items to a vector" << endl;
  vector<int> vec;
  s2 -> copyTo(vec);
  cout << "The elements are: " << endl;
  for (int i = 0; i < vec.size(); i++) {
    cout << "Value is " << vec[i] << endl;
  }
  cout << endl;

  cout << "Testing the at method" << endl;
  cout << "Expected value at location 2 (which is the third element) is 3: " << endl;
  int num = s2 -> at(2);
  cout << "The output is " << num << endl;
  cout << endl;

  cout << "Testing the put methods:" << endl;
  cout << "Entering 8 at location 3 (4th element)" << endl;
  s2 -> put(3, 8);
  cout << "Value at location 3 (4th element) is " << s2 -> at(3) << endl;
  cout << endl;

  cout << "Entering 5 6 7 at locations 4 (5th element), 5 (6th element) and 6 (7th element):" << endl;
  int* d = new int[3];
  d[0] = 5;
  d[1] = 6;
  d[2] = 7;
  cout << "Old value at location 4 (5th element) is " << s2 -> at(4) << endl;
  cout << "Old value at location 5 (6th element) is " << s2 -> at(5) << endl;
  cout << "Old value at location 6 (7th element) is " << s2 -> at(6) << endl;
  s2 -> put(4, d, 3);
  cout << "New value at location 4 (5th element) is " << s2 -> at(4) << endl;
  cout << "New value at location 5 (6th element) is " << s2 -> at(5) << endl;
  cout << "New value at location 6 (7th element) is " << s2 -> at(6) << endl;
  cout << endl;

  cout << "Testing exception works" << endl;
  try {
    s2 -> at(10);
  }
  catch (string e) {
    cout << "Inside the exception:" << endl;
    cout << e << endl;
  }
  cout << endl;


  cout << "Testing the clear method" << endl;
  cout << "Expected new size is 0" << endl;
  cout << "Old size is " << s2 -> size() << endl;
  s2 -> clear();
  cout << "New size is " << s2 -> size() << endl;
  cout << endl;

  cout << "Testing the destructor" << endl;
  delete s1;
}
