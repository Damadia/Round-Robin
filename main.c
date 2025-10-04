#include "queue.h"
#include <stdio.h>
#include <stdlib.h>
#include<locale.h> 

void printCol(int* arr, int size, char* leyend);
void checkForNewArrival(Queue* q, int* arrival, bool* completed, int size, int time);
int searchProcessIdx(int* currentProccess,int* arrival, int val, int size, int j);
bool inArray(int* currentProccess, int val, int size);
bool checkAllDo(bool* completed, int size);
void subtractArray(int* a, int* b, int* res, int size);
float avg(int* arr, int n);

int main(int argc, char *argv[]) {
	/*Queue* q2 = createQueue(5);
	printf("Pos: %d\n",enqueuePriority(q2, 217));
	printf("Pos: %d\n",enqueuePriority(q2, 214));
	printf("Pos: %d\n",enqueuePriority(q2, 216));
	printQueue(q2);*/
	setlocale(LC_CTYPE, "Spanish");
	
	int proccess, quantum, timer = 0;
	float avgWait, avgTAT;
	printf("Tecleé la cantidad de procesos\n");
	scanf("%d", &proccess);
	
	int burst[proccess], arrival[proccess], completion[proccess], wait[proccess], turn[proccess], remaining[proccess];
	bool completed[proccess];
	//Inicialmente nada se ha completado
	for (int i = 0; i < proccess; i++)
		completed[i] = false;
	Queue* q = createQueue(proccess); //La cola solo guarda índices que indican que proceso que está al frente
	int temp;
	printf("|| Introduzca los tiempos de rafaga ||\n");
	for (int i = 0;i < proccess;i++)
	{
		printf("Para el proceso P%d: ", i);
		scanf("%d",&burst[i]);
	}
	
	//Copiar los tiempos de ráfaga para no perder la información a la hora de imprimir
	for (int i = 0; i < proccess; i++)
		remaining[i] = burst[i];
	
	
	//8,6,11,9,7 prueba estos
	printf("|| Introduzca los tiempos de llegada ||\n");
	for (int i = 0;i < proccess;i++)
	{
		printf("Para el proceso P%d: ", i);
		scanf("%d",&arrival[i]);
	}
	printCol(arrival,proccess,"Arrival");
	printf("|| Introduzca el quantum ||\n");
	scanf("%d", &quantum);
	// Hay que aumenta el tiempo en uno hasta que encuentré el primer proceso
	// de acuerdo con los tiempos de llegada (pueden llegar más de un proceso a la vez)
	
	while(isEmpty(q))
	{
		//printf("%dms\n", timer);
		checkForNewArrival(q, arrival, completed, proccess, timer);
		timer++;
	}
	timer--;
	int amountQ = q->count;
	int currentProccess;
	while(!checkAllDo(completed, proccess))
	{
		timer += quantum;
		checkForNewArrival(q, arrival, completed, proccess, timer);
		if (isEmpty(q))
			continue;
		currentProccess = dequeue(q);
			
		remaining[currentProccess] -= quantum;
		if (remaining[currentProccess] <= 0)
		{
			completed[currentProccess] = true;
			completion[currentProccess] = timer + remaining[currentProccess];
			timer += remaining[currentProccess];
		}
		else
			enqueue(q, currentProccess);
	}
	
	
	
	// Calcular Turnaround Time
	subtractArray(completion, arrival, turn, proccess);
	// Calcular Waiting time
	subtractArray(turn, burst, wait, proccess);
	
	printf("[ %-35s: ", "Procesos");
	for (int i = 0; i < proccess; i++)
		printf("P%-6d, ", i);
	printf("\t]\n");
	printCol(arrival, proccess, "Tiempos de llegada");
	printCol(burst, proccess, "Tiempos de ráfaga");
	printCol(completion, proccess, "Tiempos de terminación");
	printCol(turn, proccess, "Tiempos de giro de vuelta");
	printCol(wait, proccess, "Tiempos de espera");
	avgTAT = avg(turn, proccess);
	avgWait = avg(wait, proccess);
	printf("\nPromedio de giro de vuelta: %15f\n", avgTAT);
	printf("Promedio de espera: %15f\n", avgWait);
	//printQueue(q);
}

float avg(int* arr, int n)
{
	float sum = 0;
	for (int i = 0; i < n; i++)
		sum += arr[i];
	return sum/n;
}

void subtractArray(int* a, int* b, int* res, int size)
{
	for (int i = 0; i < size; i++)
		res[i] = a[i] - b[i];
}

void printCol(int* arr, int size, char* leyend)
{
	printf("[ %-35s: ", leyend);
	for (int i = 0; i < size; i++)
		printf("%-6d, ", arr[i]);
	printf("\t]\n");
}

void checkForNewArrival(Queue* q, int* arrival, bool* completed, int size, int time)
{
	int proIdx[size];
	Queue* priorityQueue = createQueue(size); //Cola de prioridad para controlar los
												 //tiempos de llegada
	int temp;
	
	//Primero encolamos por prioridad de acuerdo al tiempo a todos los nuevos
	// procesos
	
	for (int i = 0; i < size; i++){
		/*
		if (time >= arrival[i])
			printf("P%d 1st condition TRUE\n", i);
		else
			printf("P%d 1st condition FALSE\n", i);
		if (!inQueue(q, i))
			printf("P%d 2nd condition TRUE\n", i);
		else
			printf("P%d 2nd condition FALSE\n", i);
		if (!completed[i])
			printf("P%d 3rd condition TRUE\n", i);
		else
			printf("P%d 3rd condition FALSE\n", i);*/
		if (time >= arrival[i] && !inQueue(q, i) && !completed[i])	
			enqueuePriority(priorityQueue, arrival[i]);
	}
	//Ahora que tenemos los tiempos por prioridad, lo asignamos con su correspondiente
	//proceso verificando la igualdad (no importa si hay tiempo repetidos, a efectos)
	//prácticos es lo mismo)
	int newIdx;
	//printf("Amount of new proccess: %d\n", priorityQueue->count);
	int amountNewProccess = priorityQueue->count;
	for (int i = 0; i < amountNewProccess; i++)
	{
		newIdx = searchProcessIdx(proIdx, arrival, dequeue(priorityQueue), size,i);
		printf("Idx found: %d\n",newIdx);
		proIdx[i] = newIdx;
	}
	//printCol(proIdx,priorityQueue->count,"Data");
	//Finalmente encolar los nuevos procesos ya ordenados
	for (int i = 0; i < amountNewProccess; i++)
	{
		printf("New process added: P%d\n", proIdx[i]);
		enqueue(q, proIdx[i]);
	}
		
	//printQueue(q);
	//scanf("%d",&temp);
}

int searchProcessIdx(int* currentProccess,int* arrival, int val, int size, int j)
{
	for (int i = 0; i < size; i++)
	{
		//printf("Arrival: %d; ValueToSearch: %d; Index: %d\n",arrival[i],val,i);
		//printf("------------------------------------------------\n");
		if (inArray(currentProccess,i,j))
			continue;
		if (arrival[i] == val)
			return i;
	}
	//Error
	printf("No se encontró al proceso con valor de llegada: %d\n",val);
	return -1;
}

bool inArray(int* arr, int val, int size)
{
	for (int i = 0; i < size; i++)
	{
		//printf("°° Probably junk: %d \n°°", arr[i]);
		if (arr[i] == val)
			return true;
	}
	return false;
}

bool checkAllDo(bool* completed, int size)
{
	for (int i = 0; i < size; i++)
		if (!completed[i])
			return false;
	return true;
}
