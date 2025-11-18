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

void encrypt(string P, string &C, int K) {

    for (int i = 0; i < P.length(); i++) {
        P[i] = toupper(P[i]);
    }

    for (int i = 0; i < P.length(); i++) {
        if (isalpha(P[i]))
            C[i] = ((P[i] - 'A' + K) % 26) + 'A';
        else
            C[i] = P[i];
    }

    cout << "Encrypted message: " << C << endl;
}

void decrypt(string &D, string &C, int K) {
    for (int i = 0; i < C.length(); i++) {
        if (isalpha(C[i]))
            D[i] = ((C[i] - 'A' - K + 26) % 26) + 'A';
        else
            D[i] = C[i];
    }

    cout << "Decrypted message: " << D << endl;
}

void brute_force_decrypt(string C) {
    string BRUTE;
    BRUTE.resize(C.length());

    for (int i = 0; i < 26; i++) {
        for (int j = 0; j < C.length(); j++) {
            if (isalpha(C[j]))
                BRUTE[j] = ((C[j] - 'A' - i + 26) % 26) + 'A';
            else
                BRUTE[j] = C[j];
        }
        cout << "Decrypted message (brute force): " << BRUTE << endl;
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

    encrypt(P, C, K);
    decrypt(D, C, K);
    brute_force_decrypt(C);

    return 0;
}
