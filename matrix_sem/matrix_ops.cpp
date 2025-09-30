/**
 * @file matrix_ops.cpp
 * @brief Реализация операций с матрицами для анализа опросов
 * @author Команда "Опросники"
 */

#include <iostream>
#include <iomanip>
#include <stdexcept>
#include "matrix_ops.h"

using namespace std;

Matrix create_matrix(int rows, int cols) {
    // Проверка корректности входных параметров
    if (rows < 0 || cols < 0) {
        throw invalid_argument("Размеры матрицы должны быть неотрицательными");
    }
    
    Matrix m;
    m.rows = rows;
    m.cols = cols;
    
    // Обработка случая с нулевыми размерами
    if (rows == 0 || cols == 0) {
        m.data = nullptr;
        return m;
    }
    
    // Выделение памяти для массива указателей на строки
    m.data = new int*[rows];
    if (!m.data) {
        throw bad_alloc();
    }
    
    // Выделение памяти для каждой строки
    for (int i = 0; i < rows; i++) {
        m.data[i] = new int[cols](); // Инициализация нулями
        if (!m.data[i]) {
            // Откат: освобождаем уже выделенную память
            for (int j = 0; j < i; j++) {
                delete[] m.data[j];
            }
            delete[] m.data;
            throw bad_alloc();
        }
    }
    
    return m;
}

void free_matrix(Matrix* m) {
    // Проверка на нулевые указатели
    if (m == nullptr || m->data == nullptr) return;
    
    // Освобождение памяти для каждой строки
    for (int i = 0; i < m->rows; i++) {
        delete[] m->data[i];
    }
    
    // Освобождение памяти для массива указателей
    delete[] m->data;
    
    // Сброс значений для предотвращения повторного использования
    m->data = nullptr;
    m->rows = 0;
    m->cols = 0;
}

void print_matrix(const Matrix* m) {
    if (m == nullptr || m->data == nullptr) {
        cout << "Пустая матрица" << endl;
        return;
    }
    
    // Красивое форматирование вывода матрицы
    cout << "============================================" << endl;
    cout << "             ДАННЫЕ ОПРОСА" << endl;
    cout << "============================================" << endl;
    cout << " Вопрос   |   1   |   2   |   3   |   4   |   5   " << endl;
    cout << "--------------------------------------------" << endl;
    
    for (int i = 0; i < m->rows; i++) {
        cout << " Вопрос " << (i + 1) << " |";
        for (int j = 0; j < m->cols; j++) {
            cout << setw(5) << m->data[i][j] << "  |";
        }
        cout << endl;
        cout << "--------------------------------------------" << endl;
    }
}

int find_most_popular_answer(Matrix survey, int question_num) {
    // Валидация входных параметров
    if (question_num < 0 || question_num >= survey.rows) {
        throw out_of_range("Номер вопроса выходит за границы матрицы");
    }
    
    int most_popular_index = 0;
    int max_count = survey.data[question_num][0];
    
    // Линейный поиск максимального элемента в строке
    for (int j = 1; j < survey.cols; j++) {
        if (survey.data[question_num][j] > max_count) {
            max_count = survey.data[question_num][j];
            most_popular_index = j;
        }
    }
    
    // Возвращаем 1-based индекс для пользователя
    return most_popular_index + 1;
}

float calculate_average_rating(Matrix survey, int question_num) {
    // Валидация входных параметров
    if (question_num < 0 || question_num >= survey.rows) {
        throw out_of_range("Номер вопроса выходит за границы матрицы");
    }
    
    int total_respondents = 0;
    int weighted_sum = 0;
    
    // Вычисление взвешенной суммы и общего количества респондентов
    for (int j = 0; j < survey.cols; j++) {
        int count = survey.data[question_num][j];
        total_respondents += count;
        weighted_sum += count * (j + 1); // j+1 соответствует весу варианта ответа
    }
    
    // Защита от деления на ноль
    if (total_respondents == 0) {
        return 0.0f;
    }
    
    return static_cast<float>(weighted_sum) / total_respondents;
}