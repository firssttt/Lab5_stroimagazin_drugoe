#include <stdio.h>
#include "store.h"

int main() {
    store_list list;
    list.fr = NULL;
    list.lt = NULL;
    list.n = 0;
    int choice = -1;

    load_SL(&list, "products.txt");

    while (choice != 0) {
        printf("\n1. Display all products\n");
        printf("2. Add product\n");
        printf("3. Delete product\n");
        printf("4. Edit product\n");
        printf("5. Find product\n");
        printf("6. Save\n");
        printf("0. Exit\n");
        printf("\nYour choice: ");
        scanf("%i", &choice);
        printf("\n");

        if (choice == 1) {
            print_SL(&list);
        } else if (choice == 2) {
            int id, quant;
            float price;
            char name[100], brand[100], category[50];

            printf("Enter id : "); scanf("%i", &id);
            printf("Enter name : "); scanf("%s", name);
            printf("Enter brand : "); scanf("%s", brand);
            printf("Enter category : "); scanf("%s", category);
            printf("Enter price : "); scanf("%f", &price);
            printf("Enter quantity : "); scanf("%i", &quant);

            add_SL(&list, id, name, brand, category, price, quant);
            
        } else if (choice == 3) {
            int index;
            printf("Which number to delete? "); scanf("%i", &index);
            del_SL(&list, index - 1); // Удаление по индексу (номеру в списке)
            
        } else if (choice == 4) {
            edit_SL(&list);
            
        } else if (choice == 5) {
            search_SL(&list);
            
        } else if (choice == 6) {
            save_SL(&list, "products.txt");
            printf("Save successfully.\n");
        }
    }
    
    free_SL(&list);
    return 0;
}