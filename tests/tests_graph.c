#include "../include/graph.h"
#include <stdio.h>
#include <stdlib.h>

static int tests_passed = 0;
static int tests_failed = 0;


//-----------------------------------------------------------------//
// Функция написания результата тестирования //
//-----------------------------------------------------------------//
void print_test_result(const char *test_name, 
                             int   passed) 
{
    printf("%s\n", test_name);
    if (passed)
        tests_passed++;
    else
        tests_failed++;
}


//-----------------------------------------------------------------//
int main(void) {

    printf("\nRunning tests for graph library\n");

    // 1 тест - функция создания графа
    printf("\nThe first test:\n");
    graph_t *new_graph = graph_create();
    print_test_result("graph_create", new_graph != NULL);

    // 2 тест - функция добавления вершины графа
    printf("\nThe second test:\n");
    ErrorCode err = OK;
    err = graph_add_vertex(new_graph, 0, &err);
    err = graph_add_vertex(new_graph, 1, &err);
    err = graph_add_vertex(new_graph, 2, &err);
    print_test_result("graph_add_vertex", err == OK);

    // 3 тест - функция добавления соседних вершин (ребер)
    printf("\nThe third test:\n");
    err = graph_add_edge(new_graph, 0, 1, &err);
    err = graph_add_edge(new_graph, 1, 2, &err);
    print_test_result("graph_add_edge", err == OK);

    // 4 тест - функция удаления соседних вершин (ребер)
    printf("\nThe fourth test:\n");
    err = graph_remove_edge(new_graph, 1, 2, &err);
    print_test_result("graph_remove_edge", err == OK);

    // 5 тест - функция проверки наличия ребра
    printf("\nThe fifth test:\n");
    int result1 = 0, 
         result2 = 0;
    err = graph_are_adjacent(new_graph, 1, 0, &result1, &err);
    int test_passed = (err == OK && result1 == 1);
    err = graph_are_adjacent(new_graph, 0, 2, &result2, &err);
    test_passed = test_passed && (err == OK && result2 == 0);
    print_test_result("graph_are_adjacent", test_passed);

    // 6 тест - функция обхода графа в глубину
    printf("\nThe sixth test:\n");
    int visited[10] = {0};
    err = graph_depth_first(new_graph, 0, visited, 10, &err);
    print_test_result("graph_depth_first", err == OK);

    // 7 тест - функция обхода графа в ширину
    printf("\nThe seventh test:\n");
    for (int i = 0; i < 10; i++) visited[i] = 0;
    err = graph_breadth_first(new_graph, 0, visited, 10, &err);
    print_test_result("graph_breadth_first", err == OK);

    // 8 тест - функция уничтожения графа
    printf("\nThe eighth test:\n");
    graph_free(&new_graph);
    print_test_result("graph_free", new_graph == NULL);

    printf("Results: %d passed, %d failed\n", tests_passed, tests_failed);

    return (tests_failed == 0);    // 1 - все хорошо, 0 - ошибка
}