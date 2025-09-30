#include <iostream>
#include <iomanip>
#include <limits>
#include "matrix_ops.h"

using namespace std;

void input_survey_data(Matrix& survey) {
    cout << "=== ВВОД ДАННЫХ ОПРОСА ===" << endl;
    cout << "Формат: " << survey.rows << " вопроса × " << survey.cols << " вариантов ответов" << endl << endl;
    
    for (int i = 0; i < survey.rows; i++) {
        cout << "ВОПРОС " << (i + 1) << ":" << endl;
        
        // Примеры вопросов (можно изменить)
        switch(i) {
            case 0: cout << "Тема: 'Сколько вам лет?'" << endl; break;
            case 1: cout << "Тема: 'Насколько вам нравится наш продукт?'" << endl; break;
            case 2: cout << "Тема: 'Будете ли рекомендовать нас друзьям?'" << endl; break;
            default: cout << "Тема: 'Вопрос " << (i + 1) << "'" << endl;
        }
        
        cout << "Введите количество человек для каждого варианта ответа (1-5):" << endl;
        
        for (int j = 0; j < survey.cols; j++) {
            while (true) {
                cout << "Вариант " << (j + 1) << ": ";
                cin >> survey.data[i][j];
                
                if (cin.fail() || survey.data[i][j] < 0) {
                    cout << "Ошибка! Введите неотрицательное число: ";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                } else {
                    break;
                }
            }
        }
        cout << endl;
    }
}

void display_question_themes() {
    cout << "=== ТЕМЫ ВОПРОСОВ ОПРОСА ===" << endl;
    cout << "Вопрос 1: 'Сколько вам лет?'" << endl;
    cout << "   Варианты: 1-Меньше 18, 2-18-25, 3-26-35, 4-36-50, 5-Старше 50" << endl << endl;
    
    cout << "Вопрос 2: 'Насколько вам нравится наш продукт?'" << endl;
    cout << "   Варианты: 1-Совсем нет, 2-Не очень, 3-Нормально, 4-Нравится, 5-Очень" << endl << endl;
    
    cout << "Вопрос 3: 'Будете ли рекомендовать нас друзьям?'" << endl;
    cout << "   Варианты: 1-Точно нет, 2-Скорее нет, 3-Возможно, 4-Скорее да, 5-Точно да" << endl << endl;
}

void analyze_survey(Matrix survey) {  // Убрали const и ссылку
    cout << endl << "=== РЕЗУЛЬТАТЫ АНАЛИЗА ОПРОСА ===" << endl;
    cout << "==========================================" << endl;
    
    for (int i = 0; i < survey.rows; i++) {
        cout << "ВОПРОС " << (i + 1) << ":" << endl;
        
        // Определяем тему вопроса
        string theme;
        switch(i) {
            case 0: theme = "Сколько вам лет?"; break;
            case 1: theme = "Насколько вам нравится наш продукт?"; break;
            case 2: theme = "Будете ли рекомендовать нас друзьям?"; break;
            default: theme = "Вопрос " + to_string(i + 1);
        }
        cout << "Тема: " << theme << endl;
        
        // Самый популярный ответ
        int popular_answer = find_most_popular_answer(survey, i);
        int popular_count = survey.data[i][popular_answer - 1];
        cout << "• Самый популярный ответ: вариант " << popular_answer;
        cout << " (" << popular_count << " человек)" << endl;
        
        // Средний балл
        float avg_rating = calculate_average_rating(survey, i);
        cout << "• Средний балл: " << fixed << setprecision(2) << avg_rating << endl;
        
        // Общее количество респондентов
        int total_respondents = 0;
        for (int j = 0; j < survey.cols; j++) {
            total_respondents += survey.data[i][j];
        }
        cout << "• Всего ответило: " << total_respondents << " человек" << endl;
        
        // Детальное распределение
        cout << "• Распределение ответов: ";
        for (int j = 0; j < survey.cols; j++) {
            cout << survey.data[i][j] << " чел.→" << (j+1);
            if (j < survey.cols - 1) cout << ", ";
        }
        cout << endl << "==========================================" << endl;
    }
}

void demonstrate_survey_analyzer() {
    cout << "=== АНАЛИЗАТОР РЕЗУЛЬТАТОВ ОПРОСА ===" << endl;
    cout << "Программа для анализа опросов с 5 вариантами ответов" << endl << endl;
    
    // Показываем темы вопросов
    display_question_themes();
    
    // Создание матрицы опроса 3x5
    Matrix survey = create_matrix(3, 5);
    
    // Ввод данных от пользователя
    input_survey_data(survey);
    
    // Вывод введенных данных
    cout << endl << "ВВЕДЕННЫЕ ДАННЫЕ:" << endl;
    print_matrix(&survey);
    
    // Анализ данных
    analyze_survey(survey);
    
    // Дополнительная статистика
    cout << endl << "=== ДОПОЛНИТЕЛЬНАЯ СТАТИСТИКА ===" << endl;
    cout << "Самые популярные ответы по всем вопросам:" << endl;
    for (int i = 0; i < survey.rows; i++) {
        int popular = find_most_popular_answer(survey, i);
        cout << "Вопрос " << (i + 1) << ": вариант " << popular << endl;
    }
    
    // Освобождение памяти
    free_matrix(&survey);
    cout << endl << "✓ Память успешно освобождена" << endl;
}

int main() {
    try {
        demonstrate_survey_analyzer();
    } catch (const exception& e) {
        cerr << "Ошибка: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}