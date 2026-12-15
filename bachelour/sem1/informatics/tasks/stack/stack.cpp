#include <iostream>
#include <string>
#include <stack>
using namespace std;

bool Para(char open, char close) {
    if (open == '(' && close == ')') return true;
    if (open == '[' && close == ']') return true;
    if (open == '{' && close == '}') return true;
    return false;
}

bool proverkastr(string str) {
    stack<char> s;

    for (int i = 0; i < str.length(); i++) {
        char ch = str[i];

        if (ch == '(' || ch == '[' || ch == '{') {
            s.push(ch);
        } else if (ch == ')' || ch == ']' || ch == '}') {
            if (s.empty()) {
                return false;
            }

            char topChar = s.top();

            if (Para(topChar, ch) == false) {
                return false;
            }
            s.pop();
        }
    }

    if (s.empty()) {
        return true;
    } else {
        return false;
    }
}

int main() {
    string test;
    cout << "Введите скобки: ";
    cin >> test;

    if (proverkastr(test) == true) {
        cout << "Скобки расположены верно" << endl;
    } else {
        cout << "Скобки расположены неверно" << endl;
    }
    return 0;
}