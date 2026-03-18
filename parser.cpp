#include <iostream>
#include <vector>
#include <string>
#include "token.h"

using namespace std;

extern vector<Token> tokens;
int pos = 0;

struct Statement {
    string type;
    string varName;
    string value;
};

vector<Statement> statements;

Token cur() {
    return tokens[pos];
}

void advance() {
    if (pos < tokens.size())
        pos++;
}

void expect(TokenType type, string errorMsg) {
    if (cur().type != type) {
        cerr << "Parse error: " << errorMsg
             << " but got \"" << cur().value << "\"\n";
        exit(1);
    }
    advance();
}

void parseDeclaration() {
    cout << "[PARSE] Declaration\n";
    advance();

    string varName = cur().value;
    cout << "[PARSE]   var = " << varName << "\n";
    expect(IDENTIFIER, "expected variable name");

    expect(ASSIGN, "expected =");

    string value = cur().value;
    cout << "[PARSE]   value = " << value << "\n";
    expect(NUMBER, "expected number");

    statements.push_back({"decl", varName, value});
}

void parsePrint() {
    cout << "[PARSE] Print\n";
    advance();

    string varName = cur().value;
    cout << "[PARSE]   var = " << varName << "\n";
    expect(IDENTIFIER, "expected variable name");

    statements.push_back({"print", varName, ""});
}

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
            cerr << "Parse error: unknown statement \"" << cur().value << "\"\n";
            exit(1);
        }
    }

    cout << "[PARSE] Done!\n";
}