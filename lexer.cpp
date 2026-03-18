#include <iostream>
#include <fstream>    // needed to open and read files
#include <string>
#include <vector>     // to store list of tokens
#include <cctype>     // gives us isdigit(), isalpha()
#include "token.h"    // our Token struct and TokenType enum

using namespace std;
vector<Token> tokens;  // this is our output — a list of tokens
void tokenize(const string& filename) {
    ifstream file(filename);  // open the file
    if (!file) {
        cerr << "Error: cannot open " << filename << "\n";
        exit(1);  // stop everything if file not found
    }
    string word;

    while (file >> word) {   // read one word at a time, stops at spaces
        Token token;

        if (word == "maan_lo" || word == "dikhao") {
            token = {KEYWORD, word};
        }
        else if (word == "=") {
            token = {ASSIGN, word};
        }
        else if (isdigit(word[0])) {   // if first character is a digit
            token = {NUMBER, word};
        }
        else {
            token = {IDENTIFIER, word};  // must be a variable name
        }

        // DEBUG: print what we found
        cout << "[LEX] " << token.value << "\n";

        tokens.push_back(token);  // add to our list — AFTER classifying
    }
     // Mark end of file
    tokens.push_back({END, ""});
    cout << "[LEX] END\n";
}