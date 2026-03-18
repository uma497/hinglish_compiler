#include <iostream>
#include <vector>
#include "token.h"

using namespace std;

extern vector<Token> tokens;
void tokenize(const string& filename);
void parse();
void generateCode(const string& outputFile);

int main(int argc, char* argv[]) {
    string inputFile  = (argc > 1) ? argv[1] : "input.hgl";
    string outputFile = (argc > 2) ? argv[2] : "output.cpp";

    cout << "=== Hinglish Compiler ===\n";
    cout << "Reading: " << inputFile << "\n\n";

    cout << "--- Stage 1: Lexer ---\n";
    tokenize(inputFile);

    parse();

    generateCode(outputFile);

    return 0;
}