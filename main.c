#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "functions.h"

int main() {
    LinkedList list = create_list();
    ActionNode *undo_stack = NULL;
    char choice[20];

    while (1) {
        printf("\nChoose action: load, save, add, delete, find, modify, undo, print, exit\n> ");
        scanf("%19s", choice);

        if (strcmp(choice, "exit") == 0) break;

        if (strcmp(choice, "load") == 0) {
            char path[256];
            printf("Enter file path to load: ");
            scanf("%255s", path);
            delete_list(&list);
            free_undo_stack(&undo_stack);
            list = read_from_file(path);
            printf("List loaded.\n");
        } 
        else if (strcmp(choice, "save") == 0) {
            char path[256];
            printf("Enter file path to save: ");
            scanf("%255s", path);
            write_to_file(&list, path);
            printf("List saved.\n");
        } 
        else if (strcmp(choice, "add") == 0) {
            Liver l;
            printf("Enter id, surname, name, patronymic, dd mm yyyy, gender(M/W), income: ");
            scanf("%u %49s %49s %49s %d %d %d %c %lf", &l.id, l.surname, l.name, l.patronymic,
                  &l.birth_date.day, &l.birth_date.month, &l.birth_date.year, &l.gender, &l.income);
            push_action(&undo_stack, copy_list(&list));
            insert_sorted(&list, l);
            printf("Added.\n");
        } 
        else if (strcmp(choice, "delete") == 0) {
            unsigned int id;
            printf("Enter id to delete: ");
            scanf("%u", &id);
            push_action(&undo_stack, copy_list(&list));
            delete_by_id(&list, id);
            printf("Deleted.\n");
        } 
        else if (strcmp(choice, "find") == 0) {
            unsigned int id;
            printf("Enter id to find: ");
            scanf("%u", &id);
            Node* n = find_by_id(&list, id);
            if (n) printf("Found: %s %s %s %.2lf\n", n->data.surname, n->data.name, n->data.patronymic, n->data.income);
            else printf("Not found.\n");
        } 
        else if (strcmp(choice, "modify") == 0) {
            unsigned int id;
            printf("Enter id to modify: ");
            scanf("%u", &id);
            Node* n = find_by_id(&list, id);
            if (!n) { printf("Not found.\n"); continue; }
            push_action(&undo_stack, copy_list(&list));
            printf("Enter new surname, name, patronymic, dd mm yyyy, gender(M/W), income: ");
            scanf("%49s %49s %49s %d %d %d %c %lf", n->data.surname, n->data.name, n->data.patronymic,
                  &n->data.birth_date.day, &n->data.birth_date.month, &n->data.birth_date.year,
                  &n->data.gender, &n->data.income);
            printf("Modified.\n");
        } 
        else if (strcmp(choice, "undo") == 0) {
            LinkedList prev = undo(&undo_stack);
            if (prev.head || prev.size == 0) { 
                delete_list(&list); 
                list = prev; 
                printf("Undo performed.\n"); 
            }
        } 
        else if (strcmp(choice, "print") == 0) {
            print_list(&list);
        } 
        else {
            printf("Unknown command.\n");
        }
    }

    delete_list(&list);
    free_undo_stack(&undo_stack);

    return 0;
}