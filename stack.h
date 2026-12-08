#ifndef STACK_H
#define STACK_H
#include<stdio.h>
#include<stdbool.h>


/*
* Generic Stack Structure.
* Using void**, because We need it generic.
* Using **, because the first pointer is for the inner element
* and the second pointer is for the array holding those elements.
*/
typedef struct{
    void **arr;
    size_t maxSize;
    int top;
}Stack;


bool stackInit(Stack *stack, size_t size);
void stackDelete(Stack *stack);
bool stackAdd(Stack* stack, void* element);
void* stackPop(Stack* stack);
void* stackPeek(Stack*stack);
bool stackIsEmpty(Stack* stack);
bool stackIsFull(Stack* stack);


#endif