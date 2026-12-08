/*
* Since We're Depending on void pointers for this Stack implementation all the Elements passed
* to this stack should be Heap Allocated Elements
*/
#include"stack.h"

/*
* A Generic Stack Initializer, since the size of pointers are the same across all types (8-byte)
* thus sizeof(void*) gurantees Generic initializer.
*/
bool stackInit(Stack *stack, size_t size){
    if(!stack || size == 0){
        return false;
    }

    stack->arr = malloc(size * sizeof(void*));
    if(stack->arr == NULL){
        return false;
    }

    stack->maxSize = size;
    stack->top = -1;

    return true;
}

void stackDelete(Stack *stack){
    if(!stack){
        return;
    }

    if(stack->arr){
        free(stack->arr);
        stack->arr = NULL;
        stack->maxSize = 0;
        stack->top = -1;   
    }
}

/*
* This Adds the pointer of that element to the array.
* Only Heap Allocated elements are valid to be passed here.
* Elements Should be passed by address.
* The Stack doesn't support auto-grow with realloc.
*/
bool stackAdd(Stack* stack, void* element){
    if(stackIsFull(stack)){
        return false;
    }

    stack->arr[++stack->top] = element;
    return true;
}

void* stackPop(Stack* stack){
    if(stackIsEmpty(stack)){
        return NULL;
    }
    return stack->arr[stack->top--];

}

void* stackPeek(Stack*stack){
    if(stackIsEmpty(stack)){
        return NULL;
    }
    return stack->arr[stack->top];
}

bool stackIsEmpty(Stack* stack){
    if(!stack){
        return true;
    }
    return stack->top == -1;
}

bool stackIsFull(Stack* stack){
    if(!stack){
        return true;
    }
    return (size_t)(stack->top + 1) >=  stack->maxSize;
}

