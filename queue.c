#include "queue.h"
#include <stdio.h>
#include <stdlib.h>

Queue* createQueue(int size) {
	Queue* q = (Queue*)malloc(sizeof(Queue));
	q->elements = (int*)malloc(sizeof(int) * size);
	q->size = size;
	q->head = 0;
	q->tail = -1;
	q->count = 0;
	return q;
}

void freeQueue(Queue* q) {
	if (q) 
	{
		free(q->elements);
		free(q);
	}
}

bool isEmpty(Queue* q) {
	return q->count == 0;
}

bool isFull(Queue* q) {
	return q->count == q->size;
}

bool enqueue(Queue* q, int value) {
	if (isFull(q)) 
		return false;
	q->tail = (q->tail + 1) % q->size;
	q->elements[q->tail] = value;
	q->count++;
	return true;
}

//Usalo solamente si sabes que estás trabajando con una cola de prioridad
//de otro modo no funcionará, devuelve un int porque devuelve la posición
//donde se colocó
int enqueuePriority(Queue* q, int value){
	if (enqueue(q, value))
	{
		int idx = q->tail;
		int idxPrev;
		for (int i = 0; i < q->count - 1; i++)
		{
			idxPrev = prev(q,idx);
			if (q->elements[idx] < q->elements[idxPrev])
			{
				swap(&q->elements[idxPrev], &q->elements[idx]);
				idx = idxPrev;
			}
			else
				return idx;
		}
	}
	return q->head;
}
int prev(Queue* q, int idx)
{
	if (idx-1 < 0)
		return q->size - 1;
	idx--;
	return idx; 
}
void swap(int* a, int* b){
	int temp = *a;
	*a = *b;
	*b = temp;
}
	
int dequeue(Queue* q) {
	if (isEmpty(q)) 
		return NULL;
	int val = q->elements[q->head];
	q->head = (q->head + 1) % q->size;
	q->count--;
	return val;
}

int peek(Queue* q) {
	if (isEmpty(q)) 
		return NULL;
	int value = q->elements[q->head];
	return value;
}

void printQueue(Queue* q) {
	if (isEmpty(q)) {
		printf("Queue is empty\n");
		return;
	}
	printf("head-> [");
	for (int i = 0; i < q->count; i++) {
		int index = (q->head + i) % q->size;
		printf("%d, ", q->elements[index]);
	}
	printf("] <- tail\n");
}

bool inQueue(Queue* q, int val){
	for (int i = 0; i < q->count; i++)
		if (q->elements[(q->head + i)%q->size] == val)
			return true;
	return false;
}
