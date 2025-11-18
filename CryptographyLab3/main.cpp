#include <iostream>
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

void init_table(const string& k, char** matrix, int row, int col) {
    for (int i = 0; i < row; ++i)
        matrix[i] = new char[col];

    for (int i = 0; i < row; ++i) {
        for (int j = 0; j < col; ++j) {
            if (j == 0) {
                matrix[i][j] = k[i];
            }
            else {
                matrix[i][j] = ((k[i] - 'A' + j) % 26) + 'A';;
            }
        }
    }

    cout << "Mat: \n";
    for (int i = 0; i < row; ++i) {
        for (int j = 0; j < col; ++j) {
            cout << matrix[i][j];
        }
        cout << endl;
    }
}

int fcol(char ch, char** matrix, int i, int col) {
    for (int j = 0; j < col; j++) {
        if (matrix[i][j] == ch)
            return j;
    }

    return -1;
}

void encrypt(string P, string &C, string k, char** matrix) {
    for (int i = 0; i < P.length(); i++) {
        P[i] = toupper(P[i]);
    }

    int count = 0;
    for (int i = 0; i < P.length(); i++) {
        if (isalpha(P[i])) {
            if (count >= k.size()) {
                count = 0;
            }
            C[i] = matrix[count][P[i] - 'A'];
            count++;
        } else
            C[i] = P[i];
    }

    cout << "Encrypted message: " << C << endl;
}

void decrypt(string &D, string &C, string k, char** matrix, int col) {
    int count = 0;
    for (int i = 0; i < C.length(); i++) {
        if (isalpha(C[i])) {
            if (count >= k.size()) {
                count = 0;
            }
            int c = fcol(C[i], matrix, count, col);
            D[i] = c + 'A';
            count++;
        } else
            D[i] = C[i];
    }

    cout << "Decrypted message: " << D << endl;
}

int main() {
    string P;
    P = read_messsage(P);
    string C;
    C.resize(P.length());
    string D;
    D.resize(P.length());
    string k;
    k = read_key(k);
    int row = k.size();
    int col = 26;
    char **matrix = new char*[row];

    init_table(k, matrix, row, col);

    encrypt(P, C, k, matrix);
    decrypt(P, C, k, matrix, col);
    return 0;
}
