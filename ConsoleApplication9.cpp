// ConsoleApplication9.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <fstream>
#include <map>
#include <string>
#include <sstream>
#include <algorithm>

using namespace std;
string cleanWord(string word) {
    for (char& c : word) {
        if (ispunct(c)) {
            c = ' ';
        }
        else {
            c = tolower(c);
        }
    }
    word.erase(remove(word.begin(), word.end(), ' '), word.end());
    return word;
}
int main() {
    ifstream inFile("input.txt");
    ofstream outFile("output.txt");

    if (!inFile) {
        cout << "Помилка відкриття файлу!" << endl;
        return 1;
    }
    map<string, int> freq;
    string line, word;
    while (getline(inFile, line)) {
        stringstream ss(line);
        while (ss >> word) {
            word = cleanWord(word);
            if (!word.empty()) {
                freq[word]++;
            }
        }
    }
    cout << "Частотний словник:\n";
    for (const auto& pair : freq) {
        cout << pair.first << " : " << pair.second << endl;
        outFile << pair.first << " : " << pair.second << endl;
    }
    string mostFrequent;
    int maxCount = 0;
    for (const auto& pair : freq) {
        if (pair.second > maxCount) {
            maxCount = pair.second;
            mostFrequent = pair.first;
        }
    }
    cout << "\nНайчастіше слово: " << mostFrequent
        << " (" << maxCount << " разів)" << endl;
    outFile << "\nНайчастіше слово: " << mostFrequent
        << " (" << maxCount << " разів)" << endl;
    inFile.close();
    outFile.close();
    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
