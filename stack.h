#ifndef STACK_H
#define STACK_H
#define HEAP
#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>


/*
* Generic Stack Structure.
*/
#ifdef HEAP

/*
* Using void**, because We need it generic.
* Using **, because the first pointer is for the inner element
* and the second pointer is for the array holding those elements.
*/
typedef struct{
    void **arr;
    size_t maxSize;
    int top;
}Stack;

#else

/*
* This is used if we don't want to pass only heap allocated element.
* By using Unsigned char we can do pointer arethmatic, since sizeof(unsigned char) is guranted to be 1.
* This is equivilent to template in C++.
*/
typedef struct{
    unsigned char *arr;
    size_t elementSize;
    size_t maxSize;
    int top;
}Stack;

#endif


#ifdef HEAP

bool stackInit(Stack *stack, size_t size);
void* stackPop(Stack* stack);
void* stackPeek(Stack*stack);

#else

bool stackInit(Stack *stack, size_t size, size_t elementSize);
bool stackPop(Stack* stack, void* out);
bool stackPeek(Stack*stack, void* out);

#endif

void stackDelete(Stack *stack);
bool stackAdd(Stack* stack, void* element);
bool stackIsEmpty(Stack* stack);
bool stackIsFull(Stack* stack);


#endif