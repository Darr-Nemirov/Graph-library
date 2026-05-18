#ifndef GRAPH_H    // Защита от многократного включения (используется в заголовочный файлах)
#define GRAPH_H
#include <stddef.h>


/**
 * @brief Коды ошибок библиотеки
 */
typedef enum {
    OK = 0,                           ///< Нет ошибок
    ERR_NULL_POINTER          = 1,    ///< Ошибка пустого указателя
    ERR_VERTEX_REPEAT         = 2,    ///< Ошибка существования вершины
    ERR_MEMORY                = 3,    ///< Ошибка выделения памяти
    ERR_VERTEX_NOT_FOUND      = 4,    ///< Ошибка поиска вершины графа
    ERR_SELF_LOOP             = 5,    ///< Ошибка зацикливания вершины
    ERR_EDGE_EXISTS           = 6,    ///< Ошибка уже существующего ребра
    ERR_EDGE_INVALID_INDEX    = 7,    ///< Ошибка диапазона ребра
    ERR_EDGE_NOT_FOUND        = 8     ///< Ошибка поиска ребра графа
} ErrorCode;


/**
 * @brief Непрозрачный тип графа (структура определена в graph.c)
 */
typedef struct graph graph_t;


/**
 * @brief Создаёт новый пустой граф
 * @return указатель на граф или NULL при ошибке
 */
graph_t* graph_create(void);     // Функция создания графа


/**
 * @brief Добавляет вершину в граф
 * @param grph указатель на граф
 * @param vertex_id идентификатор вершины
 * @param err указатель на код ошибки (может быть NULL)
 * @return код ошибки
 */
ErrorCode graph_add_vertex(graph_t* grph, int vertex_id, ErrorCode *err);


/**
 * @brief Добавляет ребро в граф
 * @param grph указатель на граф
 * @param vertex1 первая вершина
 * @param vertex2 вторая вершина
 * @param err указатель на код ошибки (может быть NULL)
 * @return код ошибки
 */
ErrorCode graph_add_edge(graph_t* grph, int vertex1, int vertex2, ErrorCode *err);


/**
 * @brief Удаляет ребро из графа
 * @param grph указатель на граф
 * @param vertex1 первая вершина
 * @param vertex2 вторая вершина
 * @param err указатель на код ошибки (может быть NULL)
 * @return код ошибки
 */
ErrorCode graph_remove_edge(graph_t* grph, int vertex1, int vertex2, ErrorCode* err);


/**
 * @brief Проверяет, смежны ли две вершины (есть ли между ними ребро)
 * @param grph указатель на граф
 * @param vertex1 первая вершина
 * @param vertex2 вторая вершина
 * @param result указатель, куда записать результат (1 — смежны, 0 — нет)
 * @param err указатель на код ошибки (может быть NULL)
 * @return код ошибки
 */
ErrorCode graph_are_adjacent(const graph_t* grph, int vertex1, int vertex2, int* result, ErrorCode* err);


/**
 * @brief Обход графа в глубину от заданной вершины
 * @param grph указатель на граф
 * @param start_vertex начальная вершина
 * @param visited массив для отметки посещённых вершин
 * @param visited_size размер массива visited
 * @param err указатель на код ошибки (может быть NULL)
 * @return код ошибки
 */
ErrorCode graph_depth_first(const graph_t* grph, int start_vertex, int* visited, size_t visited_size, ErrorCode* err);


/**
 * @brief Уничтожает граф и освобождает память
 * @param grph указатель на граф
 */
void graph_free(graph_t** grph);


#endif
