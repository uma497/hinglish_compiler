#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cctype>
#include "token.h"

using namespace std;

vector<Token> tokens;

void tokenize(const string& filename) {
    ifstream file(filename);
    if (!file) {
        cerr << "Error: cannot open " << filename << "\n";
        exit(1);
    }

    string word;
    while (file >> word) {
        Token token;

        if (word == "maan_lo" || word == "dikhao") {
            token = {KEYWORD, word};
        }
        else if (word == "=") {
            token = {ASSIGN, word};
        }
        else if (isdigit(word[0])) {
            token = {NUMBER, word};
        }
        else {
            token = {IDENTIFIER, word};
        }

        cout << "[LEX] " << token.value << "\n";
        tokens.push_back(token);
    }

    tokens.push_back({END, ""});
    cout << "[LEX] END\n";
}