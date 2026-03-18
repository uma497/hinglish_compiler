#include <iostream>
#include <map>
#include <vector>
#include "token.h"

using namespace std;
extern vector<Token> tokens;
extern int pos;
map<string,int> symbolTable;
void executeDeclaration()
{
    pos++; // skip maan_lo

    string var = tokens[pos].value;
    pos++; // identifier

    pos++; // =

    int value = stoi(tokens[pos].value);
    pos++; // number

    symbolTable[var] = value;

    cout << "Stored " << var << " = " << value << endl;
}
void executePrint()
{
    pos++; // skip dikhao

    string a = tokens[pos].value;
    pos++;

    pos++; // +

    string b = tokens[pos].value;
    pos++;

    int result = symbolTable[a] + symbolTable[b];

    cout << "Output: " << result << endl;
}
void runProgram()
{
    while (pos < tokens.size() && tokens[pos].type != END)
    {
        if (tokens[pos].value == "maan_lo")
        {
            executeDeclaration();
        }
        else if (tokens[pos].value == "dikhao")
        {
            executePrint();
        }
        else
        {
            cout << "Runtime error\n";
            return;
        }
    }
}