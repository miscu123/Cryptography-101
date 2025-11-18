#include <algorithm>
#include <iostream>
#include <math.h>
#include <ranges>
#include <vector>
using namespace std;

string read_messsage(string P) {
    cout << "Enter the message: ";
    getline(cin, P);

    return P;
}

string read_key(string k) {
    cout << "Enter the key: ";
    getline(cin, k);

    return k;
}

void init_table(vector<int> a, vector<int> b, string& C, int A, int B, int j) {
    int i = 0;
    while (A > 0) {
        a[i] = A % 2;
        A = A / 2;
        i++;
    }
    reverse(a.begin(), a.end());

    i = 0;
    while (B > 0) {
        b[i] = B % 2;
        B = B / 2;
        i++;
    }
    reverse(b.begin(), b.end());

    // for (int i = 0; i < 8; i++) {
    //     cout << a[i] << " ";
    // }
    // cout << endl;
    // for (int i = 0; i < 8; i++) {
    //     cout << b[i] << " ";
    // }

    vector<int> c(8, 0);
    for (int i = 0; i < 8; i++) {
        c[i] = a[i] ^ b[i];
    }

    int number = 0;
    int pwr = 0;
    for (int i = 7; i >= 0; i--) {
        number += pow(2, pwr) * c[i];
        pwr++;
    }

    C[j] = number;
    // cout << number << endl;
    pwr = 0;
    number = 0;
    a.clear();
    b.clear();
    c.clear();

    // cout << endl;
    // for (int i = 0; i < 8; i++) {
    //     cout << c[i] << " ";
    // }
}

void encrypt(string P, string &C, string k, vector<int> a, vector<int> b) {
    for (int i = 0; i < P.length(); i++) {
        P[i] = toupper(P[i]);
    }

    for (int i = 0; i < P.length(); i++) {
        init_table(a, b, C, (int)P[i], (int)k[i], i);
    }

    cout << "Encrypted message: " << C << endl;
}

void decrypt(string &D, string &C, string k, vector<int> a, vector<int> b) {
    for (int i = 0; i < C.length(); i++) {
        init_table(a, b, C, (int)C[i], (int)k[i], i);
    }

    cout << "Decrypted message: " << D << endl;
}

// string generate_key() {
//     string k;
//
//
//     return k;
// }

int main() {
    string P;
    P = read_messsage(P);
    string C;
    C.resize(P.length());
    string D;
    D.resize(P.length());
    string k;
    k = read_key(k);
    //k = generate_key();

    vector<int> a(8, 0);
    vector<int> b(8, 0);

    encrypt(P, C, k, a, b);
    decrypt(P, C, k, a, b);

    return 0;
}
