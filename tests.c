#include <stdio.h>
#include <assert.h>
#include "functions.h"

Liver create_liver(unsigned int id, const char* surname, int day, int month, int year, char gender, double income) {
    Liver l;
    l.id = id;
    snprintf(l.surname, sizeof(l.surname), "%s", surname);
    snprintf(l.name, sizeof(l.name), "Name");
    snprintf(l.patronymic, sizeof(l.patronymic), "Patron");
    l.birth_date.day = day;
    l.birth_date.month = month;
    l.birth_date.year = year;
    l.gender = gender;
    l.income = income;
    return l;
}

void test_create_list() {
    LinkedList list = create_list();
    assert(list.head == NULL);
    assert(list.tail == NULL);
    assert(list.size == 0);
    printf("test_create_list passed\n");
}

void test_push_back_front() {
    LinkedList list = create_list();
    push_back_list(&list, create_liver(1, "A", 1, 1, 2000, 'M', 1000));
    push_front_list(&list, create_liver(2, "B", 2, 2, 2000, 'W', 2000));
    
    assert(list.size == 2);
    assert(list.head->data.id == 2);
    assert(list.tail->data.id == 1);
    assert(list.head->next == list.tail);
    assert(list.tail->prev == list.head);
    
    delete_list(&list);
    printf("test_push_back_front passed\n");
}

void test_pop_back_front() {
    LinkedList list = create_list();
    push_back_list(&list, create_liver(1, "A", 1, 1, 2000, 'M', 1000));
    push_back_list(&list, create_liver(2, "B", 2, 2, 2000, 'W', 2000));
    
    Liver l = pop_back_list(&list);
    assert(l.id == 2);
    l = pop_front_list(&list);
    assert(l.id == 1);
    assert(list.size == 0);
    
    delete_list(&list);
    printf("test_pop_back_front passed\n");
}

void test_insert_delete_at() {
    LinkedList list = create_list();
    push_back_list(&list, create_liver(1, "A", 1, 1, 2000, 'M', 1000));
    push_back_list(&list, create_liver(3, "C", 3, 3, 2000, 'M', 3000));
    insert_at_list(&list, 1, create_liver(2, "B", 2, 2, 2000, 'W', 2000));
    
    assert(list.size == 3);
    assert(get_at_list(&list, 1).id == 2);
    
    delete_at_list(&list, 1);
    assert(list.size == 2);
    assert(list.head->next == list.tail);
    
    delete_list(&list);
    printf("test_insert_delete_at passed\n");
}

void test_insert_sorted() {
    LinkedList list = create_list();
    insert_sorted(&list, create_liver(1, "A", 10, 1, 1990, 'M', 1000));
    insert_sorted(&list, create_liver(2, "B", 5, 1, 1985, 'W', 2000));
    insert_sorted(&list, create_liver(3, "C", 20, 12, 2000, 'M', 1500));

    assert(list.head->data.id == 2);
    assert(list.head->next->data.id == 1);
    assert(list.tail->data.id == 3);

    delete_list(&list);
    printf("test_insert_sorted passed\n");
}

void test_find_by_id() {
    LinkedList list = create_list();
    insert_sorted(&list, create_liver(1, "A", 1, 1, 2000, 'M', 1000));

    Node* n = find_by_id(&list, 1);
    assert(n != NULL);
    assert(n->data.id == 1);
    assert(find_by_id(&list, 999) == NULL);

    delete_list(&list);
    printf("test_find_by_id passed\n");
}

void test_delete_by_id() {
    LinkedList list = create_list();
    insert_sorted(&list, create_liver(1, "A", 1, 1, 2000, 'M', 1000));
    insert_sorted(&list, create_liver(2, "B", 2, 2, 2000, 'W', 2000));

    delete_by_id(&list, 1);
    assert(list.size == 1);
    assert(list.head->data.id == 2);

    delete_list(&list);
    printf("test_delete_by_id passed\n");
}

void test_copy_list() {
    LinkedList list = create_list();
    insert_sorted(&list, create_liver(1, "A", 1, 1, 2000, 'M', 1000));

    LinkedList copy = copy_list(&list);
    assert(copy.size == list.size);
    assert(copy.head != list.head);
    assert(copy.head->data.id == list.head->data.id);

    delete_list(&list);
    delete_list(&copy);
    printf("test_copy_list passed\n");
}

void test_stack() {
    LinkedList stack = create_list();
    push_stack(&stack, create_liver(1, "A", 1, 1, 2000, 'M', 1000));
    push_stack(&stack, create_liver(2, "B", 2, 2, 2000, 'W', 2000));
    
    assert(peek_stack(&stack).id == 2);
    assert(pop_stack(&stack).id == 2);
    assert(pop_stack(&stack).id == 1);
    
    delete_list(&stack);
    printf("test_stack passed\n");
}

void test_queue() {
    LinkedList queue = create_list();
    enqueue(&queue, create_liver(1, "A", 1, 1, 2000, 'M', 1000));
    enqueue(&queue, create_liver(2, "B", 2, 2, 2000, 'W', 2000));
    
    assert(peek_queue(&queue).id == 1);
    assert(dequeue(&queue).id == 1);
    assert(dequeue(&queue).id == 2);
    
    delete_list(&queue);
    printf("test_queue passed\n");
}

void test_undo() {
    LinkedList list = create_list();
    ActionNode *undo_stack = NULL;

    insert_sorted(&list, create_liver(1, "A", 1, 1, 2000, 'M', 1000));
    push_action(&undo_stack, copy_list(&list));
    insert_sorted(&list, create_liver(2, "B", 2, 2, 2000, 'W', 2000));
    
    LinkedList prev = undo(&undo_stack);
    assert(prev.size == 1);

    delete_list(&list);
    delete_list(&prev);
    free_undo_stack(&undo_stack);
    printf("test_undo passed\n");
}

int main() {
    test_create_list();
    test_push_back_front();
    test_pop_back_front();
    test_insert_delete_at();
    test_insert_sorted();
    test_find_by_id();
    test_delete_by_id();
    test_copy_list();
    test_stack();
    test_queue();
    test_undo();

    printf("\nAll tests passed!\n");
    return 0;
}