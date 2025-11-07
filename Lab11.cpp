#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <string>
using namespace std;

class Matrix {
private:
    int N;                          
    vector<vector<int>> data;       

public:
    Matrix() : N(0) {}
    Matrix(int size) : N(size), data(size, vector<int>(size, 0)) {}

    void setElement(int i, int j, int value) {
        if (i >= 0 && i < N && j >= 0 && j < N)
            data[i][j] = value;
    }

    void display(const string& label = "Matrix") const {
        cout << label << " (" << N << "x" << N << "):\n";
        for (const auto& row : data) {
            for (int val : row) {
                cout << setw(4) << val;
            }
            cout << endl;
        }
        cout << endl;
    }

    Matrix operator+(const Matrix& other) const {
        if (N != other.N) {
            throw invalid_argument("Matrix sizes do not match for addition.");
        }
        Matrix result(N);
        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
                result.data[i][j] = data[i][j] + other.data[i][j];
        return result;
    }

    Matrix operator*(const Matrix& other) const {
        if (N != other.N) {
            throw invalid_argument("Matrix sizes do not match for multiplication.");
        }
        Matrix result(N);
        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
                for (int k = 0; k < N; k++)
                    result.data[i][j] += data[i][k] * other.data[k][j];
        return result;
    }

    void diagonalSums() const {
        int mainDiag = 0, secDiag = 0;
        for (int i = 0; i < N; i++) {
            mainDiag += data[i][i];
            secDiag += data[i][N - 1 - i];
        }
        cout << "Main diagonal sum: " << mainDiag << endl;
        cout << "Secondary diagonal sum: " << secDiag << endl << endl;
    }

    void swapRows(int r1 = 0, int r2 = 1) const {
        Matrix temp = *this;
        if (r1 >= 0 && r1 < N && r2 >= 0 && r2 < N) {
            swap(temp.data[r1], temp.data[r2]);
            cout << "Matrix after swapping rows " << r1 << " and " << r2 << ":\n";
            temp.display();
        } else {
            cout << "Invalid row indices.\n\n";
        }
    }

    void swapColumns(int c1 = 0, int c2 = 1) const {
        Matrix temp = *this;
        if (c1 >= 0 && c1 < N && c2 >= 0 && c2 < N) {
            for (int i = 0; i < N; i++)
                swap(temp.data[i][c1], temp.data[i][c2]);
            cout << "Matrix after swapping columns " << c1 << " and " << c2 << ":\n";
            temp.display();
        } else {
            cout << "Invalid column indices.\n\n";
        }
    }

    void updateElement(int r = 0, int c = 0, int newValue = 100) const {
        Matrix temp = *this;
        if (r >= 0 && r < N && c >= 0 && c < N) {
            temp.data[r][c] = newValue;
            cout << "Matrix after updating element (" << r << "," << c << ") = " << newValue << ":\n";
            temp.display();
        } else {
            cout << "Invalid indices.\n\n";
        }
    }

    int size() const { return N; }
};

void readMatricesFromFile(const string& filename, Matrix& A, Matrix& B) {
    ifstream infile(filename);
    if (!infile) {
        cout << "Error: Cannot open file.\n";
        return;
    }

    int N;
    infile >> N;
    if (!infile) {
        cout << "Error reading matrix size.\n";
        return;
    }

    A = Matrix(N);
    B = Matrix(N);

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            int val;
            infile >> val;
            A.setElement(i, j, val);
        }

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            int val;
            infile >> val;
            B.setElement(i, j, val);
        }

    infile.close();

    cout << "\nMatrix A:\n";
    A.display("Matrix A");
    cout << "Matrix B:\n";
    B.display("Matrix B");
}


void displayMenu() {
    cout << "\n Operations \n";
    cout << "1. Add two matrices\n";
    cout << "2. Multiply two matrices\n";
    cout << "3. Get diagonal sums of Matrix A\n";
    cout << "4. Swap rows in Matrix A\n";
    cout << "5. Swap columns in Matrix A\n";
    cout << "6. Update an element in Matrix A\n";
    cout << "7. Display Matrix A\n";
    cout << "8. Display Matrix B\n";
    cout << "0. Exit\n";
    cout << "\n";
    cout << "Enter your choice: ";
}

int main() {
    Matrix A, B;
    string filename;
    cout << "Enter input filename: ";
    cin >> filename;

    readMatricesFromFile(filename, A, B);

    int choice;
    do {
        displayMenu();
        cin >> choice;
        cout << endl;

        switch (choice) {
            case 1: {
                Matrix result = A + B;
                result.display("A + B");
                break;
            }
            case 2: {
                Matrix result = A * B;
                result.display("A * B");
                break;
            }
            case 3:
                A.diagonalSums();
                break;
            case 4: {
                int r1, r2;
                cout << "Enter two row indices to swap (default 0 1): ";
                if (!(cin >> r1 >> r2)) { cin.clear(); cin.ignore(1000, '\n'); r1 = 0; r2 = 1; }
                A.swapRows(r1, r2);
                break;
            }
            case 5: {
                int c1, c2;
                cout << "Enter two column indices to swap (default 0 1): ";
                if (!(cin >> c1 >> c2)) { cin.clear(); cin.ignore(1000, '\n'); c1 = 0; c2 = 1; }
                A.swapColumns(c1, c2);
                break;
            }
            case 6: {
                int r, c, val;
                cout << "Enter row, column, and value (default 0 0 100): ";
                if (!(cin >> r >> c >> val)) { cin.clear(); cin.ignore(1000, '\n'); r = 0; c = 0; val = 100; }
                A.updateElement(r, c, val);
                break;
            }
            case 7:
                A.display("Matrix A");
                break;
            case 8:
                B.display("Matrix B");
                break;
            case 0:
                cout << "Exiting program.\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 0);

    return 0;
}
