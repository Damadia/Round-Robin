#ifndef QUEUE_H
#define QUEUE_H

#include <stdbool.h>

// Queue structure
typedef struct {
	int *elements;      
	int size;       
	int head;      
	int tail;       
	int count;      
} Queue;

Queue* createQueue(int size);
void freeQueue(Queue* q);

bool isEmpty(Queue* q);
bool isFull(Queue* q);

bool enqueue(Queue* q, int value);
int enqueuePriority(Queue* q, int value);
int prev(Queue* q,int idx);
void swap(int* a, int* b);
int dequeue(Queue* q);
int peek(Queue* q);

void printQueue(Queue* q);
bool inQueue(Queue* q, int val);
	
#endif
