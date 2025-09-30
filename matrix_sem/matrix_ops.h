/**
 * @file matrix_ops.h
 * @brief Заголовочный файл для операций с матрицами опросов
 * @author Команда "Опросники"
 * @version 1.0
 */

#ifndef MATRIX_OPS_H
#define MATRIX_OPS_H

/**
 * @brief Структура для представления матрицы
 * 
 * Используется для хранения результатов опроса, где:
 * - Строки представляют вопросы
 * - Столбцы представляют варианты ответов (1-5)
 */
typedef struct {
    int** data;    ///< Двумерный массив с данными опроса
    int rows;      ///< Количество вопросов
    int cols;      ///< Количество вариантов ответов (фиксировано = 5)
} Matrix;

/**
 * @brief Создает новую матрицу заданного размера
 * 
 * @param rows Количество строк (вопросов)
 * @param cols Количество столбцов (вариантов ответов)
 * @return Matrix Созданная матрица
 * @throw std::bad_alloc Если не удалось выделить память
 * @throw std::invalid_argument Если размеры некорректны
 * 
 * @code{.cpp}
 * Matrix survey = create_matrix(3, 5); // 3 вопроса, 5 вариантов ответов
 * @endcode
 */
Matrix create_matrix(int rows, int cols);

/**
 * @brief Освобождает память, занятую матрицей
 * 
 * @param m Указатель на матрицу для освобождения
 * 
 * @warning Всегда вызывайте эту функцию для созданных матриц во избежание утечек памяти
 */
void free_matrix(Matrix* m);

/**
 * @brief Выводит матрицу в форматированном виде
 * 
 * @param m Указатель на матрицу для отображения
 */
void print_matrix(const Matrix* m);

/**
 * @brief Находит самый популярный вариант ответа для указанного вопроса
 * 
 * @param survey Матрица с данными опроса
 * @param question_num Номер вопроса (0-based индекс)
 * @return int Номер самого популярного варианта ответа (1-5)
 * @throw std::out_of_range Если номер вопроса выходит за границы
 * 
 * @code{.cpp}
 * int popular = find_most_popular_answer(survey, 0); // Для первого вопроса
 * // Возвращает 1, 2, 3, 4 или 5
 * @endcode
 */
int find_most_popular_answer(Matrix survey, int question_num);

/**
 * @brief Вычисляет средний балл для указанного вопроса
 * 
 * Средний балл рассчитывается как взвешенная сумма:
 * (кол-во_ответ1 * 1 + кол-во_ответ2 * 2 + ... + кол-во_ответ5 * 5) / общее_количество
 * 
 * @param survey Матрица с данными опроса
 * @param question_num Номер вопроса (0-based индекс)
 * @return float Средний балл вопроса
 * @throw std::out_of_range Если номер вопроса выходит за границы
 * 
 * @code{.cpp}
 * float avg = calculate_average_rating(survey, 0);
 * // Например: 3.45
 * @endcode
 */
float calculate_average_rating(Matrix survey, int question_num);

#endif