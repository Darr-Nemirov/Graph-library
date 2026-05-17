#ifndef GRAPH_H    // Защита от многократного включения (используется в заголовочный файлах)
#define GRAPH_H
#include <stddef.h>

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


void graph_free(graph_t* gh);    // Функция уничтожения графа

#endif
