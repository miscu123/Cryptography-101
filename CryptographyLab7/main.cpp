#include <iostream>
#include <random>
#include <unordered_set>
#include <string>
#include <algorithm>
using namespace std;

int row = 5;
int col = 5;
string WORD = "ABCDEFGHIKLMNOPQRSTUVWXYZ";
unordered_set<int> set;

string read_messsage(string P) {
    cout << "Enter the message: ";
    getline(cin, P);

    return P;
}

string read_key(string k) {
    cout << "Enter the key: ";
    getline(cin, k);

    string copy;
    for (int i = 0; i < k.size(); i++) {
        if (!set.contains(k[i])) {
            set.insert(k[i]);
            copy += k[i];
        }
    }

    k.clear();
    k.resize(copy.size());
    k = copy;
    set.clear();

    cout << k << endl;

    return k;
}

void init_table_key(char** matrix, int row, int col, string k) {
    for (int i = 0; i < row; ++i)
        matrix[i] = new char[col];

    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
            matrix[i][j] = '?';
        }
    }

    int c = 0;
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
            if (c >= k.size()) {
                break;
            }
            else {
                matrix[i][j] = toupper(k[c]);
                set.insert(matrix[i][j]);
                c++;
            }
        }
    }

    int start = 0;
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
            if (matrix[i][j] == '?') {
                char ch = WORD[start];
                if (!set.contains(ch)) {
                    matrix[i][j] = ch;
                    set.insert(matrix[i][j]);
                    start++;
                }
                else {
                    while (set.contains(ch)) {
                        start++;
                        ch = WORD[start];
                    }
                    matrix[i][j] = ch;
                    set.insert(matrix[i][j]);
                    start++;
                }
            }
        }
    }

    cout << "Mat: \n";
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
            cout << matrix[i][j];
        }
        cout << endl;
    }
}

void encrypt(string P, string &C, char** matrix) {
    for (int i = 0; i < P.length(); i++) {
        P[i] = toupper(P[i]);
    }

    if (P.size() % 2 != 0) {
        P += 'X';
        C.resize(P.length());
    }

    for (int k = 0; k < P.length(); k+=2) {
        int x = 0,y = 0,p = 0,q = 0;
        for (int i = 0; i < row; i++) {
            for (int j = 0; j < col; j++) {
                if (matrix[i][j] == P[k]) {
                    x = i;
                    y = j;
                }
                else if (matrix[i][j] == P[k + 1]) {
                    p = i;
                    q = j;
                }
            }
        }

        // same row
        if (x == p) {
            C[k] = matrix[x][(y + 1) % col];
            C[k + 1] = matrix[x][(q + 1) % col];
        }
        // same col
        else if (y == q) {
            C[k] = matrix[(x + 1) % row][y];
            C[k + 1] = matrix[(p + 1) % row][q];
        }
        // diff row diff col
        else {
            C[k] = matrix[x][q];
            C[k + 1] = matrix[p][y];
        }
    }

    cout << "Encrypted message: " << C << endl;
}

void decrypt(string &D, string &C, char** matrix) {
    D.resize(C.length());

    for (int k = 0; k < C.length(); k+=2) {
        int x = 0,y = 0,p = 0,q = 0;
        for (int i = 0; i < row; i++) {
            for (int j = 0; j < col; j++) {
                if (matrix[i][j] == C[k]) {
                    x = i;
                    y = j;
                }
                else if (matrix[i][j] == C[k + 1]) {
                    p = i;
                    q = j;
                }
            }
        }

        // same row
        if (x == p) {
            if (y == 0) {
                y = 5;
            }
            else if (q == 0) {
                q = 5;
            }
            D[k] = matrix[x][(y - 1) % col];
            D[k + 1] = matrix[x][(q - 1) % col];
        }
        // same col
        else if (y == q) {
            if (x == 0) {
                x = 5;
            }
            else if (p == 0) {
                p = 5;
            }
            D[k] = matrix[(x - 1) % row][y];
            D[k + 1] = matrix[(p - 1) % row][q];
        }
        // diff row diff col
        else {
            D[k] = matrix[x][q];
            D[k + 1] = matrix[p][y];
        }
    }

    if (D.size() % 2 != 0) {
        D.erase(D.end());
        D.resize(D.size() - 1);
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
    char **matrix = new char*[row];

    init_table_key(matrix, row, col, k);

    encrypt(P, C, matrix);
    decrypt(D, C, matrix);

    return 0;
}