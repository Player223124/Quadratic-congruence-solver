#include <iostream>
#include <vector>

using namespace std;

// Реализация расширенного алгоритма Евклида
int extendedEuclidean(int a, int b, int& x, int& y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    int x1, y1;
    int gcd = extendedEuclidean(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return gcd;
}

// Функция для нахождения обратного элемента по модулю
int modInverse(int a, int m) {
    int x, y;
    int gcd = extendedEuclidean(a, m, x, y);
    if (gcd != 1) {
        // Обратный элемент не существует
        return -1;
    }
    return (x % m + m) % m;
}

// Функция для нахождения решений квадратичного сравнения x^2 ? 1 (mod m)
vector<int> solveQuadraticCongruence(int m) {
    vector<int> solutions;
    vector<int> primeFactors; // Список простых множителей модуля m

    // Разложение m на простые множители
    int tempM = m;
    for (int i = 2; i * i <= tempM; ++i) {
        while (tempM % i == 0) {
            primeFactors.push_back(i);
            tempM /= i;
        }
    }
    if (tempM > 1) {
        primeFactors.push_back(tempM);
    }

    // Находим решения для каждого простого множителя
    for (int p : primeFactors) {
        if (p == 2) {
            // Для случая p = 2 решения всегда равны 1 и -1
            solutions.push_back(1);
            solutions.push_back(m - 1);
            break; // Прерываем цикл, чтобы не добавлять корни для других простых множителей
        }
        else {
            int root1 = 1; // Первый корень
            int root2 = modInverse(root1, p); // Второй корень
            solutions.push_back(root1);
            solutions.push_back(root2);
        }
    }

    return solutions;
}

int main() {
    setlocale(LC_ALL, "RU");
    int m;
    cout << "Введите m для квадратичного сравнения x^2 ? 1 (mod m): ";
    cin >> m;

    vector<int> solutions = solveQuadraticCongruence(m);

    cout << "Решения квадратичного сравнения x^2 ? 1 (mod " << m << "):" << endl;
    for (int solution : solutions) {
        cout << "x ? " << solution << " (mod " << m << ")" << endl;
    }

    return 0;
}
