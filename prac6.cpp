#include <iostream>
#include <string>
using namespace std;

string input;
int pos = 0;

void S();
void L();
void Ldash();

void error() {
    cout << "Invalid string";
    exit(0);
}

void match(char expected) {
    if (pos < input.length() && input[pos] == expected)
        pos++;
    else
        error();
}

// S → ( L ) | a
void S() {
    if (input[pos] == 'a') {
        match('a');
    }
    else if (input[pos] == '(') {
        match('(');
        L();
        match(')');
    }
    else {
        error();
    }
}

// L → S L’
void L() {
    S();
    Ldash();
}

// L’ → , S L’ | ε
void Ldash() {
    if (pos < input.length() && input[pos] == ',') {
        match(',');
        S();
        Ldash();
    }
    // else epsilon (do nothing)
}

int main() {
    cout << "Enter string: ";
    cin >> input;

    S();

    if (pos == input.length())
        cout << "Valid string";
    else
        cout << "Invalid string";

    return 0;
}