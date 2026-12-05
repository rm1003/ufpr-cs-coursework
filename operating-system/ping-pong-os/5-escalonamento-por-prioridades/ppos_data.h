// PingPongOS - PingPong Operating System
// Prof. Carlos A. Maziero, DINF UFPR
// Versão 1.5 -- Março de 2023

// Estruturas de dados internas do sistema operacional

#ifndef __PPOS_DATA__
#define __PPOS_DATA__

#include <stdio.h>
#include <stdlib.h>
#include <ucontext.h>		// biblioteca POSIX de trocas de contexto
#include <valgrind/valgrind.h>

#include "queue.h"

// DEFINES
#define STACKSIZE 64*1024	/* tamanho de pilha das threads */
#define READY 1
#define RUNNING 2
#define SUSPENDED 3
#define FINISHED 4

#define TASK_AGING -1

// Estrutura que define um Task Control Block (TCB)
typedef struct task_t
{
  struct task_t *prev, *next ;    // ponteiros para usar em filas
  int id ;				                // identificador da tarefa
  ucontext_t context ;			      // contexto armazenado da tarefa
  int status ;			              // pronta, rodando, suspensa, terminada... 
  int vg_id ;                     // ID da pilha da tarefa no Valgrind
  int base_prio;                  // prioridade base
  int prio;                       // prioridade real
  // ... (outros campos serão adicionados mais tarde)
} task_t ;

// estrutura que define um semáforo
typedef struct
{
  // preencher quando necessário
} semaphore_t ;

// estrutura que define um mutex
typedef struct
{
  // preencher quando necessário
} mutex_t ;

// estrutura que define uma barreira
typedef struct
{
  // preencher quando necessário
} barrier_t ;

// estrutura que define uma fila de mensagens
typedef struct
{
  // preencher quando necessário
} mqueue_t ;

#endif

