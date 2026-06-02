#include <stdio.h>
#include <string.h>
#include "../include/stack.h"

void stack_init(Stack* s) {
    s->top = -1;
}

int stack_is_empty(Stack* s) {
    return s->top == -1;
}

int stack_is_full(Stack* s) {
    return s->top >= MAX_STACK_SIZE - 1;
}

int stack_push(Stack* s, Operation op) {
    if (stack_is_full(s)) {
        printf("Stack is full! Cannot undo more operations.\n");
        return 0;
    }
    
    s->data[++s->top] = op;
    return 1;
}

Operation stack_pop(Stack* s) {
    Operation empty = {0};
    
    if (stack_is_empty(s)) {
        printf("Stack is empty! No operations to undo.\n");
        return empty;
    }
    
    return s->data[s->top--];
}

Operation* stack_peek(Stack* s) {
    if (stack_is_empty(s)) {
        return NULL;
    }
    return &s->data[s->top];
}

void stack_display(Stack* s) {
    if (stack_is_empty(s)) {
        printf("No operations in undo stack.\n");
        return;
    }
    
    printf("\n=== UNDO STACK (Recent Operations) ===\n");
    printf("%-12s %-15s %-25s %-8s\n", "Type", "Batch ID", "Medicine", "Quantity");
    printf("--------------------------------------------------------------------\n");
    
    for (int i = s->top; i >= 0; i--) {
        printf("%-12s %-15s %-25s %-8d\n",
               s->data[i].type,
               s->data[i].batch_id,
               s->data[i].medicine_name,
               s->data[i].quantity);
    }
    printf("\nTotal Operations: %d\n", s->top + 1);
}