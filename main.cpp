#include <iostream>
#include <vector>
#include "token.h"

using namespace std;
void parse();
void generateCode(const string& outputFile);
// These are defined in other files
// extern means "trust me, it exists somewhere else"
extern vector<Token> tokens;
void tokenize(const string& filename);
int main(int argc, char* argv[]) {
    string inputFile = (argc > 1) ? argv[1] : "input.hgl";
    cout << "=== Hinglish Compiler ===\n";
    cout << "Reading: " << inputFile << "\n\n";
    // Stage 1: Lexer
    cout << "--- Stage 1: Lexer ---\n";
    tokenize(inputFile);
    // add after tokenize() call in main()
parse();
string outputFile = "output.cpp";
generateCode(outputFile);
    // Print all tokens to verify
    cout << "\nTokens found:\n";
    for (int i = 0; i < tokens.size(); i++) {
        cout << "  [" << i << "] ";

        switch (tokens[i].type) {
            case KEYWORD:    cout << "KEYWORD    "; break;
            case IDENTIFIER: cout << "IDENTIFIER "; break;
            case NUMBER:     cout << "NUMBER     "; break;
            case ASSIGN:     cout << "ASSIGN     "; break;
            case END:        cout << "END        "; break;
        }

        cout << "\"" << tokens[i].value << "\"\n";
    }
     cout << "\nDone.\n";
    return 0;
}