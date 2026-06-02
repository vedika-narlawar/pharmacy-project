#ifndef STACK_H
#define STACK_H

#define MAX_STACK_SIZE 100

typedef struct Operation {
    char type[20]; // ADD, DELETE, DISPENSE, UPDATE
    char batch_id[20];
    char medicine_name[50];
    int quantity;
    char expiry_date[11];
    char timestamp[30];
} Operation;

typedef struct Stack {
    Operation data[MAX_STACK_SIZE];
    int top;
} Stack;

// Function declarations
void stack_init(Stack* s);
int stack_is_empty(Stack* s);
int stack_is_full(Stack* s);
int stack_push(Stack* s, Operation op);
Operation stack_pop(Stack* s);
Operation* stack_peek(Stack* s);
void stack_display(Stack* s);

#endif