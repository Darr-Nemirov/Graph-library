# Компилятор и флаги
CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -fPIC -Iinclude
LDFLAGS = -shared

# Исходные файлы
SRC_DIR = src
SRC = $(wildcard $(SRC_DIR)/*.c)
OBJ = $(SRC:.c=.o)

# Выходные файлы
LIB = libgraph.so

# Цель по умолчанию
all: $(LIB)

# Сборка разделяемой библиотеки
$(LIB): $(OBJ)
	$(CC) $(LDFLAGS) -o $@ $^

# Компиляция .c в .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Очистка
clean:
	rm -f $(OBJ) $(LIB)

# Запуск C-тестов
test: $(LIB)
	$(CC) $(CFLAGS) -L. -Wl,-rpath,. tests/tests_graph.c -lgraph -o tests/test_graph
	./tests/test_graph

# Запуск Python-тестов
py-test:
	python3 tests/tests_graph.py

# Показать, что будет собрано
info:
	@echo "Исходные файлы: $(SRC)"
	@echo "Объектные файлы: $(OBJ)"
	@echo "Библиотека: $(LIB)"

.PHONY: all clean info test py-test
