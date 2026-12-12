#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"

// Вывод всех товаров
void print_SL(store_list *list) {
    if (list->fr == NULL) {
        printf("Store is empty.\n");
        return;
    }
    product *current = list->fr;
    printf("--------------------------------------------------------------\n");
    printf("| ID | Name            | Brand       | Category   | Price | Qty |\n");
    printf("--------------------------------------------------------------\n");
    while (current != NULL) {
        printf("| %-2d | %-15s | %-11s | %-10s | %-5.2f | %-3d |\n", 
               current->id, current->name, current->brand, current->category, current->price, current->quant);
        current = current->next;
    }
    printf("--------------------------------------------------------------\n");
}

// Добавление в конец (Двусвязный список!)
void add_SL(store_list *list, int id, const char *name, const char *brand, const char *category, float price, int quant) {
    // Выделяем память под новый узел
    product *new_node = (product*)malloc(sizeof(product));
    if (new_node == NULL) return;

    new_node->id = id;
    strcpy(new_node->name, name);
    strcpy(new_node->brand, brand);
    strcpy(new_node->category, category);
    new_node->price = price;
    new_node->quant = quant;
    
    new_node->next = NULL;
    new_node->prev = list->lt; // Новый узел "смотрит назад" на бывший хвост

    if (list->fr == NULL) {
        // Если список пуст
        list->fr = new_node;
        list->lt = new_node;
    } else {
        // Прицепляем к хвосту
        list->lt->next = new_node;
        list->lt = new_node;
    }
    list->n++;
    printf("Product added.\n");
}

// Удаление по индексу (index)
void del_SL(store_list *list, int index) {
    if (index < 0 || index >= list->n) {
        printf("Invalid index.\n");
        return;
    }

    product *current = list->fr;
    for (int i = 0; i < index; i++) {
        current = current->next;
    }

    // Переставляем указатели
    if (current->prev != NULL) {
        current->prev->next = current->next;
    } else {
        list->fr = current->next; // Если удаляем первый
    }

    if (current->next != NULL) {
        current->next->prev = current->prev;
    } else {
        list->lt = current->prev; // Если удаляем последний
    }

    free(current);
    list->n--;
    printf("Product deleted.\n");
}

// Редактирование
void edit_SL(store_list *list) {
    int id;
    printf("Enter id to edit: ");
    scanf("%i", &id);

    product *current = list->fr;
    while (current != NULL) {
        if (current->id == id) {
            printf("Old price: %.2f, New price: ", current->price);
            scanf("%f", &current->price);
            printf("Old quantity: %d, New quantity: ", current->quant);
            scanf("%i", &current->quant);
            printf("Edited successfully.\n");
            return;
        }
        current = current->next;
    }
    printf("Product not found.\n");
}

// Поиск по имени
void search_SL(store_list *list) {
    char query[100];
    printf("Enter name to search: ");
    scanf("%s", query);

    product *current = list->fr;
    int found = 0;
    while (current != NULL) {
        if (strstr(current->name, query) != NULL) { // strstr ищет подстроку
            printf("Found: ID=%d, Name=%s, Price=%.2f\n", current->id, current->name, current->price);
            found = 1;
        }
        current = current->next;
    }
    if (!found) printf("Nothing found.\n");
}

// Сохранение в файл
void save_SL(store_list *list, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (f == NULL) return;

    product *current = list->fr;
    while (current != NULL) {
        fprintf(f, "%d %s %s %s %.2f %d\n", 
                current->id, current->name, current->brand, current->category, current->price, current->quant);
        current = current->next;
    }
    fclose(f);
}

// Загрузка из файла
void load_SL(store_list *list, const char *filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) return;

    int id, quant;
    float price;
    char name[100], brand[100], category[50];

    while (fscanf(f, "%d %s %s %s %f %d", &id, name, brand, category, &price, &quant) == 6) {
        add_SL(list, id, name, brand, category, price, quant);
    }
    fclose(f);
}

// Очистка памяти (чтобы не было утечек)
void free_SL(store_list *list) {
    product *current = list->fr;
    while (current != NULL) {
        product *next = current->next;
        free(current);
        current = next;
    }
    list->fr = NULL;
    list->lt = NULL;
    list->n = 0;
}