#include <vector>
#include <iostream>
#include <string>
#include <fstream>
#include <iterator>
#include <map>
#include <sstream>

using namespace std;

bool comparator(pair<string, int>& first, pair<string, int>& second) {
  return first.second > second.second;
}

void freqOfWords() {
  fstream newFile;
  newFile.open("ampie.txt");
  string newLine;

  // a map allows for words and their counts to be stored most efficiently
  map<string, int> freqDictionary;

  if (newFile.is_open()){
    while(getline(newFile, newLine)){
      // remove punctuations
      for (int i = 0, len = newLine.size(); i < len; i++) {
        if (ispunct(newLine[i])) {
          newLine.erase(i--, 1);
          len = newLine.size();
        }
      }
      // convert to lower case
      transform(newLine.begin(), newLine.end(), newLine.begin(), ::tolower);
      stringstream newLineStream(newLine);
      string word;
      while (newLineStream >> word) {
        map<string,int>::iterator itr = freqDictionary.find(word);
        if (itr == freqDictionary.end()) {
          // new key
          freqDictionary.insert(make_pair(word, 1));
        }
        else {
          // key already exists
          itr -> second += 1;
        }
      }
    }

    // copy the map to a vector so that we can sort the words from highest frequency
    // to lowest frequency
    vector<pair<string, int> > mapVec;
    for (map<string, int>::iterator it = freqDictionary.begin(); it != freqDictionary.end(); it++) {
      mapVec.push_back(make_pair(it->first, it->second));
    }

    // sort in descending order
    sort(mapVec.begin(), mapVec.end(), &comparator);

    for (int i = 0; i < mapVec.size(); i++) {
      cout << "Word is: \"" << mapVec[i].first << "\" and frequency is: " << mapVec[i].second << endl;
    }
  }
}

int main() {
  freqOfWords();
  return 0;
}
