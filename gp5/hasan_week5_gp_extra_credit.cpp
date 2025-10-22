// Faiyaz Hasan
// Assignment Name: Game Project 5 Extra Credit
// File Name: hasan_week5_gp5_extra_credit.cpp
// A Mac was used to compile

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
using namespace std;

class Scene
{
  public:
    string scene;
    vector< pair<string, int> > prompts;
};

class Data		// can go in a single linked list
{
private:
	Scene s;
	Data* next;
public:
	Data(string newScene, vector< pair<string, int> > vec) {
		s.scene = newScene;
		s.prompts = vec;
		next = nullptr;
	}

  ~Data() {
    cout << "Deleting: " << s.scene << endl;
  }

	Scene getData() {
		return s;
	}
	void display() const;
	friend class MyList;
};

void Data::display() const
{
	cout << "Scene is: " << s.scene << endl;
  int j = 0;
	for (int i = 0; i < s.prompts.size(); i++) {
    j++;
		cout << "Prompt " << j << " is " << s.prompts[i].first << " and the next scene is " << s.prompts[i].second << endl;
 	}
}

class MyList {		// this is the simgle linked list class
private:
	Data* head;
	Data* tail;
public:
	MyList() : head(nullptr), tail(nullptr) {}
  ~MyList() {
    Data* p = head;
    while (p) {
      Data* currScene = p;
      p = p->next;
      delete currScene;
    }

    cout << "Deleting list" << endl;
  }

	Data* getBegin() const
	{ return head; }

	Data* getEnd() const
	{ return tail; }

	void append(Data* p);	 // add new item to end of the list
	void prepend(Data* p);   // add new item to start of the list
	Data* getScene(int n);   // get the nth element in the list; if n = 0, we get the first element
	void display() const;
	bool isEmpty() const { return head == nullptr; }
};
void MyList::append(Data* p)
{
	if (isEmpty()) // this is the first one
	{
		head = tail = p;
	}
	else
	{
    cout << "Assigning tail next" << endl;
		tail->next = p;
		tail = p;
	}
}

/*
	Two cases:
	1. list is empty
	2. list is not empty
*/
void MyList::prepend(Data* p)
{
	if (isEmpty()) // this is the first one
	{
		head = tail = p;
	}
	else
	{
		p->next = head;
		head = p;
	}
}

Data* MyList::getScene(int n) {
	Data* p = head;
	while (n > 0) {
		p = p->next;
		n--;
	}
	return p;
}

void MyList::display() const
{
	if (isEmpty())
		cout << "No data in the list\n";
	else
	{
		cout << "Here is the data in the list:\n";
		Data* p = head;
		while (p != nullptr)		// fall out of loop when p= nullptr
		{
			p->display();	// display where p is pointing
			p = p->next;	//
		}
	}
}

int main() {
  fstream newFile;
  // open a file to perform write operation using file object
  newFile.open("faiyaz_gp5_story.txt");
  string newLine;

  // creating a linked list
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
           Data* d = new Data(newScene, vec);
           scenes.append(d);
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
    }

    if (newScene!= "") {
      Data* d = new Data(newScene, vec);
      scenes.append(d);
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
