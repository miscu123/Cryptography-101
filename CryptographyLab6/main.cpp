#include <iostream>
#include <random>
#include <unordered_set>
#include <string>
#include <algorithm>
using namespace std;

#define WORD "ADFGVX"
int row = 7;
int col = 7;

unordered_set<int> set;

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

void init_table_key(char** matrix, int row, int col) {
    srand(time(0));

    for (int i = 0; i < row; ++i)
        matrix[i] = new char[col];

    for (int i = 1; i < col; i++) {
        matrix[0][i] = WORD[i - 1];
    }

    for (int i = 1; i < row; i++) {
        matrix[i][0] = WORD[i - 1];
    }

    matrix[0][0] = '0';
    for (int i = 1; i < row; i++) {
        for (int j = 1; j < col; j++) {
            char randomc = 65 + (rand() % 26);
            if (!set.count(randomc)) {
                matrix[i][j] = randomc;
                set.insert(randomc);
            }
            else if (set.count(randomc) && set.size() < 26) {
                while (set.count(randomc)) {
                    randomc = 65 + (rand() % 26);
                }
                matrix[i][j] = randomc;
                set.insert(randomc);
            }
            else {
                randomc = 48 + (rand() % 10);
                matrix[i][j] = randomc;
                set.insert(randomc);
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

void encrypt(string P, string &C, char** matrix) {
    for (int i = 0; i < P.length(); i++) {
        P[i] = toupper(P[i]);
    }

    int count = 0;
    for (int i = 0; i < P.length(); i++) {
        if (isalpha(P[i])) {
            for (int k = 1; k < row; k++) {
                for (int j = 1; j < col; j++) {
                    if (P[i] == matrix[k][j]) {
                        C[count] = matrix[0][j];
                        count++;
                        C[count] = matrix[k][0];
                        count++;
                    }
                }
            }
        }
    }

    cout << "Encrypted message: " << C << endl;
}

void decrypt(string &D, string &C, char** matrix, string &k) {
    row = 3;
    col = 6;

    char** mat = new char*[row];

    for (int i = 0; i < row; ++i)
        mat[i] = new char[col];

    for (int i = 0; i < col; i++) {
        mat[0][i] = k[i];
    }

    int c = 0;
    for (int i = 0; i < col; i++) {
        mat[1][i] = C[c];
        c++;
    }

    for (int i = 0; i < col; i++) {
        mat[2][i] = C[c];
        c++;
    }

    cout << "Mat resized: \n";
    for (int i = 0; i < row; ++i) {
        for (int j = 0; j < col; ++j) {
            cout << mat[i][j];
        }
        cout << endl;
    }

    sort(k.begin(), k.end());

    c = 0;
    int ctr = 0;
    while (c < k.length()) {
        for (int j = 0; j < col; j++) {
            if (mat[0][j] == k[c]) {
                C[ctr] = mat[1][j];
                ctr++;
                C[ctr] = mat[2][j];
                ctr++;
                c++;
            }
            else {
                continue;
            }
        }
    }
    cout << "Reordered message: " << C << endl;

    D.resize(C.length());
    ctr = 0;
    for (int i = 1; i < row; i++) {
        for (int j = 0; j < col; j++) {
            D[ctr] = mat[i][j];
            ctr++;
        }
    }
    string copy = D;

    c = 0;
    ctr = 0;
    int x, y;

    while (c < D.length()) {
        for (int i = 1; i < 7; i++) {
            if (matrix[i][0] == copy[c]) {
                x = i;
            }
        }
        c++;
        for (int i = 1; i < 7; i++) {
            if (matrix[0][i] == copy[c]) {
                y = i;
            }
        }
        c++;
        D[ctr] = matrix[y][x];
        ctr++;
    }
    cout << "Decrypted message: " << D << endl;
}

int main() {
    string P;
    P = read_messsage(P);
    string C;
    C.resize(2 * P.length());
    string D;
    D.resize(P.length());
    string k;
    k = read_key(k);
    char **matrix = new char*[row];

    init_table_key(matrix, row, col);

    encrypt(P, C, matrix);
    decrypt(D, C, matrix, k);

    return 0;
}