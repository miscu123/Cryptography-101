#include <iostream>
#include <string>
using namespace std;

string read_messsage(string P) {
    cout << "Enter the message: ";
    getline(cin, P);

    return P;
}

int read_key(int k) {
    cout << "Enter the key: ";
    cin >> k;

    return k;
}

int read_key_prime(int a) {
    int i = 1;

    while (a * i % 26 != 1) {
        i++;
        if (i > 26)
            break;
    }

    return i;
}

void encrypt(string P, string &C, int K, int Q) {

    for (int i = 0; i < P.length(); i++) {
        P[i] = toupper(P[i]);
    }

    for (int i = 0; i < P.length(); i++) {
        if (isalpha(P[i]))
            C[i] = ((K * P[i] - 'A' + Q) % 26) + 'A';
        else
            C[i] = P[i];
    }

    cout << "Encrypted message: " << C << endl;
}

void decrypt(string &D, string &C, int K, int Q) {
    int a = read_key_prime(K);

    for (int i = 0; i < C.length(); i++) {
        if (isalpha(C[i]))
            D[i] = ((a * (C[i] - 'A' - Q) + 26) % 26) + 'A';
        else
            D[i] = C[i];
    }

    cout << "Decrypted message: " << D << endl;
}

void brute_force_decrypt(string C) {
    string BRUTE;
    BRUTE.resize(C.length());

    for (int a = 1; a < 26; a++) {
        if (read_key_prime(a) > 26)
            continue;
        int k =  read_key_prime(a);
        for (int b = 0; b < 26; b++) {
            for (int j = 0; j < C.length(); j++) {
                if (isalpha(C[j])) {
                    BRUTE[j] = ((k * (C[j] - 'A' - b) + 26) % 26) + 'A';
                } else
                    BRUTE[j] = C[j];
            }
            cout << "Decrypted message (brute force): " << BRUTE << endl;
        }
    }
}

int main() {
    string P;
    P = read_messsage(P);
    string C;
    C.resize(P.length());
    string D;
    D.resize(P.length());

    int K = 0;
    K = read_key(K);
    int Q = 0; // trebuie sa fie prim cu 26
    Q = read_key(Q);

    encrypt(P, C, K, Q);
    decrypt(D, C, K, Q);
    brute_force_decrypt(C);

    return 0;
}
