#include "graph.h"
#include <stdlib.h>
#include <stdio.h>  // Временно

#define BASIC_CAPACITY 10

//-----------------------------------------------------------------//
struct graph
{
    int**   adjacency_list;  // как хранятся связи между вершинами
    int*    vertices;        // список вершин (указатель на int) — это адрес, откуда начинается массив
    size_t* degrees;         // степени вершин (сколько соседей в каждом списке)
    size_t  count_vertex;    // сколько вершин
    size_t  capacity;        // на сколько вершин выделено памяти
};

//-----------------------------------------------------------------//
// Функция создания графа //
//-----------------------------------------------------------------//
graph_t* graph_create(void)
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
        grph->capacity     = BASIC_CAPACITY;

        // Инициализация списков смежности как NULL (пока нет соседей)
        for (size_t list = 0; list< BASIC_CAPACITY; list++) {
            grph->adjacency_list[list] = NULL;
            grph->degrees[list] = 0;
        }
    }

    return grph;
}

//-----------------------------------------------------------------//
// Функция добавления вершины графа //
//-----------------------------------------------------------------//
ErrorCode graph_add_vertex(graph_t   *grph,
                           int        vertex_id, 
                           ErrorCode *err)
{   
    ErrorCode result = OK;

    if (grph == NULL) {
        result = ERR_NULL_POINTER;
        if (err) *err = result;
    }
    
    if (err != NULL && grph != NULL && result == OK) {

        if (result == OK) {
            for (size_t vert = 0; vert < grph->count_vertex && result == OK; vert++)
                if (grph->vertices[vert] == vertex_id) 
                    result = ERR_VERTEX_REPEAT; 
        }
        
        if ((result == OK) && (grph->count_vertex >= grph->capacity)) {
            size_t new_capacity = grph->capacity * 2;
    
            // Расширяем массив вершин
            int* new_vertices = realloc(grph->vertices, new_capacity * sizeof(int));
            if (new_vertices == NULL)
                result = ERR_MEMORY;
            else 
                grph->vertices = new_vertices;
    
            // Расширяем массив указателей на списки соседей
            if (result == OK) {
                int** new_adj = realloc(grph->adjacency_list, new_capacity * sizeof(int*));
                if (new_adj == NULL)
                    result = ERR_MEMORY;
                else
                    grph->adjacency_list = new_adj;
            }
    
            // Расширяем массив степеней
            if (result == OK) {
                size_t* new_degrees = realloc(grph->degrees, new_capacity * sizeof(size_t));
                if (new_degrees == NULL)
                    result = ERR_MEMORY;
                else
                    grph->degrees = new_degrees;
            }
    
            if (result == OK) {
                // Инициализируем новые элементы (от старой capacity до новой)
                for (size_t vert = grph->capacity; vert < new_capacity; vert++) {
                    grph->adjacency_list[vert] = NULL;
                    grph->degrees[vert] = 0;
                }
                grph->capacity = new_capacity;
            }
        }
    
        if (result == OK) {
            grph->vertices[grph->count_vertex] = vertex_id;    // Добавляем вершину в конец массива
    
            // У новой вершины пока нет соседей
            grph->adjacency_list[grph->count_vertex] = NULL;
            grph->degrees[grph->count_vertex] = 0;
        
            grph->count_vertex++;   // Увеличиваем счётчик
        }
    }
    
    if (err) *err = result;
    return result;
}

//-----------------------------------------------------------------//
// Функция уничтожения графа //
//-----------------------------------------------------------------//
void graph_free(graph_t** grph)
{
    if (grph != NULL && *grph != NULL) {

        graph_t* gr = *grph;  // локальная переменная для удобства

        // Освобождаем списки смежности
        for (size_t list = 0; list < gr->capacity; list++) {
            if (gr->adjacency_list[list] != NULL) 
                free(gr->adjacency_list[list]);
        }
        
        free(gr->adjacency_list);
        free(gr->vertices);
        free(gr->degrees);
        free(gr);

        *grph = NULL;
    }
}