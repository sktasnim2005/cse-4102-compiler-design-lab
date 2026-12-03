#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
using namespace std;

bool isNonEmptyLine(const string &line) {
    for (unsigned char ch : line) {
        if (!isspace(ch)) return true;
    }
    return false;
}

void analyzeSourceCode(ifstream &input, ofstream &output) {
    string line;
    long long totalLines = 0;
    long long nonEmptyLines = 0;
    long long emptyLines = 0;
    long long totalChars = 0;

    output << "========== SOURCE CODE ANALYSIS ==========\n";

    while (getline(input, line)) {
        if(!line.empty() && line.back() == '\r'){
            line.pop_back();
        }

        totalLines++;
        totalChars += line.length();

        if(isNonEmptyLine(line)) nonEmptyLines++;
        else emptyLines++;

        output << "Line " << totalLines << ": " << line << "\n";
    }

    output << "========== STATISTICS ==========\n";
    output << "Total lines       : " << totalLines    << "\n";
    output << "Non-empty lines   : " << nonEmptyLines << "\n";
    output << "Empty lines       : " << emptyLines    << "\n";
    output << "Total characters  : " << totalChars    << "\n";
}

int main() {
    ifstream input("input.txt");
    if (!input.is_open()) {
        cerr << "Error: Could not open input.txt " << endl;
        return 1;
    }

    ofstream output("output.txt");
    if (!output.is_open()) {
        cerr << "Error: Could not create output.txt. " << endl;
        input.close();
        return 1;
    }

    analyzeSourceCode(input, output);

    input.close();
    output.close();

    cout << "Analysis completed successfully." << endl;
    return 0;
}
