#include <iostream>
#include <math.h>
#include <iomanip>
#include <string>
#include <vector>
#include <iostream>
#include <string>
#include <fstream>
#include <set>

#define X "X"
#define O "O"

using namespace std;

class Board {
private:
  string** board;
  int boardSize;
  set<pair<int, int> > emptyLocations;
  string startingSymbol;
public:
  Board(int size, string start) {
    startingSymbol = start;
    boardSize = size;

    // allocate memory for the board
    board = new string*[size];
    while (board == nullptr) {
      board = new string*[size];
    }

    for (int row = 0; row < size; row++) {
      board[row] = string[size];
      while (board[row] == nullptr) {
        board[row] = new string[size];
      }
    }

    // initialize the board to have empty strings and
    // fill up the set of empty locations with all the locations
    for (int row = 0; row < size; row++) {
      for (int col = 0; col < size; col++) {
        board[row][col] = "";
        emptyLocations.insert(make_pair(row, col));
      }
    }
  }

  ~Board() {
    for (int i = 0; i < boardSize; i++) {
      delete[] board[i];
    }
    delete[] board;
    emptyLocations.clear();
  }

  void printBoard() {
    for (int row = 0; row < boardSize; row++) {
      for (int col = 0; col < boardSize; col++) {
        if (board[row][col] == "") {
          cout << "_ ";
        }
        else {
          cout << board[row][col] << " ";
        }
      }
      cout << endl;
    }
    cout << endl;
  }

  // returns a pair consisting of a bool that tells us whether a winner was found
  // if no winner is found, the expected output is <false, -1>
  // in case of a tie, the expected output is <true, -1>
  // otherwise, it is <true, playerNumber> where playerNumber is 1 or 2
  pair<bool, int> winnerFound(string currentPlayer) {
    // checking columns
    for (int row = 0; row < boardSize; row++) {
      string initialVal = board[row][0];
      //checking if the initial spot is empty, because if it is empty then no winning combinations can be achieved
      if (initialVal != "") {
        for (int col = 1; col < boardSize; col++) {
          // if any of the spots are not equal to initial_val, then the loop breaks
          if (board[row][col] != initialVal) {
            break;
          }
          // checks for if we are at the end of the column, meaning every spot along the column had the same character
          if (col == boardSize - 1) {
            // return the winner
            if (currentPlayer != startingSymbol) {
              return make_pair(true, 1);
            }
            else {
              return make_pair(true, 2);
            }
          }
        }
      }
    }

    // checking rows
    for (int col = 0; col < boardSize; col++) {
      string initialVal = board[0][col];
      if (initialVal != "") {
        for (int row = 1; row < boardSize; row++) {
          if (board[row][col] != initialVal) {
            break;
          }
          if (row == boardSize - 1) {
            if (currentPlayer != startingSymbol) {
              return make_pair(true, 1);
            }
            else {
              return make_pair(true, 2);
            }
          }
        }
      }
    }

    // checking left diagonal (\)
    string initialVal = board[0][0];
    if (initialVal != "") {
      for (int pos = 1; pos < boardSize; pos++) {
        if (board[pos][pos] != initialVal) {
          break;
        }
        if (pos == boardSize - 1) {
          if (currentPlayer != startingSymbol) {
            return make_pair(true, 1);
          }
          else {
            return make_pair(true, 2);
          }
        }
      }
    }

    // checking right diagonal (/)
    initialVal = board[0][boardSize - 1];
    if (initialVal != "") {
      for (int pos = 1; pos < boardSize; pos++) {
        if (board[pos][boardSize - 1 - pos] != initialVal) {
          break;
        }
        if (pos == boardSize - 1) {
          if (currentPlayer != startingSymbol) {
            return make_pair(true, 1);
          }
          else {
            return make_pair(true, 2);
          }
        }
      }
    }

    // if we did not find any winner but there are no empty locations left, then there was a getline
    if (emptyLocations.size() == 0) {
      return make_pair(true, -1);
    }
    else {
      return make_pair(false, -1);
    }
  }

  // returns 1 if player 1 won, 2 if player 2 won and -1 if there was a tie
  int play(string beginningSymbol) {
    string curr = beginningSymbol;
    pair<bool, int> winner = winnerFound(curr);
    while (!winner.first) {
      cout << "The current board is: " << endl;
      printBoard();
      cout << "Next player's turn!" << endl;
      string input = "";
      int rowNum = -1;
      while (rowNum < 0 || rowNum >= boardSize) {
        cout << "Please enter a row number" << endl;
        cout << "The row number should be between 0 and " << (boardSize - 1) << endl;
        cin >> input;
        try {
          rowNum = stoi(input);
        }
        catch (...) {
          cout << "Please enter an int!" << endl;
          rowNum = -1;
        }
      }

      int colNum = -1;
      while (colNum < 0 || colNum >= boardSize) {
        cout << "Please enter a column number" << endl;
        cout << "The column number should be between 0 and " << (boardSize - 1) << endl;
        cin >> input;
        try {
          colNum = stoi(input);
        }
        catch (...) {
          cout << "Please enter an int!" << endl;
          colNum = -1;
        }
      }
      while (emptyLocations.find(make_pair(rowNum, colNum)) == emptyLocations.end()) {
        cout << "Please enter an empty location as seen in the map" << endl;
        rowNum = -1;
        while (rowNum < 0 || rowNum >= boardSize) {
          cout << "Please enter a row number" << endl;
          cout << "The row number should be between 0 and " << (boardSize - 1) << endl;
          cin >> input;
          try {
            rowNum = stoi(input);
          }
          catch (...) {
            cout << "Please enter an int!" << endl;
            rowNum = -1;
          }
        }
        colNum = -1;
        while (colNum < 0 || colNum >= boardSize) {
          cout << "Please enter a column number" << endl;
          cout << "The column number should be between 0 and " << (boardSize - 1) << endl;
          cin >> input;
          try {
            colNum = stoi(input);
          }
          catch (...) {
            cout << "Please enter an int!" << endl;
            colNum = -1;
          }
        }
      }

      // the row, col pair found at this point is empty
      board[rowNum][colNum] = curr;
      emptyLocations.erase(make_pair(rowNum, colNum));
      if (curr == X) {
        curr = O;
      }
      else {
        curr = X;
      }
      winner = winnerFound(curr);
    }

    return winner.second;
  }
};

int main()
{
  fstream newFile;
  newFile.open("param.txt");
  string newLine;

  int sizeOfBoard = -1;
  string firstPlayerSymbol = "";
  int numRounds = -1;

  if (newFile.is_open()){
    bool works = true;
    if (getline(newFile, newLine)) {
      try {
        sizeOfBoard = stoi(newLine);
        if (sizeOfBoard < 3) {
          cout << "The first element in the file should be an int value greater than 2." << endl;
          cout << "Please try again after modifying the input file." << endl;
          works = false;
        }
      }
      catch (...) {
        cout << "The first element in the file should be an int value greater than 2." << endl;
        cout << "Please try again after modifying the input file." << endl;
        works = false;
      }
    }
    else {
      cout << "There should be 3 lines! Please try again after modifying the input file." << endl;
      works = false;
    }

    if (works && getline(newFile, newLine)) {
      firstPlayerSymbol = newLine;
      if (firstPlayerSymbol != X && firstPlayerSymbol != O) {
        cout << "The second line should either have an X or an O" << endl;
        cout << "Please try again after modifying the input file." << endl;
        works = false;
      }
    }
    else {
      cout << "There should be 3 lines! Please try again after modifying the input file." << endl;
      works = false;
    }

    if (works &&  getline(newFile, newLine)) {
      try {
        numRounds = stoi(newLine);
        if (numRounds < 1) {
          cout << "There has to be at least one round." << endl;
          cout << "Please try again after modifying the input file." << endl;
          works = false;
        }
      }
      catch (...) {
        cout << "The third line should have a number greater than 0." << endl;
        cout << "Please try again after modifying the input file." << endl;
        works = false;
      }
    }
    else {
      cout << "There should be 3 lines! Please try again after modifying the input file." << endl;
      works = false;
    }

    if (!works) {
      return 0;
    }
  }
  else {
    cout << "File did not open! Please ensure that the name of the file is param.txt and try again." << endl;
    return 0;
  }

  // at this point, we have the values for the size of the board, the symbol of the first player
  // and number of rounds;
  int scores[numRounds];
  for (int i = 0; i < numRounds; i++) {
    cout << endl;
    cout << "NEW ROUND!" << endl;
    Board* newBoard = new Board(sizeOfBoard, firstPlayerSymbol);
    scores[i] = newBoard->play(firstPlayerSymbol);
    if (scores[i] == 1) {
      cout << "Player 1 won this round!" << endl;
    }
    else if (scores[i] == 2) {
      cout << "Player 2 won this round!" << endl;
    }
    else {
      cout << "There was a tie!" << endl;
    }
    delete newBoard;
  }

  int firstPlayerScore = 0;
  int secondPlayerScore = 0;
  for (int i = 0; i < numRounds; i++) {
    if (scores[i] == 1) {
      firstPlayerScore += 1;
    }
    else if (scores[i] == 2) {
      secondPlayerScore += 1;
    }
    // otherwise the score is -1 meaning there was a tie
    // in that case, nobody gets a point
  }

  if (firstPlayerScore > secondPlayerScore) {
    cout << "Player 1 has won!" << endl;
  }
  else if (firstPlayerScore < secondPlayerScore) {
    cout << "Player 2 has won!" << endl;
  }
  else {
    cout << "There was an overall tie!" << endl;
  }
  cout << "Ending the game. Goodbye!" << endl;
  return 0;
}
