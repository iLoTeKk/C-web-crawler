#ifndef QUEUE_H
#define QUEUE_H
#include<stdlib.h>
#include<stdio.h>
#include<stdbool.h>


typedef struct{
    void **arr;
    int front;
    int rear;
    size_t maxSize;
}Queue;

bool queueInit(Queue*queue, size_t size);
void queueDelete(Queue*queue);
bool queueAdd(Queue*queue, void*element);
void* queuePop(Queue*queue);
void* queueFront(Queue*queue);
void* queueRear(Queue*queue);
bool queueIsEmpty(Queue*queue);
bool queueIsFull(Queue*queue);




#endif