#include <iostream>
using namespace std;

// Structure to represent a non-zero element
struct Element {
    int row;
    int col;
    int value;
};

// Class for Sparse Matrix using array representation
class SparseMatrix {
private:
    int rows, cols, numNonZero;
    Element *elements; // dynamic array for non-zero elements

public:
    // Constructor
    SparseMatrix(int r, int c, int num) {
        rows = r;
        cols = c;
        numNonZero = num;
        elements = new Element[numNonZero];
    }

    // Destructor
    ~SparseMatrix() {
        delete[] elements;
    }

    // Read matrix
    void read() {
        cout << "Enter row, column, and value for each non-zero element:\n";
        for (int i = 0; i < numNonZero; i++) {
            cin >> elements[i].row >> elements[i].col >> elements[i].value;
        }
    }

    // Display full matrix
    void display() {
        int k = 0;
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (k < numNonZero && elements[k].row == i && elements[k].col == j) {
                    cout << elements[k++].value << " ";
                } else {
                    cout << "0 ";
                }
            }
            cout << endl;
        }
    }

    // Add two sparse matrices
    SparseMatrix add(SparseMatrix &other) {
        if (rows != other.rows || cols != other.cols) {
            throw invalid_argument("Matrix dimensions do not match for addition.");
        }

        SparseMatrix sum(rows, cols, numNonZero + other.numNonZero);
        int i = 0, j = 0, k = 0;

        while (i < numNonZero && j < other.numNonZero) {
            if (elements[i].row < other.elements[j].row ||
               (elements[i].row == other.elements[j].row && elements[i].col < other.elements[j].col)) {
                sum.elements[k++] = elements[i++];
            } else if (other.elements[j].row < elements[i].row ||
                      (other.elements[j].row == elements[i].row && other.elements[j].col < elements[i].col)) {
                sum.elements[k++] = other.elements[j++];
            } else {
                sum.elements[k] = elements[i];
                sum.elements[k++].value = elements[i++].value + other.elements[j++].value;
            }
        }
        while (i < numNonZero) sum.elements[k++] = elements[i++];
        while (j < other.numNonZero) sum.elements[k++] = other.elements[j++];
        sum.numNonZero = k;

        return sum;
    }
};

int main() {
    int r, c, num;
    cout << "Enter dimensions of matrix (rows cols): ";
    cin >> r >> c;

    cout << "Enter number of non-zero elements for Matrix A: ";
    cin >> num;
    SparseMatrix A(r, c, num);
    A.read();

    cout << "Enter number of non-zero elements for Matrix B: ";
    cin >> num;
    SparseMatrix B(r, c, num);
    B.read();

    cout << "\nMatrix A:\n";
    A.display();

    cout << "\nMatrix B:\n";
    B.display();

    try {
        SparseMatrix C = A.add(B);
        cout << "\nSum of matrices:\n";
        C.display();
    } catch (exception &e) {
        cout << e.what() << endl;
    }

    return 0;
}