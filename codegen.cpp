#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

struct Statement {
    string type;
    string varName;
    string value;
};

extern vector<Statement> statements;

void generateCode(const string& outputFile) {
    cout << "\n--- Stage 3: Code Generator ---\n";

    ofstream out(outputFile);
    if (!out) {
        cerr << "Error: cannot create " << outputFile << "\n";
        exit(1);
    }

    out << "#include <iostream>\n\n";
    out << "int main() {\n";

    for (auto& s : statements) {
        if (s.type == "decl") {
            string line = "    int " + s.varName + " = " + s.value + ";";
            out << line << "\n";
            cout << "[GEN] " << line << "\n";
        }
        else if (s.type == "print") {
            string line = "    std::cout << " + s.varName + " << \"\\n\";";
            out << line << "\n";
            cout << "[GEN] " << line << "\n";
        }
    }

    out << "    return 0;\n";
    out << "}\n";

    cout << "[GEN] Written to " << outputFile << "\n";
}