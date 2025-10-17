#include <stdio.h>
#include <stdlib.h>
#include "error_codes.h"
#include "ui_graph.h"
#include "input.h"
#include <readline/readline.h>

void print_menu() {
    printf("\n=== МЕНЮ УПРАВЛЕНИЯ ГРАФОМ ===\n");
    printf("-----------------------------\n");
    printf("1. Добавить вершину\n");
    printf("2. Добавить ребро\n");    
    printf("3. Вывести граф (списки смежности)\n");
    printf("4. Удалить вершину\n");
    printf("5. Удалить ребро\n");
    printf("6. Изменить данные вершины\n");
    printf("7. Изменить данные ребра\n");
    printf("8. Экспортировать граф в графический формат (Graphviz)\n");    
    printf("-----------------------------\n");
    printf("9. Обход графа\n");
    printf("10. Поиск кратчайшего пути между вершинами\n");
    printf("11. Особая операция (разбиение на подгруппы)\n");

    printf("12. Выход\n");
    printf("===============================\n");
    printf("Выберите действие: ");
}

Err main() {
    Graph *g = create_graph();

    if (!g) {
        printf("Memory allocation failed\n");
        return ERR_MEM;
    }
    int choice = 0;
    Err err = ERR_OK;

    while (err != ERR_EOF && choice != 12) {
        print_menu();

        if (input_int(&choice) != 0) {
            printf("Bue\n");
            graph_free(g);
            return ERR_EOF;
        }
        switch (choice) {
            case 1:
                err = ui_graph_add_vert(g);
                break;
            case 2:
                err = ui_graph_add_edge(g);
                break;
            case 3:
                print_graph(g);
                break;
            case 4:
                err = ui_graph_remove_vertex(g);
                break;
            case 5:
                err = ui_graph_remove_edge(g);
                break;
            case 6:
                err = ui_graph_modify_vertex(g);
                break;
            case 7:
                err = ui_graph_modify_edge(g);
                break;
            case 8:
                export_graph_to_png(g);
                break;
            case 9:
                err = ui_find_friends(g);
                break;
            case 10:
                err = ui_find_shortest_path(g);
                break;
            case 11:
                err = ui_graph_find_scc(g);
                break;
            case 12:
                printf("Exiting program...\n");
                graph_free(g);
                return ERR_OK;
            default:
                printf("Invalid choice. Please try again.\n");
        }

        if (err == ERR_EOF) {
            graph_free(g);
            return ERR_EOF;
       }
    }
}
