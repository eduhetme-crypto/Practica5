#include <stdlib.h>   // malloc, free
#include <stdbool.h>  // bool, true, false
#include <stdio.h>    // printf
#include <assert.h>   // assert

typedef struct
{
	int* queue;        // Arreglo dinámico de ints
	size_t front;      // Índice al elemento más antiguo
	size_t back;       // Índice al elemento más reciente
	size_t len;        // Número actual de elementos
	size_t capacity;   // Capacidad máxima
} Queue;

// Declaraciones
Queue* Queue_New(size_t capacity);
void   Queue_Delete(Queue** this);
void   Queue_Enqueue(Queue* this, int data);
int    Queue_Dequeue(Queue* this);
int    Queue_Peek(Queue* this);
bool   Queue_IsEmpty(Queue* this);
bool   Queue_IsFull(Queue* this);
size_t Queue_Len(Queue* this);
size_t Queue_Capacity(Queue* this);
void   Queue_MakeEmpty(Queue* this);

// Implementaciones

Queue* Queue_New(size_t capacity)
{
	Queue* q = (Queue*)malloc(sizeof(Queue));
	assert(q != NULL);

	q->queue = (int*)malloc(capacity * sizeof(int));
	assert(q->queue != NULL);

	q->front = 0;
	q->back = 0;
	q->len = 0;
	q->capacity = capacity;

	return q;
}

void Queue_Delete(Queue** this)
{
	assert(this != NULL && *this != NULL);
	free((*this)->queue);
	free(*this);
	*this = NULL;
}

void Queue_Enqueue(Queue* this, int data)
{
	assert(this != NULL);
	assert(!Queue_IsFull(this));

	this->queue[this->back] = data;
	this->back = (this->back + 1) % this->capacity;
	this->len++;
}

int Queue_Dequeue(Queue* this)
{
	assert(this != NULL);
	assert(!Queue_IsEmpty(this));

	int value = this->queue[this->front];
	this->front = (this->front + 1) % this->capacity;
	this->len--;
	return value;
}

int Queue_Peek(Queue* this)
{
	assert(this != NULL);
	assert(!Queue_IsEmpty(this));

	return this->queue[this->front];
}

bool Queue_IsEmpty(Queue* this)
{
	assert(this != NULL);
	return this->len == 0;
}

bool Queue_IsFull(Queue* this)
{
	assert(this != NULL);
	return this->len == this->capacity;
}

size_t Queue_Len(Queue* this)
{
	assert(this != NULL);
	return this->len;
}

size_t Queue_Capacity(Queue* this)
{
	assert(this != NULL);
	return this->capacity;
}

void Queue_MakeEmpty(Queue* this)
{
	assert(this != NULL);
	this->front = 0;
	this->back = 0;
	this->len = 0;
}

// Programa de prueba
#include "Queue.h"

int main() {
    Queue* cola = Queue_New(5);
    printf("Cola inicializada vacía.\n");

    int n, valor;

    // Paso 5: Insertar elementos (ENQUEUE)
    printf("¿Cuántos elementos deseas encolar? (máx %zu): ", Queue_Capacity(cola));
    scanf("%d", &n);
    if ((size_t)n > Queue_Capacity(cola)) n = (int)Queue_Capacity(cola);

    for (int i = 0; i < n && !Queue_IsFull(cola); ++i) {
        printf("Elemento #%d: ", i + 1);
        scanf("%d", &valor);
        Queue_Enqueue(cola, valor);
        printf("Elemento encolado. Frente actual: %d. Elementos en cola: %zu\n", Queue_Peek(cola), Queue_Len(cola));
    }

    // Paso 6: Extraer elementos (DEQUEUE)
    printf("¿Cuántos elementos deseas desencolar? ");
    scanf("%d", &n);

    for (int i = 0; i < n && !Queue_IsEmpty(cola); ++i) {
        valor = Queue_Dequeue(cola);
        printf("Elemento desencolado: %d. ", valor);
        if (!Queue_IsEmpty(cola)) {
            printf("Nuevo frente: %d. ", Queue_Peek(cola));
        }
        printf("Elementos restantes: %zu\n", Queue_Len(cola));
    }

    Queue_Delete(&cola);
    return 0;
}