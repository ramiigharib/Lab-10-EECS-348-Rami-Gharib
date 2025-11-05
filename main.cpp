// Name: Rami Gharib
// KUID: 3172803
// Lab: 10
// Description: String-based calculator performing manual addition on string doubles

#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
using namespace std;

// remove leading zeros
string trimZeros(string s) {
    int i = 0;
    bool neg = false;
    if (s[0] == '+' || s[0] == '-') {
        neg = (s[0] == '-');
        s = s.substr(1);
    }
    while (i < (int)s.size() - 1 && s[i] == '0' && s[i + 1] != '.')
        i++;
    s = s.substr(i);
    if (neg) s = "-" + s;
    return s;
}
// check if valid double
bool isValidDouble(string s) {
    if (s.empty()) return false;
    int i = 0, n = s.size();
    if (s[i] == '+' || s[i] == '-') i++;
    bool dot = false, digitBefore = false, digitAfter = false;
    for (; i < n; i++) {
        if (isdigit(s[i])) {
            if (!dot) digitBefore = true;
            else digitAfter = true;
        }
        else if (s[i] == '.') {
            if (dot) return false;
            dot = true;
        }
        else return false;
    }
    if (dot && (!digitBefore || !digitAfter)) return false;
    if (!digitBefore) return false;
    return true;
}
// pad strings for addition
void padStrings(string &a, string &b) {
    int posA = a.find('.');
    int posB = b.find('.');
    if (posA == string::npos) { a += ".0"; posA = a.find('.'); }
    if (posB == string::npos) { b += ".0"; posB = b.find('.'); }
    int leftA = posA, leftB = posB;
    int rightA = a.size() - posA - 1, rightB = b.size() - posB - 1;
    if (leftA < leftB) a.insert(0, leftB - leftA, '0');
    if (leftB < leftA) b.insert(0, leftA - leftB, '0');
    if (rightA < rightB) a.append(rightB - rightA, '0');
    if (rightB < rightA) b.append(rightA - rightB, '0');
}
// add positive decimal strings
string addStrings(string a, string b) {
    padStrings(a, b);
    reverse(a.begin(), a.end());
    reverse(b.begin(), b.end());
    string result = "";
    int carry = 0;
    for (size_t i = 0; i < a.size(); i++) {
        if (a[i] == '.') {
            result.push_back('.');
            continue;
        }
        int sum = (a[i] - '0') + (b[i] - '0') + carry;
        carry = sum / 10;
        sum %= 10;
        result.push_back(sum + '0');
    }
    if (carry) result.push_back(carry + '0');
    reverse(result.begin(), result.end());
    return trimZeros(result);
}
int main() {
    string filename;
    cout << "Enter filename: ";
    cin >> filename;
    ifstream fin(filename);
    if (!fin) {
        cout << "File not found!" << endl;
        return 1;
    }
    string num1, num2;
    while (fin >> num1 >> num2) {
        if (!isValidDouble(num1) || !isValidDouble(num2)) {
            cout << "Invalid number(s): " << num1 << " " << num2 << endl;
            continue;
        }
        string res = addStrings(num1, num2);
        cout << num1 << " + " << num2 << " = " << res << endl;
    }
    fin.close();
    return 0;
}
