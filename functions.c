#include "functions.h"

int compare_dates(Date a, Date b) {
    if (a.year != b.year) return a.year - b.year;
    if (a.month != b.month) return a.month - b.month;
    return a.day - b.day;
}

LinkedList create_list(void) {
    LinkedList list;
    list.head = NULL;
    list.tail = NULL;
    list.size = 0;
    return list;
}

void erase_list(LinkedList *list) {
    Node *cur = list->head;
    while (cur) {
        Node *tmp = cur;
        cur = cur->next;
        free(tmp);
    }
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
}

void delete_list(LinkedList *list) {
    erase_list(list);
}

void push_back_list(LinkedList *list, Liver value) {
    Node *new_node = (Node*)malloc(sizeof(Node));
    new_node->data = value;
    new_node->next = NULL;
    new_node->prev = list->tail;
    
    if (list->tail) {
        list->tail->next = new_node;
    } else {
        list->head = new_node;
    }
    list->tail = new_node;
    list->size++;
}

void push_front_list(LinkedList *list, Liver value) {
    Node *new_node = (Node*)malloc(sizeof(Node));
    new_node->data = value;
    new_node->prev = NULL;
    new_node->next = list->head;
    
    if (list->head) {
        list->head->prev = new_node;
    } else {
        list->tail = new_node;
    }
    list->head = new_node;
    list->size++;
}

Liver pop_back_list(LinkedList *list) {
    Liver empty = {0};
    if (!list->tail) return empty;
    
    Node *to_remove = list->tail;
    Liver value = to_remove->data;
    
    list->tail = to_remove->prev;
    if (list->tail) {
        list->tail->next = NULL;
    } else {
        list->head = NULL;
    }
    
    free(to_remove);
    list->size--;
    return value;
}

Liver pop_front_list(LinkedList *list) {
    Liver empty = {0};
    if (!list->head) return empty;
    
    Node *to_remove = list->head;
    Liver value = to_remove->data;
    
    list->head = to_remove->next;
    if (list->head) {
        list->head->prev = NULL;
    } else {
        list->tail = NULL;
    }
    
    free(to_remove);
    list->size--;
    return value;
}

Node* get_node_at(LinkedList *list, size_t index) {
    if (index >= list->size) return NULL;
    
    Node *cur;
    if (index < list->size / 2) {
        cur = list->head;
        for (size_t i = 0; i < index; i++) cur = cur->next;
    } else {
        cur = list->tail;
        for (size_t i = list->size - 1; i > index; i--) cur = cur->prev;
    }
    return cur;
}

Liver get_at_list(LinkedList *list, size_t index) {
    Liver empty = {0};
    Node *node = get_node_at(list, index);
    return node ? node->data : empty;
}

void insert_at_list(LinkedList *list, size_t index, Liver value) {
    if (index == 0) { push_front_list(list, value); return; }
    if (index >= list->size) { push_back_list(list, value); return; }
    
    Node *cur = get_node_at(list, index);
    Node *new_node = (Node*)malloc(sizeof(Node));
    new_node->data = value;
    new_node->prev = cur->prev;
    new_node->next = cur;
    cur->prev->next = new_node;
    cur->prev = new_node;
    list->size++;
}

void delete_at_list(LinkedList *list, size_t index) {
    if (index >= list->size) return;
    if (index == 0) { pop_front_list(list); return; }
    if (index == list->size - 1) { pop_back_list(list); return; }
    
    Node *to_remove = get_node_at(list, index);
    to_remove->prev->next = to_remove->next;
    to_remove->next->prev = to_remove->prev;
    free(to_remove);
    list->size--;
}

int is_equal_list(LinkedList *l1, LinkedList *l2) {
    if (l1->size != l2->size) return 0;
    Node *n1 = l1->head, *n2 = l2->head;
    while (n1 && n2) {
        if (n1->data.id != n2->data.id) return 0;
        n1 = n1->next;
        n2 = n2->next;
    }
    return 1;
}

void push_stack(LinkedList *stack, Liver value) { push_back_list(stack, value); }
Liver pop_stack(LinkedList *stack) { return pop_back_list(stack); }
Liver peek_stack(LinkedList *stack) { 
    Liver empty = {0};
    return stack->tail ? stack->tail->data : empty; 
}

void enqueue(LinkedList *queue, Liver value) { push_back_list(queue, value); }
Liver dequeue(LinkedList *queue) { return pop_front_list(queue); }
Liver peek_queue(LinkedList *queue) { 
    Liver empty = {0};
    return queue->head ? queue->head->data : empty; 
}

LinkedList copy_list(LinkedList *src) {
    LinkedList new_list = create_list();
    Node *cur = src->head;
    while (cur) {
        push_back_list(&new_list, cur->data);
        cur = cur->next;
    }
    return new_list;
}

void insert_sorted(LinkedList *list, Liver l) {
    if (!list->head || compare_dates(l.birth_date, list->head->data.birth_date) < 0) {
        push_front_list(list, l);
        return;
    }
    
    Node *cur = list->head;
    while (cur->next && compare_dates(cur->next->data.birth_date, l.birth_date) <= 0)
        cur = cur->next;
    
    Node *new_node = (Node*)malloc(sizeof(Node));
    new_node->data = l;
    new_node->prev = cur;
    new_node->next = cur->next;
    
    if (cur->next) cur->next->prev = new_node;
    else list->tail = new_node;
    cur->next = new_node;
    list->size++;
}

Node* find_by_id(LinkedList *list, unsigned int id) {
    Node *cur = list->head;
    while (cur) {
        if (cur->data.id == id) return cur;
        cur = cur->next;
    }
    return NULL;
}

void delete_by_id(LinkedList *list, unsigned int id) {
    Node *cur = list->head;
    while (cur) {
        if (cur->data.id == id) {
            if (cur->prev) cur->prev->next = cur->next;
            else list->head = cur->next;
            if (cur->next) cur->next->prev = cur->prev;
            else list->tail = cur->prev;
            free(cur);
            list->size--;
            return;
        }
        cur = cur->next;
    }
}

LinkedList read_from_file(const char *path) {
    LinkedList list = create_list();
    FILE *f = fopen(path, "r");
    if (!f) { perror("Error opening file"); return list; }
    
    Liver l;
    while (fscanf(f, "%u %49s %49s %49s %d %d %d %c %lf",
                  &l.id, l.surname, l.name, l.patronymic,
                  &l.birth_date.day, &l.birth_date.month, &l.birth_date.year,
                  &l.gender, &l.income) == 9) {
        insert_sorted(&list, l);
    }
    fclose(f);
    return list;
}

void write_to_file(LinkedList *list, const char *path) {
    FILE *f = fopen(path, "w");
    if (!f) { perror("Error opening file"); return; }
    Node *cur = list->head;
    while (cur) {
        fprintf(f, "%u %s %s %s %02d %02d %04d %c %.2lf\n",
                cur->data.id, cur->data.surname, cur->data.name, cur->data.patronymic,
                cur->data.birth_date.day, cur->data.birth_date.month, cur->data.birth_date.year,
                cur->data.gender, cur->data.income);
        cur = cur->next;
    }
    fclose(f);
}

void print_list(LinkedList *list) {
    Node *cur = list->head;
    while (cur) {
        printf("%u %s %s %s %02d-%02d-%04d %c %.2lf\n",
               cur->data.id, cur->data.surname, cur->data.name, cur->data.patronymic,
               cur->data.birth_date.day, cur->data.birth_date.month, cur->data.birth_date.year,
               cur->data.gender, cur->data.income);
        cur = cur->next;
    }
}

void push_action(ActionNode **undo_stack, LinkedList snapshot) {
    ActionNode *node = (ActionNode*)malloc(sizeof(ActionNode));
    node->snapshot = snapshot;
    node->next = *undo_stack;
    *undo_stack = node;
}

LinkedList undo(ActionNode **undo_stack) {
    LinkedList empty = create_list();
    if (!*undo_stack) { printf("No actions to undo.\n"); return empty; }
    ActionNode *top = *undo_stack;
    LinkedList snapshot = top->snapshot;
    *undo_stack = top->next;
    free(top);
    return snapshot;
}

void free_undo_stack(ActionNode **undo_stack) {
    while (*undo_stack) {
        ActionNode *tmp = *undo_stack;
        *undo_stack = tmp->next;
        delete_list(&tmp->snapshot);
        free(tmp);
    }
}