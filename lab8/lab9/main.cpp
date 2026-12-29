#include <iostream>
#include <fstream>
#include <string>

using namespace std;

struct PairItem {
    string w;
    int cnt;
};

bool isLat(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

char toLow(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c + ('a' - 'A');
    }
    return c;
}

int findWord(PairItem* arr, int sz, const string& target) {
    for (int i = 0; i < sz; i++) {
        if (arr[i].w == target) {
            return i;
        }
    }
    return -1;
}

void pushWord(PairItem*& arr, int& sz, int& cap, const string& newW) {
    int pos = findWord(arr, sz, newW);
    if (pos != -1) {
        arr[pos].cnt++;
        return;
    }

    if (sz >= cap) {
        int newCap = cap * 2;
        PairItem* temp = new PairItem[newCap];
        for (int i = 0; i < sz; i++) {
            temp[i] = arr[i];
        }
        delete[] arr;
        arr = temp;
        cap = newCap;
    }

    arr[sz].w = newW;
    arr[sz].cnt = 1;
    sz++;
}

void sortDict(PairItem* arr, int sz) {
    for (int i = 0; i < sz - 1; i++) {
        for (int j = 0; j < sz - i - 1; j++) {
            if (arr[j].cnt < arr[j + 1].cnt) {
                PairItem t = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = t;
            }
        }
    }
}

void parseFile(ifstream& fin, PairItem*& arr, int& sz, int& cap) {
    string line;
    while (getline(fin, line)) {
        string buf = "";
        for (int i = 0; i <= line.length(); i++) {
            if (i < line.length() && isLat(line[i])) {
                buf += toLow(line[i]);
            }
            else {
                if (!buf.empty()) {
                    pushWord(arr, sz, cap, buf);
                    buf = "";
                }
            }
        }
    }
}

void writeOut(ofstream& fout, PairItem* arr, int sz, int k) {
    bool any = false;
    for (int i = 0; i < sz; i++) {
        if (arr[i].cnt >= k) {
            fout << arr[i].w << " " << arr[i].cnt << "\n";
            any = true;
        }
    }
    if (!any) {
        fout << "Слова, встречающиеся не менее " << k << " раз, не найдены.\n";
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    ifstream fin("input.txt");
    if (!fin.is_open()) {
        cout << "Ошибка: не удалось открыть файл input.txt" << endl;
        return 0;
    }

    int k;
    cout << "Введите минимальное количество повторений K: ";
    cin >> k;

    if (cin.fail() || k <= 0) {
        cout << "Ошибка: K должно быть натуральным числом." << endl;
        fin.close();
        return 0;
    }

    int cap = 10;
    int sz = 0;
    PairItem* dict = new PairItem[cap];

    parseFile(fin, dict, sz, cap);
    fin.close();

    if (sz == 0) {
        cout << "В файле нет латинских слов." << endl;
        delete[] dict;
        return 0;
    }

    sortDict(dict, sz);

    ofstream fout("output.txt");
    if (!fout.is_open()) {
        cout << "Ошибка: не удалось создать файл output.txt" << endl;
        delete[] dict;
        return 0;
    }

    writeOut(fout, dict, sz, k);
    fout.close();

    cout << "Результат записан в output.txt" << endl;

    delete[] dict;
    return 0;
}
