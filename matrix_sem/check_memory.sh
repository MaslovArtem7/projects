#!/bin/bash

echo "=== Компиляция с AddressSanitizer ==="
g++ -g -fsanitize=address,undefined -fno-omit-frame-pointer -o survey_test main.cpp matrix_ops.cpp

echo "=== Запуск AddressSanitizer ==="
./survey_test

echo "=== Компиляция для Valgrind ==="
g++ -g -o survey_test_valgrind main.cpp matrix_ops.cpp

echo "=== Запуск Valgrind ==="
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./survey_test_valgrind

echo "=== Проверка завершена ==="