# Makefile для Анализатора опросов
CXX = g++
CXXFLAGS = -g -Wall -Wextra -std=c++11
TARGET = survey_analyzer
SOURCES = main.cpp matrix_ops.cpp
HEADERS = matrix_ops.h
DOCS_DIR = docs

# Основная цель
$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCES)

# Компиляция с проверкой памяти
sanitize: $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) -fsanitize=address,undefined -fno-omit-frame-pointer -o $(TARGET)_sanitized $(SOURCES)

# Генерация документации
docs:
	doxygen Doxyfile
	@echo "Документация сгенерирована в папке $(DOCS_DIR)/html"
	@echo "Откройте: $(DOCS_DIR)/html/index.html"

# Просмотр документации (Linux)
view-docs: docs
	xdg-open $(DOCS_DIR)/html/index.html

# Очистка
clean:
	rm -f $(TARGET) $(TARGET)_sanitized
	rm -rf $(DOCS_DIR)

# Запуск программы
run: $(TARGET)
	./$(TARGET)

# Запуск с проверкой памяти
run-sanitize: sanitize
	./$(TARGET)_sanitized

# Проверка утечек памяти с Valgrind
check-memory: $(TARGET)
	valgrind --leak-check=full --show-leak-kinds=all ./$(TARGET)

.PHONY: all clean run sanitize docs view-docs check-memory