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
// Прототипы статических функций //
//-----------------------------------------------------------------//
static ErrorCode add_neighbor (graph_t *grph, 
                               size_t   from, 
                               size_t   to);
                               
static ErrorCode remove_neighbor (graph_t *grph, 
                                  size_t   from, 
                                  size_t   to);

static void depth_first_recursive (const graph_t *grph,
                                         size_t   vertex_index, 
                                         int     *visited);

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
    
    if (err != NULL && result == OK) {

        for (size_t vert = 0; vert < grph->count_vertex && result == OK; vert++)
            if (grph->vertices[vert] == vertex_id) 
                result = ERR_VERTEX_REPEAT; 
        
        if (result == OK && grph->count_vertex >= grph->capacity) {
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
// Основная функция добавления соседних вершин (ребер) //
//-----------------------------------------------------------------//
ErrorCode graph_add_edge(graph_t   *grph, 
                         int        vertex1, 
                         int        vertex2, 
                         ErrorCode *err)
{
    ErrorCode result = OK;

    if (grph == NULL) {
        result = ERR_NULL_POINTER;
        if (err) *err = result;
    }

    if (err != NULL && result == OK) {

        // Поиск индексов вершин
        size_t index1 = (size_t)-1;
        size_t index2 = (size_t)-1;

        for (size_t vert = 0; vert < grph->count_vertex; vert++) {
            if (grph->vertices[vert] == vertex1) index1 = vert;
            if (grph->vertices[vert] == vertex2) index2 = vert;
        }

        // Проверка поиска вершины
        if (index1 == (size_t)-1 || index2 == (size_t)-1)
            result = ERR_VERTEX_NOT_FOUND;
        
        // Проверка, не пытаемся ли соединить вершину с самой собой
        if (result == OK && vertex1 == vertex2) 
            result = ERR_SELF_LOOP;
        
        // Проверка, что ребро уже не существует
        if (result == OK) {
            char edge_exists = 0;
            for (size_t degree = 0; degree < grph->degrees[index1] && 
                                    edge_exists == 0; degree++) {
                if (grph->adjacency_list[index1][degree] == (int)index2)
                    edge_exists = 1;
            }

            if (edge_exists)
                result = ERR_EDGE_EXISTS;
            else {
                result = add_neighbor(grph, index1, index2);

                if (result == OK) 
                    result = add_neighbor(grph, index2, index1);
            }
        }        
    }

    if (err) *err = result;
    return result;
}


//-----------------------------------------------------------------//
// Вспомогательная функция добавления соседних вершин (ребер) // 
//-----------------------------------------------------------------//
static ErrorCode add_neighbor(graph_t   *grph, 
                              size_t     from, 
                              size_t     to)
{
    ErrorCode result = OK;

    if (grph == NULL) 
        result = ERR_NULL_POINTER;

    if (result == OK && 
       (from >= grph->count_vertex || to >= grph->count_vertex))
           result = ERR_EDGE_INVALID_INDEX;

    if (result == OK) {
        size_t new_degree = grph->degrees[from] + 1;
        
        int* new_neighbors = realloc(grph->adjacency_list[from], new_degree * sizeof(int));
        if (new_neighbors == NULL)
            result = ERR_MEMORY;
        
        if (result == OK) {
            grph->adjacency_list[from] = new_neighbors;
            grph->adjacency_list[from][grph->degrees[from]] = (int)to;
            grph->degrees[from] = new_degree;
        }
    }

    return result;
}


//-----------------------------------------------------------------//
// Основная функция удаления соседних вершин (ребер) //
//-----------------------------------------------------------------//
ErrorCode graph_remove_edge(graph_t   *grph, 
                            int        vertex1, 
                            int        vertex2, 
                            ErrorCode *err)
{
    ErrorCode result = OK;

    if (grph == NULL) {
        result = ERR_NULL_POINTER;
        if (err) *err = result;
    }

    if (err != NULL && result == OK) {

        // Поиск индексов вершин
        size_t index1 = (size_t)-1;
        size_t index2 = (size_t)-1;

        for (size_t vert = 0; vert < grph->count_vertex; vert++) {
            if (grph->vertices[vert] == vertex1) index1 = vert;
            if (grph->vertices[vert] == vertex2) index2 = vert;
        }

        // Проверка поиска вершины
        if (index1 == (size_t)-1 || index2 == (size_t)-1)
            result = ERR_VERTEX_NOT_FOUND;

        // Удаляем ребро в обе стороны
        if (result == OK)
            result = remove_neighbor(grph, index1, index2);
        
        if (result == OK)
            result = remove_neighbor(grph, index2, index1);
    }

    if (err) *err = result;
    return result;
}


//-----------------------------------------------------------------//
// Вспомогательная функция удаления соседних вершин (ребер) //
//-----------------------------------------------------------------//
static ErrorCode remove_neighbor(graph_t *grph, 
                                 size_t   from, 
                                 size_t   to)
{
    ErrorCode result = OK;

    if (grph == NULL) 
        result = ERR_NULL_POINTER;

    if (result == OK &&
       (from >= grph->count_vertex || to >= grph->count_vertex))
       result = ERR_EDGE_INVALID_INDEX;
    
    if (result == OK) {
        size_t pos = (size_t)-1;
        for (size_t degree = 0; degree < grph->degrees[from]; degree++) {
            if (pos == (size_t)-1 && grph->adjacency_list[from][degree] == (int)to)
                pos = degree;
        }
        
        if (pos == (size_t)-1)
            result = ERR_EDGE_NOT_FOUND;
        
        if (result == OK) {
            size_t last = grph->degrees[from] - 1;
            grph->adjacency_list[from][pos] = grph->adjacency_list[from][last];
            grph->degrees[from]--;
        }
    }

    return result;
}


//-----------------------------------------------------------------//
// Функция проверки наличия ребра//
//-----------------------------------------------------------------//
ErrorCode graph_are_adjacent(const graph_t   *grph,     // Функция не изменяет граф
                                   int        vertex1, 
                                   int        vertex2, 
                                   int       *result, 
                                   ErrorCode *err)
{
    ErrorCode res = OK;

    if (grph   == NULL ||
        result == NULL) {
        res = ERR_NULL_POINTER;
        if (err) *err = res;
    }

    if (err != NULL && res == OK) {

        // Поиск индексов вершин
        size_t index1 = (size_t)-1;
        size_t index2 = (size_t)-1;

        for (size_t i = 0; i < grph->count_vertex; i++) {
            if (grph->vertices[i] == vertex1) index1 = i;
            if (grph->vertices[i] == vertex2) index2 = i;
        }

        if (index1 == (size_t)-1 || index2 == (size_t)-1)
            res= ERR_VERTEX_NOT_FOUND;
        
        // Проверка наличия ребра
        if (res == OK) {
            char found = 0;
            for (size_t degree = 0; degree < grph->degrees[index1] && !found; degree++) {
                if (grph->adjacency_list[index1][degree] == (int)index2)
                    found = 1;
            }
            *result = found;
        }
    }

    if (err) *err = res;
    return res;
}


//-----------------------------------------------------------------//
// Функция обхода графа в глубину //
//-----------------------------------------------------------------//
ErrorCode graph_depth_first(const graph_t   *grph, 
                                  int        start_vertex, 
                                  int       *visited, 
                                  size_t     visited_size, 
                                  ErrorCode *err)
{
    ErrorCode res = OK;

    if (grph    == NULL || 
        visited == NULL) {
        res = ERR_NULL_POINTER;
        if (err) *err = res;
    }

    if (err != NULL && res == OK) {

        // Поиск индекса стартовой вершины
        size_t start_index = (size_t)-1;
        for (size_t vert = 0; vert < grph->count_vertex; vert++) {
            if (grph->vertices[vert] == start_vertex)
                start_index = vert;
        }

        if (start_index == (size_t)-1)
            res = ERR_VERTEX_NOT_FOUND;
        
        // Проверка размера массива visited
        if (res == OK) {
            if (visited_size < grph->count_vertex)
                res = ERR_EDGE_INVALID_INDEX;
        }

        if (res == OK) {

            // Обнуляем массив посещений (0 - не посещена)
            for (size_t vert = 0; vert < grph->count_vertex; vert++)
                visited[vert] = 0;
            
            // Рекурсивный обход
            depth_first_recursive(grph, start_index, visited);
        }
    }

    if (err) *err = res;
    return res;
}


//-----------------------------------------------------------------//
// Вспомогательная функция обхода графа в глубину //
//-----------------------------------------------------------------//
static void depth_first_recursive(const graph_t *grph, 
                                        size_t   vertex_index, 
                                        int     *visited)
{   
    // Отмечаем текущую вершину как посещённую
    visited[vertex_index] = 1;
        
    // Перебираем всех соседей
    for (size_t degree = 0; degree < grph->degrees[vertex_index]; degree++) {
        size_t neighbor = (size_t)grph->adjacency_list[vertex_index][degree];
            
        // Если сосед не посещён — идём в него
        if (visited[neighbor] == 0)
            depth_first_recursive(grph, neighbor, visited);
    }
}


//-----------------------------------------------------------------//
// Функция обхода графа в ширину //
//-----------------------------------------------------------------//
ErrorCode graph_breadth_first(const graph_t   *grph, 
                                    int        start_vertex, 
                                    int       *visited, 
                                    size_t     visited_size, 
                                    ErrorCode *err)
{
    ErrorCode res = OK;

    if (grph    == NULL || 
        visited == NULL) {
        res = ERR_NULL_POINTER;
        if (err) *err = res;
    }

    if (err != NULL && res == OK) {

        // Поиск индекса стартовой вершины
        size_t start_index = (size_t)-1;
        for (size_t vert = 0; vert < grph->count_vertex; vert++) {
            if (grph->vertices[vert] == start_vertex)
                start_index = vert;
        }

        if (start_index == (size_t)-1)
            res = ERR_VERTEX_NOT_FOUND;
        
        if (res == OK) {
            if (visited_size < grph->count_vertex)
                res = ERR_EDGE_INVALID_INDEX;
        }
        
        if (res == OK) {

            // Обнуляем массив посещений
            for (size_t vert = 0; vert < grph->count_vertex; vert++)
                visited[vert] = 0;
            
            // Создаём очередь (массив)
            size_t* queue = (size_t*)malloc(grph->count_vertex * sizeof(size_t));
            if (queue == NULL)
                res = ERR_MEMORY;
            else {
                size_t front = 0;  // начало очереди
                size_t rear = 0;   // конец очереди
                
                // Начинаем с начальной вершины
                visited[start_index] = 1;
                queue[rear++] = start_index;
                
                // Обход в ширину
                while (front < rear) {
                    size_t current = queue[front++];

                    // Перебираем всех соседей текущей вершины
                    for (size_t degree = 0; degree < grph->degrees[current]; degree++) {

                        size_t neighbor = (size_t)grph->adjacency_list[current][degree];

                        // Если сосед не посещён
                        if (visited[neighbor] == 0) {
                            visited[neighbor] = 1;
                            queue[rear++] = neighbor;
                        }
                    }
                }

                free(queue);
            }
        }
    }

    if (err) *err = res;
    return res;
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