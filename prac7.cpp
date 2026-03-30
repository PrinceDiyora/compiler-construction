#include <iostream>
#include <set>
#include <map>
#include <vector>
using namespace std;

map<char, vector<string>> prod;
map<char, set<char>> FIRST, FOLLOW;
set<char> nonTerm = {'S','A','B','C','D'};

void findFirst(char X) {
    for (auto rule : prod[X]) {
        if (!isupper(rule[0])) { // terminal or epsilon
            FIRST[X].insert(rule[0]);
        } else {
            for (char Y : rule) {
                findFirst(Y);
                bool hasEps = false;

                for (char ch : FIRST[Y]) {
                    if (ch == '#') hasEps = true;
                    else FIRST[X].insert(ch);
                }

                if (!hasEps) break;
            }
        }
    }
}

void findFollow(char X) {
    if (X == 'S') FOLLOW[X].insert('$');

    for (auto p : prod) {
        char A = p.first;
        for (auto rule : p.second) {
            for (int i = 0; i < rule.size(); i++) {
                if (rule[i] == X) {
                    if (i + 1 < rule.size()) {
                        char next = rule[i + 1];

                        if (!isupper(next))
                            FOLLOW[X].insert(next);
                        else {
                            for (char ch : FIRST[next]) {
                                if (ch != '#')
                                    FOLLOW[X].insert(ch);
                            }
                        }
                    } else if (A != X) {
                        for (char ch : FOLLOW[A])
                            FOLLOW[X].insert(ch);
                    }
                }
            }
        }
    }
}

int main() {
    // grammar (# = epsilon)
    prod['S'] = {"ABC", "D"};
    prod['A'] = {"a", "#"};
    prod['B'] = {"b", "#"};
    prod['C'] = {"(S)", "c"};
    prod['D'] = {"AC"};

    // FIRST
    for (char nt : nonTerm)
        findFirst(nt);

    // FOLLOW
    for (int i = 0; i < 3; i++)
        for (char nt : nonTerm)
            findFollow(nt);

    // print FIRST
    for (char nt : nonTerm) {
        cout << "First(" << nt << ") = {";
        bool first = true;
        for (char ch : FIRST[nt]) {
            if (!first) cout << ", ";
            cout << (ch == '#' ? 'ε' : ch);
            first = false;
        }
        cout << "}" << endl;
    }

    cout << endl;

    // print FOLLOW
    for (char nt : nonTerm) {
        cout << "Follow(" << nt << ") = {";
        bool first = true;
        for (char ch : FOLLOW[nt]) {
            if (!first) cout << ", ";
            cout << ch;
            first = false;
        }
        cout << "}" << endl;
    }

    return 0;
}