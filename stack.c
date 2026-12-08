/*
* Since We're Depending on void pointers for this Stack implementation all the Elements passed
* to this stack should be Heap Allocated Elements
*/
#include"stack.h"
#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#include<string.h>  


/*
* A Generic Stack Initializer, since the size of pointers are the same across all types (8-byte)
* thus sizeof(void*) gurantees Generic initializer.
*/
#ifdef HEAP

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

#else

/*
* This will allow the user to pass a stack allocated element since we're using memcpy() to copy that element.
*/
bool stackInit(Stack *stack, size_t size, size_t elementSize){
    if(!stack || size == 0 || elementSize == 0){
        return false;
    }

    stack->arr = malloc(size * elementSize);
    if(stack->arr == NULL){
        return false;
    }
    stack->elementSize = elementSize;
    stack->maxSize = size;
    stack->top = -1;

    return true;
}

#endif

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
    #ifdef HEAP
    

    stack->arr[++stack->top] = element;
    return true;

    #else
    if(!element){
        return false;
    }

    void *destPtr = stack->arr + (++stack->top * stack->elementSize);
    memcpy(destPtr, element, stack->elementSize );
    return true;

    #endif
}

#ifdef HEAP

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

#else

bool stackPop(Stack* stack, void* out){
    if(stackIsEmpty(stack) || !out){
        return false;
    }

    void *src = stack->arr + (stack->top-- * stack->elementSize);
    memcpy(out, src, stack->elementSize);
    return true;

}

bool stackPeek(Stack*stack, void* out){
    if(stackIsEmpty(stack) || !out){
        return false;
    }

    void *src = stack->arr + (stack->top * stack->elementSize);
    memcpy(out, src, stack->elementSize);
    return true;
}

#endif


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

