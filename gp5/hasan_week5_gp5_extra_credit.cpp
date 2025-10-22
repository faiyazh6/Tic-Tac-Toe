// Name: Faiyaz Hasan
// Assignment Name: Game Project 5
// File Name: hasan_week5_gp5
// A Mac was used to compile

#include <fstream>

using namespace std;

int main() {
  fstream newFile;
  // open a file to perform write operation using file object
  newFile.open("faiyaz_gp5_story.txt");
  string newLine;
  MyList scenes;
  string newScene = "";
  vector<pair<string, int> > vec;
  //checking whether the file is open
  if (newFile.is_open()){
    //read data from file object and put it into string
    while(getline(newFile, newLine)){
       if (newLine.substr(0, 2) == "@s") {
         // add information about the previous scene to the array
         if (newScene != "") {
           Data nextScene(newScene, vec);
           scenes.append(&nextScene);
           newScene = "";
           vec.clear();
         }
         size_t posScene = newLine.find(" ");
         newScene = newLine.substr(posScene+1);
       }
       else if (newLine.substr(0, 2) == "@p") {
         size_t posPrompt = newLine.find(" ");
         string prompt = newLine.substr(posPrompt+1);
         getline(newFile, newLine);
         int nextScene = stoi(newLine);
         pair<string, int> newPair(prompt, nextScene);
         vec.push_back(newPair);
       }
       else if (newLine.substr(0, 2) != "@0") {
         newScene += newLine;
       }
       cout << "At the end of the loop" << endl;
       scenes.display();
    }

    if (newScene!= "") {
      Data nextScene(newScene, vec);
      scenes.append(&nextScene);
      newScene = "";
      vec.clear();
    }
    //close the file object
    newFile.close();
  }

  string questions[10];
  newFile.open("faiyaz_gp5_questions.txt");
  if (newFile.is_open()){
    string question;
    int i = 0;
    while (getline(newFile, question)) {
      questions[i++] = question;
    }
    newFile.close();
  }

  // Scene s = scenes[0];
  Data* currScene = scenes.getBegin();
  int j = 0;
  while (true){
    // output the scene
    cout << currScene->getData().scene << endl;
    // output the question
    cout << questions[j] << endl;
    // if this is not the end of the story, print the prompts
    if (!(currScene->getData().prompts).empty()) {
      int n;
      for (int i = 0; i < currScene->getData().prompts.size(); i++) {
        cout << "Press " << i+1 << " for this option." << endl;
        cout << currScene->getData().prompts[i].first << endl;
      }
      cin >> n;
      int nextLoc = currScene->getData().prompts[n-1].second - 1;
      currScene = scenes.getScene(nextLoc);
      j = nextLoc;
    }
    else {
      // done with the story
      break;
    }
  }

  return 0;
}
