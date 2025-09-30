#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

// Простой перебор делителей (до n-1)
bool isPrimeSimple(int n, int &iterations) {
    if (n < 2) return false;
    for (int i = 2; i < n; ++i) {
        iterations++;
        if (n % i == 0) return false;
    }
    return true;
}

// Оптимизированный перебор (до корня из n, с пропуском чётных чисел)
bool isPrimeOptimized(int n, int &iterations) {
    if (n < 2) return false;
    if (n == 2) return true;
    if (n % 2 == 0) {
        iterations++;
        return false;
    }
    iterations++; // Учёт проверки на 2
    for (int i = 3; i * i <= n; i += 2) {
        iterations++;
        if (n % i == 0) return false;
    }
    return true;
}

int main() {
    int N;
    std::cout << "Введите верхнюю границу диапазона N: ";
    std::cin >> N;

    int choice;
    std::cout << "Выберите алгоритм:\n";
    std::cout << "1 - Простой перебор\n";
    std::cout << "2 - Оптимизированный перебор\n";
    std::cin >> choice;

    if (choice != 1 && choice != 2) {
        std::cerr << "Ошибка: неверный выбор алгоритма.\n";
        return 1;
    }

    std::vector<int> primes;
    long long total_iterations_selected = 0;
    long long total_iterations_other = 0;

    // Выполнение выбранного алгоритма
    if (choice == 1) {
        for (int i = 2; i <= N; ++i) {
            int iterations = 0;
            if (isPrimeSimple(i, iterations)) {
                primes.push_back(i);
            }
            total_iterations_selected += iterations;
        }
    } else {
        for (int i = 2; i <= N; ++i) {
            int iterations = 0;
            if (isPrimeOptimized(i, iterations)) {
                primes.push_back(i);
            }
            total_iterations_selected += iterations;
        }
    }

    // Вывод результатов
    std::cout << "Простые числа в диапазоне [2, " << N << "]:\n";
    for (int prime : primes) {
        std::cout << prime << " ";
    }
    std::cout << "\n\n";

    // Подсчёт итераций для альтернативного алгоритма
    if (choice == 1) {
        for (int i = 2; i <= N; ++i) {
            int iterations = 0;
            isPrimeOptimized(i, iterations);
            total_iterations_other += iterations;
        }
    } else {
        for (int i = 2; i <= N; ++i) {
            int iterations = 0;
            isPrimeSimple(i, iterations);
            total_iterations_other += iterations;
        }
    }

    // Сравнение эффективности
    double percent_diff = 100.0 * (total_iterations_selected - total_iterations_other) 
                         / total_iterations_selected;

    std::cout << "Количество итераций для выбранного алгоритма: " 
              << total_iterations_selected << "\n";
    std::cout << "Количество итераций для альтернативного алгоритма: " 
              << total_iterations_other << "\n";

    if (percent_diff > 0) {
        std::cout << "Выбранный алгоритм медленнее на " 
                  << percent_diff << "%\n";
    } else if (percent_diff < 0) {
        std::cout << "Выбранный алгоритм быстрее на " 
                  << -percent_diff << "%\n";
    } else {
        std::cout << "Алгоритмы одинаково эффективны.\n";
    }

    return 0;
}