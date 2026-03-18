#include <iostream>
#include <vector>
#include "token.h"

using namespace std;
// These hold what we find while parsing
// codegen will read from these
struct DeclInfo {
    string varName;
    string value;
};

vector<DeclInfo> declarations;
vector<string>   prints;
extern vector<Token> tokens;  // the list lexer filled
int pos = 0;                  // our current position in that list
// Returns the token we are currently looking at
Token cur() {
    return tokens[pos];
}
// Move the finger one step forward
void advance() {
    if (pos < tokens.size())
        pos++;
}
// Check if current token matches what we expect
// If yes → move forward. If no → print error and stop
void expect(TokenType type, string errorMsg) {
    if (cur().type != type) {
        cerr << "Parse error: " << errorMsg
             << " but got \"" << cur().value << "\"\n";
        exit(1);
    }
    advance();  // token matched, consume it
}
// Parse:  maan_lo x = 5
void parseDeclaration() {
    cout << "[PARSE] Declaration\n";
    advance();  // consume maan_lo

    string varName = cur().value;
    cout << "[PARSE]   var = " << varName << "\n";
    expect(IDENTIFIER, "expected variable name after maan_lo");

    expect(ASSIGN, "expected =");

    string value = cur().value;
    cout << "[PARSE]   value = " << value << "\n";
    expect(NUMBER, "expected number");

    // SAVE it
    declarations.push_back({varName, value});
}
// Parse:  dikhao x
void parsePrint() {
    cout << "[PARSE] Print\n";
    advance();  // consume dikhao

    string varName = cur().value;
    cout << "[PARSE]   var = " << varName << "\n";
    expect(IDENTIFIER, "expected variable name after dikhao");

    // SAVE it
    prints.push_back(varName);
}
// Main parse loop — keeps going until END token
void parse() {
    cout << "\n--- Stage 2: Parser ---\n";

    while (cur().type != END) {

        if (cur().value == "maan_lo") {
            parseDeclaration();
        }
        else if (cur().value == "dikhao") {
            parsePrint();
        }
        else {
            cerr << "Parse error: unknown statement \""
                 << cur().value << "\"\n";
            exit(1);
        }
    }

    cout << "[PARSE] Parsing successful!\n";
}

