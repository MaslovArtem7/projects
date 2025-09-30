# Makefile для сборки Hello World программы
# Компилятор
CXX = g++
# Флаги компиляции с -Wall
CXXFLAGS = -Wall -std=c++11
# Имя исполняемого файла
TARGET = task
# Исходный файл
SOURCE = task.cpp
# Основная цель по умолчанию - сборка программы
$(TARGET): $(SOURCE)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCE)
# Цель для сборки программы (альтернатива основной цели)
all: $(TARGET)
# Цель clean для удаления бинарного файла
clean:
	rm -f $(TARGET)
# Цель для запуска программы
run: $(TARGET)
	./$(TARGET)
# Цель для пересборки
rebuild: clean all
# Помощь по доступным целям
help:
	@echo "Доступные цели:"
	@echo "  make        - собрать программу (по умолчанию)"
	@echo "  make all    - собрать программу"
	@echo "  make clean  - удалить бинарный файл"
	@echo "  make run    - собрать и запустить программу"
	@echo "  make rebuild- пересобрать программу"
	@echo "  make help   - показать эту справку"
.PHONY: all clean run rebuild help