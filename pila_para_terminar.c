#include <stdlib.h>   // malloc and friends
#include <stdbool.h>  // bool, true y false
#include <stdio.h>    // printf y scanf
#include <assert.h>   // assert

typedef struct
{
	int* stack;
	size_t top;
	size_t capacity;
} Stack;

Stack* Stack_New(size_t capacity);
void Stack_Delete(Stack** pThis);
void Stack_Push(Stack* this, int item);
int Stack_Pop(Stack* this);
int Stack_Peek(Stack* this);
bool Stack_IsEmpty(Stack* this);
bool Stack_IsFull(Stack* this);
size_t Stack_Len(Stack* this);
size_t Stack_Capacity(Stack* this);
void Stack_MakeEmtpy(Stack* this);

//----------------------------------------------------------------------
//  Implementación, Stack.c
//----------------------------------------------------------------------

Stack* Stack_New(size_t capacity)
{
	Stack* s = (Stack*)malloc(sizeof(Stack));
	assert(s != NULL);

	s->stack = (int*)malloc(capacity * sizeof(int));
	assert(s->stack != NULL);

	s->top = 0;
	s->capacity = capacity;

	return s;
}

void Stack_Delete(Stack** pThis)
{
	assert(pThis != NULL && *pThis != NULL);

	free((*pThis)->stack);
	free(*pThis);
	*pThis = NULL;
}

void Stack_Push(Stack* this, int item)
{
	assert(this != NULL);
	assert(!Stack_IsFull(this));

	this->stack[this->top++] = item;
}

int Stack_Pop(Stack* this)
{
	assert(this != NULL);
	assert(!Stack_IsEmpty(this));

	return this->stack[--this->top];
}

int Stack_Peek(Stack* this)
{
	assert(this != NULL);
	assert(!Stack_IsEmpty(this));

	return this->stack[this->top - 1];
}

void Stack_MakeEmtpy(Stack* this)
{
	assert(this != NULL);
	this->top = 0;
}

bool Stack_IsEmpty(Stack* this)
{
	return (this->top == 0);
}

bool Stack_IsFull(Stack* this)
{
	return (this->top >= this->capacity);
}

size_t Stack_Capacity(Stack* this)
{
	return this->capacity;
}

size_t Stack_Len(Stack* this)
{
	return this->top;
}

//----------------------------------------------------------------------
//  Driver program, main.c
//----------------------------------------------------------------------
#include "Stack.h"

int main() {
    Stack* pila = Stack_New(5);
    printf("Pila inicializada con capacidad %zu.\n", Stack_Capacity(pila));

    int n, valor;

    // PUSH
    printf("¿Cuántos elementos deseas apilar? (máx %zu): ", Stack_Capacity(pila));
    scanf("%d", &n);
    for (int i = 0; i < n && !Stack_IsFull(pila); ++i) {
        printf("Elemento #%d: ", i + 1);
        scanf("%d", &valor);
        Stack_Push(pila, valor);
        printf("Tope actual: %d\n", Stack_Peek(pila));
    }

    // POP
    printf("¿Cuántos elementos deseas desapilar? ");
    scanf("%d", &n);
    for (int i = 0; i < n && !Stack_IsEmpty(pila); ++i) {
        valor = Stack_Pop(pila);
        printf("Desapilado: %d\n", valor);
        if (!Stack_IsEmpty(pila))
            printf("Nuevo tope: %d\n", Stack_Peek(pila));
    }

    // Mostrar estado final
    printf("Elementos restantes: %zu\n", Stack_Len(pila));
    printf("¿La pila está vacía? %s\n", Stack_IsEmpty(pila) ? "Sí" : "No");
    printf("¿La pila está llena? %s\n", Stack_IsFull(pila) ? "Sí" : "No");

    // Vaciar pila
    Stack_MakeEmtpy(pila);
    printf("Pila vaciada. Elementos: %zu\n", Stack_Len(pila));

    Stack_Delete(&pila);
    return 0;
}
