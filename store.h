#ifndef STORE_H
#define STORE_H

// Структура товара (стройматериалы)
typedef struct Product {
    int id;
    char name[100];
    char brand[100];
    char category[50]; // Замена siz (размера) на категорию
    float price;
    int quant;

    struct Product *next; // Указатель на следующий
    struct Product *prev; // Указатель на предыдущий (двусвязный список)
} product;

// Структура списка
typedef struct {
    product *fr; // Голова списка (first)
    product *lt; // Хвост списка (last)
    int n;       // Количество элементов
} store_list;

void load_SL(store_list *list, const char *filename);
void save_SL(store_list *list, const char *filename);
void free_SL(store_list *list);
void add_SL(store_list *list, int id, const char *name, const char *brand, const char *category, float price, int quant);
void print_SL(store_list *list);
void del_SL(store_list *list, int index);
void edit_SL(store_list *list);
void search_SL(store_list *list);

#endif