#include <iostream>
#include <cmath>
using namespace std;

class Matrix {
private:
    double** a;
    int n;
    int m;

    bool inverse(const Matrix& b, Matrix& res) {
        Matrix tmp(b);
        for (int i = 0; i < b.n; i++)
            res.a[i][i] = 1;
        for (int i = 0; i < b.n; i++) {
            if (fabs(tmp.a[i][i]) < 0.0000001) {
                int row = -1;
                for (int k = i + 1; k < b.n; k++)
                    if (fabs(tmp.a[k][i]) > 0.0000001) {
                        row = k;
                        break;
                    }
                if (row == -1)
                    return false;
                for (int j = 0; j < b.n; j++) {
                    double t = tmp.a[i][j];
                    tmp.a[i][j] = tmp.a[row][j];
                    tmp.a[row][j] = t;
                    t = res.a[i][j];
                    res.a[i][j] = res.a[row][j];
                    res.a[row][j] = t;
                }
            }
            for (int k = 0; k < b.n; k++) {
                if (k == i)
                    continue;
                double f = tmp.a[k][i] / tmp.a[i][i];
                for (int j = 0; j < b.n; j++) {
                    tmp.a[k][j] = tmp.a[k][j] - f * tmp.a[i][j];
                    res.a[k][j] = res.a[k][j] - f * res.a[i][j];
                }
            }
        }
        for (int i = 0; i < b.n; i++) {
            double f = tmp.a[i][i];
            for (int j = 0; j < b.n; j++) {
                tmp.a[i][j] = tmp.a[i][j] / f;
                res.a[i][j] = res.a[i][j] / f;
            }
        }
        return true;
    }

public:
    Matrix(int rows, int cols) {
        n = rows;
        m = cols;
        a = new double* [n];
        for (int i = 0; i < n; i++) {
            a[i] = new double[m];
            for (int j = 0; j < m; j++)
                a[i][j] = 0;
        }
    }

    Matrix(const Matrix& b) {
        n = b.n;
        m = b.m;
        a = new double* [n];
        for (int i = 0; i < n; i++) {
            a[i] = new double[m];
            for (int j = 0; j < m; j++)
                a[i][j] = b.a[i][j];
        }
    }

    ~Matrix() {
        for (int i = 0; i < n; i++)
            delete[] a[i];
        delete[] a;
    }

    int getRows() {
        return n;
    }

    int getCols() {
        return m;
    }

    friend istream& operator>>(istream& in, Matrix& b) {
        for (int i = 0; i < b.n; i++)
            for (int j = 0; j < b.m; j++)
                in >> b.a[i][j];
        return in;
    }

    friend ostream& operator<<(ostream& out, const Matrix& b) {
        for (int i = 0; i < b.n; i++) {
            for (int j = 0; j < b.m; j++)
                out << b.a[i][j] << "\t";
            out << endl;
        }
        return out;
    }

    Matrix operator+(const Matrix& b) {
        Matrix res(n, m);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                res.a[i][j] = a[i][j] + b.a[i][j];
        return res;
    }

    Matrix operator-(const Matrix& b) {
        Matrix res(n, m);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                res.a[i][j] = a[i][j] - b.a[i][j];
        return res;
    }

    Matrix operator*(const Matrix& b) {
        Matrix res(n, b.m);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < b.m; j++) {
                double s = 0;
                for (int k = 0; k < m; k++)
                    s += a[i][k] * b.a[k][j];
                res.a[i][j] = s;
            }
        return res;
    }

    Matrix operator*(double k) {
        Matrix res(n, m);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                res.a[i][j] = a[i][j] * k;
        return res;
    }

    Matrix operator/(double k) {
        Matrix res(n, m);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                res.a[i][j] = a[i][j] / k;
        return res;
    }

    Matrix operator/(const Matrix& b) {
        Matrix rev(b.n, b.n);
        if (!inverse(b, rev))
            return Matrix(0, 0);
        return (*this) * rev;
    }

    bool operator==(const Matrix& b) {
        if (n != b.n || m != b.m)
            return false;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                if (a[i][j] != b.a[i][j])
                    return false;
        return true;
    }

    bool operator!=(const Matrix& b) {
        return !(*this == b);
    }
};

int main() {
    setlocale(LC_ALL, "Russian");

    int n, m;
    cout << "Введите число строк и столбцов матрицы A: ";
    cin >> n >> m;
    Matrix A(n, m);
    cout << "Введите элементы матрицы A:" << endl;
    cin >> A;

    int p, q;
    cout << "Введите число строк и столбцов матрицы B: ";
    cin >> p >> q;
    Matrix B(p, q);
    cout << "Введите элементы матрицы B:" << endl;
    cin >> B;

    int choice = 1;
    while (choice != 0) {
        cout << endl;
        cout << "1 - сложение матриц" << endl;
        cout << "2 - вычитание матриц" << endl;
        cout << "3 - умножение матриц" << endl;
        cout << "4 - умножение матрицы A на число" << endl;
        cout << "5 - деление матрицы A на число" << endl;
        cout << "6 - деление матрицы A на матрицу B" << endl;
        cout << "7 - сравнение матриц на равенство" << endl;
        cout << "8 - сравнение матриц на неравенство" << endl;
        cout << "9 - вывести матрицы A и B" << endl;
        cout << "0 - выход" << endl;
        cout << "Введите номер команды: ";
        cin >> choice;

        if (choice == 1 || choice == 2 || choice == 7 || choice == 8) {
            if (n != p || m != q) {
                cout << "Размеры матриц не совпадают" << endl;
                continue;
            }
        }

        if (choice == 1)
            cout << "A + B:" << endl << A + B;
        if (choice == 2)
            cout << "A - B:" << endl << A - B;
        if (choice == 3) {
            if (m != p) {
                cout << "Число столбцов A не равно числу строк B" << endl;
                continue;
            }
            cout << "A * B:" << endl << A * B;
        }
        if (choice == 4) {
            double k;
            cout << "Введите число: ";
            cin >> k;
            cout << "A * " << k << ":" << endl << A * k;
        }
        if (choice == 5) {
            double k;
            cout << "Введите число: ";
            cin >> k;
            cout << "A / " << k << ":" << endl << A / k;
        }
        if (choice == 6) {
            if (p != q || m != p) {
                cout << "Матрица B должна быть квадратной с числом строк, равным числу столбцов A" << endl;
                continue;
            }
            Matrix C = A / B;
            if (C.getRows() == 0)
                cout << "Матрица B вырожденная, деление невозможно" << endl;
            else
                cout << "A / B:" << endl << C;
        }
        if (choice == 7) {
            if (A == B)
                cout << "Матрицы равны" << endl;
            else
                cout << "Матрицы не равны" << endl;
        }
        if (choice == 8) {
            if (A != B)
                cout << "Матрицы не равны" << endl;
            else
                cout << "Матрицы равны" << endl;
        }
        if (choice == 9) {
            cout << "Матрица A:" << endl << A;
            cout << "Матрица B:" << endl << B;
        }
    }

    return 0;
}
