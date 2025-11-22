
#include <iostream>
#include <cstdlib>

using namespace std;

int* find_zero_columns(int** matrix, int rows, int columns, int& zero_count) {
    bool* has_zero = (bool*)calloc(columns, sizeof(bool));

    for (int j = 0; j < columns; j++) {
        for (int i = 0; i < rows; i++) {
            if (matrix[i][j] == 0) {
                has_zero[j] = true;
                break;
            }
        }
    }
    zero_count = 0;
    for (int j = 0; j < columns; j++) {
        if (has_zero[j]) {
            zero_count++;
        }
    }

    int* result = nullptr;
    if (zero_count > 0) {
        result = (int*)malloc(zero_count * sizeof(int));
        int index = 0;
        for (int j = 0; j < columns; j++) {
            if (has_zero[j]) {
                result[index] = j;
                index++;
            }
        }
    }

    free(has_zero);
    return result;
}

int** remove_columns(int** old_matrix, int rows, int old_cols, int* delete_columns, int delete_count, int& new_cols) {
    new_cols = old_cols - delete_count;

    int** new_matrix = (int**)malloc(rows * sizeof(int*));

    for (int i = 0; i < rows; i++) {
        new_matrix[i] = (int*)malloc(new_cols * sizeof(int));
        int new_index = 0;
        for (int j = 0; j < old_cols; j++) {
            bool remove = false;
            for (int k = 0; k < delete_count; k++) {
                if (j == delete_columns[k]) {
                    remove = true;
                    break;
                }
            }
            if (!remove) {
                new_matrix[i][new_index] = old_matrix[i][j];
                new_index++;
            }
        }
    }

    return new_matrix;
}

void print_matrix(int** matrix, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << matrix[i][j] << "   ";
        }
        cout << endl;
    }
}

void free_matrix(int** matrix, int rows) {
    free(matrix);
}

int main() {
    int A, B, C, D;
    do {
        cout << "Введите A: ";
        cin >> A;
        if (A < 0) {
            cout << "Ошибка: A не может быть отрицательным. Повторите ввод." << endl;
        }
    } while (A < 0);
    do {
        cout << "Введите B: ";
        cin >> B;
        if (B < 0) {
            cout << "Ошибка: B не может быть отрицательным. Повторите ввод." << endl;
        }
    } while (B < 0);
    cout << "Введите C: ";
    cin >> C;
    cout << "Введите D: ";
    cin >> D;

    int** matrix = (int**)malloc(2 * sizeof(int*));
    for (int i = 0; i < 2; i++) {
        matrix[i] = (int*)malloc(2 * sizeof(int));
    }
    matrix[0][0] = A;
    matrix[0][1] = B;
    matrix[1][0] = C;
    matrix[1][1] = D;


    int new_rows = 2 + A;
    int new_columns = 2 + B;

    int** big_matrix = (int**)malloc(new_rows * sizeof(int*));
    for (int i = 0; i < new_rows; i++) {
        big_matrix[i] = (int*)malloc(new_columns * sizeof(int));
    }

    for (int i = 0; i < new_rows; i++) {
        for (int j = 0; j < new_columns; j++) {
            if (i < 2 && j < 2) {
                big_matrix[i][j] = matrix[i][j];
            }
            else {
                big_matrix[i][j] = (i - 1) * C + (j - 1) * D;
            }
        }
    }

    cout << "\nУвеличенная матрица:" << endl;
    print_matrix(big_matrix, new_rows, new_columns);

    int zero_count;
    int* zero_columns = find_zero_columns(big_matrix, new_rows, new_columns, zero_count);

    if (zero_count > 0) {
        cout << "Индексы столбцов с нулями: ";
        for (int j = 0; j < zero_count; j++) {
            cout << zero_columns[j] << " ";
        }
        cout << endl;
    }

    int final_columns;
    int** final_matrix = remove_columns(big_matrix, new_rows, new_columns, zero_columns, zero_count, final_columns);

    cout << "\nМатрица после удаления столбцов с нулями:" << endl;
    print_matrix(final_matrix, new_rows, final_columns);

    free_matrix(matrix, 2);
    free_matrix(big_matrix, new_rows);
    free_matrix(final_matrix, new_rows);

    if (zero_count > 0) {
        free(zero_columns);
    }

    return 0;
}






/*
#include <iostream>
#include <cstdlib>
using namespace std;

int main() {
    double* a = new double;
    double* b = new double;
    cout << "Введите a: ";
    cin >> *a;
    cout << "Введите b: ";
    cin >> *b;

    double* A = a;
    double* B = b;

    *A = *A * 3;

    double* r = new double;
    *r = *A;
    *A = *B;
    *B = *r;
    delete r;

    cout << *A << " " << *B << std::endl;

    delete a;
    delete b;

    return 0;
}
*/