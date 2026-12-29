#include <iostream>
#include <string>

using namespace std;

bool checkRazd(char sym, const string& sep) {
    for (int i = 0; i < sep.length(); i++) {
        if (sym == sep[i]) {
            return true;
        }
    }
    return false;
}

bool onlyDigits(const string& w) {
    if (w.empty()) return false;
    for (int i = 0; i < w.length(); i++) {
        if (w[i] < '0' || w[i] > '9') {
            return false;
        }
    }
    return true;
}

int toNum(const string& w) {
    int val = 0;
    for (int i = 0; i < w.length(); i++) {
        val = val * 10 + (w[i] - '0');
    }
    return val;
}

bool isSimple(int x) {
    if (x <= 1) return false;
    for (int d = 2; d * d <= x; d++) {
        if (x % d == 0) {
            return false;
        }
    }
    return true;
}

string solveTask(const string& str, const string& sep) {
    string outStr = "";
    string buf = "";

    for (int i = 0; i <= str.length(); i++) {
        if (i == str.length() || checkRazd(str[i], sep)) {
            if (!buf.empty()) {
                if (onlyDigits(buf)) {
                    int temp = toNum(buf);
                    if (isSimple(temp)) {
                        if (!outStr.empty()) {
                            outStr += " ";
                        }
                        outStr += buf;
                    }
                }
                buf = "";
            }
        }
        else {
            buf += str[i];
        }
    }
    return outStr;
}

int main() {
    setlocale(LC_ALL, "Russian");

    string inp;
    string sep;

    cout << "Введите строку: ";
    getline(cin, inp);

    if (inp.empty()) {
        cout << "Ошибка: введена пустая строка. " << endl;
        return 0;
    }

    cout << "Введите символы-разделители ";
    getline(cin, sep);

    if (sep.empty()) {
        cout << "Ошибка: не заданы разделители." << endl;
        return 0;
    }

    string res = solveTask(inp, sep);

    if (res.empty()) {
        cout << "В строке не найдено слов, являющихся простыми числами. " << endl;
    }
    else {
        cout << "Результат: \"" << res << "\"" << endl;
    }

    return 0;
}
