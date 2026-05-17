#include "graph.h"
#include <stdlib.h>
#include <stdio.h>  // Временно

#define BASIC_CAPACITY 10

//-----------------------------------------------------------------//
typedef enum {
    OK               = 0,   // Ошибок нет
    ERR_MEMORY       = 1,   // Ошибка выделения памяти
    ERR_NULL_POINTER = 2,   // Ошибка передачи пустого указателя
    ERR_INPUT        = 3    // Ошибка ввода
} ErrorCode;

//-----------------------------------------------------------------//
struct graph
{
    int** adjacency_list;   // как хранятся связи между вершинами
    int* vertices;          // список вершин (указатель на int) — это адрес, откуда начинается массив
    size_t* degrees;        // степени вершин (сколько соседей в каждом списке)
    size_t count_vertex;    // сколько вершин
    size_t capacity;        // на сколько вершин выделено памяти
};

//-----------------------------------------------------------------//
graph_t* graph_create(void)   // Функция создания графа
{   
    graph_t* grph = NULL;
    grph = malloc(sizeof(graph_t));    // Выделяем память под граф
    if (grph != NULL) {

        grph->vertices = malloc(BASIC_CAPACITY * sizeof(int));  // Выделение памяти под все вершины
        if (grph->vertices == NULL) {
            free(grph);
            grph = NULL;
        }
    }

    if (grph != NULL) {
        grph->adjacency_list = (int**)malloc(BASIC_CAPACITY * sizeof(int*));    // Выделение памяти под соседние вершины
        if (grph->adjacency_list == NULL) {
            free(grph->vertices);
            free(grph);
            grph = NULL;
        }

    }

    if (grph != NULL) {
        grph->degrees = (size_t*)malloc(BASIC_CAPACITY * sizeof(size_t));   // Выделение памяти под массив степеней
        if (grph->degrees == NULL) {
            free(grph->adjacency_list);
            free(grph->vertices);
            free(grph);
            grph = NULL;
        }
    }

    if (grph != NULL) {

        // Инициализация полей
        grph->count_vertex = 0;
        grph->capacity = BASIC_CAPACITY;

        // Инициализация списков смежности как NULL (пока нет соседей)
        for (size_t list = 0; list< BASIC_CAPACITY; list++) {
            grph->adjacency_list[list] = NULL;
            grph->degrees[list] = 0;
        }
    }

    return grph;
}

//-----------------------------------------------------------------//
void graph_free(graph_t* gh)    // Функция уничтожения графа
{

}