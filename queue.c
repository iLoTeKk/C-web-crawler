#include"queue.h"

bool queueInit(Queue*queue, size_t size){
    if(!queue || size == 0){
        return false;
    }

    queue->arr = malloc(size * sizeof(void*));
    if(!queue->arr){
        return false;
    }

    queue->maxSize = size;
    queue->front = 0;
    queue->rear = 0;

    return true;
}

void queueDelete(Queue*queue){
    if(!queue){
        return false;
    }
    if(queue->arr){
        free(queue->arr);
        queue->arr = NULL;
        queue->front = 0;
        queue->rear = 0;
        queue->maxSize = 0;
    }
    return true;
}

bool queueAdd(Queue*queue, void*element){
    if(queueIsFull(queue)){
        return false;
    }

    queue->rear = (queue->rear + 1)  % queue->maxSize;
    queue->arr[queue->rear] = element;
    return true;
}

void* queuePop(Queue*queue){
    if(queueIsEmpty(queue)){
        return NULL;
    }

    queue->front = (queue->front + 1) % queue->maxSize;
    return queue->arr[queue->front];
}

void* queueFront(Queue*queue){
    if(queueIsEmpty(queue)){
        return NULL;
    }

    return queue->arr[(queue->front + 1) % queue->maxSize];
}

void* queueRear(Queue*queue){
    if(queueIsEmpty(queue)){
        return NULL;
    }
    return queue->arr[queue->rear];
}

bool queueIsEmpty(Queue*queue){
    if(!queue){
        return false;
    }
    return queue->front == queue->rear;
}

bool queueIsFull(Queue*queue){
    if(!queue){
        return false;
    }
    return (queue->rear + 1)% queue->maxSize == queue->front;
}
