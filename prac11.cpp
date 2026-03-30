#include <iostream>
#include <stack>
#include <vector>
#include <string>
#include <cctype>
using namespace std;

// Check precedence
int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

// Convert infix to postfix
vector<string> infixToPostfix(string expr) {
    stack<char> st;
    vector<string> output;

    for (int i = 0; i < expr.length(); i++) {
        char ch = expr[i];

        if (isspace(static_cast<unsigned char>(ch))) {
            continue;
        }

        // If digit (handle multi-digit numbers)
        if (isdigit(ch)) {
            string num = "";
            while (i < expr.length() && isdigit(expr[i])) {
                num += expr[i];
                i++;
            }
            i--;
            output.push_back(num);
        }
        else if (ch == '(') {
            st.push(ch);
        }
        else if (ch == ')') {
            while (!st.empty() && st.top() != '(') {
                output.push_back(string(1, st.top()));
                st.pop();
            }
            st.pop();
        }
        else { // operator
            while (!st.empty() && precedence(st.top()) >= precedence(ch)) {
                output.push_back(string(1, st.top()));
                st.pop();
            }
            st.push(ch);
        }
    }

    while (!st.empty()) {
        output.push_back(string(1, st.top()));
        st.pop();
    }

    return output;
}

// Generate quadruples
void generateQuadruples(vector<string> postfix) {
    stack<string> st;
    int tempCount = 1;

    cout << "\nQuadruple Table:\n";
    cout << "Op\tArg1\tArg2\tResult\n";

    for (string token : postfix) {
        if (token != "+" && token != "-" && token != "*" && token != "/") {
            st.push(token);
        }
        else {
            string op2 = st.top(); st.pop();
            string op1 = st.top(); st.pop();

            string temp = "t" + to_string(tempCount++);
            cout << token << "\t" << op1 << "\t" << op2 << "\t" << temp << endl;

            st.push(temp);
        }
    }
}

// MAIN
int main() {
    string expr;
    cout << "Enter expression: ";
    getline(cin, expr);

    vector<string> postfix = infixToPostfix(expr);
    generateQuadruples(postfix);

    return 0;
}