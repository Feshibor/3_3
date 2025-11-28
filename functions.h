#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    unsigned int id;
    char surname[50];
    char name[50];
    char patronymic[50];
    Date birth_date;
    char gender;
    double income;
} Liver;

typedef struct Node {
    Liver data;
    struct Node *prev;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
    Node *tail;
    size_t size;
} LinkedList;

typedef struct ActionNode {
    LinkedList snapshot;
    struct ActionNode *next;
} ActionNode;

LinkedList create_list(void);
void erase_list(LinkedList *list);
void delete_list(LinkedList *list);
void push_back_list(LinkedList *list, Liver value);
void push_front_list(LinkedList *list, Liver value);
Liver pop_back_list(LinkedList *list);
Liver pop_front_list(LinkedList *list);
void insert_at_list(LinkedList *list, size_t index, Liver value);
void delete_at_list(LinkedList *list, size_t index);
Liver get_at_list(LinkedList *list, size_t index);
int is_equal_list(LinkedList *l1, LinkedList *l2);

void push_stack(LinkedList *stack, Liver value);
Liver pop_stack(LinkedList *stack);
Liver peek_stack(LinkedList *stack);

void enqueue(LinkedList *queue, Liver value);
Liver dequeue(LinkedList *queue);
Liver peek_queue(LinkedList *queue);

int compare_dates(Date a, Date b);
LinkedList copy_list(LinkedList *src);
void insert_sorted(LinkedList *list, Liver l);
Node* find_by_id(LinkedList *list, unsigned int id);
void delete_by_id(LinkedList *list, unsigned int id);
LinkedList read_from_file(const char *path);
void write_to_file(LinkedList *list, const char *path);
void print_list(LinkedList *list);

void push_action(ActionNode **undo_stack, LinkedList snapshot);
LinkedList undo(ActionNode **undo_stack);
void free_undo_stack(ActionNode **undo_stack);

#endif