// PingPongOS - PingPong Operating System
// Prof. Carlos A. Maziero, DINF UFPR
// Versão 1.5 -- Março de 2023

// Estruturas de dados internas do sistema operacional

#ifndef __PPOS_DATA__
#define __PPOS_DATA__

// Especifica qual versão do padrão POSIX
#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <valgrind/valgrind.h>
#include <signal.h>
#include <sys/time.h>
#include <ucontext.h> // biblioteca POSIX de trocas de contexto

#include "queue.h"

// DEFINES
// ======================================================

// Pilha
// ------------------------------------------------------
#define STACKSIZE 64 * 1024 /* tamanho de pilha das threads */
// ------------------------------------------------------

// QUANTUM
// ------------------------------------------------------
#define QUANTUM_TICKS 20
#define ITTIMER 1000
// ------------------------------------------------------

// Prioridades das tarefas
// ------------------------------------------------------
#define TASK_AGING -1
#define DEFAULT_PRIO 0
#define MAX_PRIO_USER -20
#define MIN_PRIO_USER 20
#define MAX_PRIO_KERNEL 99
// ------------------------------------------------------

// Helper defines
#define max(a, b) ((a > b) ? 1 : 0)
#define min(a, b) ((a < b) ? 1 : 0)

// ======================================================

// ENUM
// ======================================================
// Status
// ------------------------------------------------------
enum status_das_tarefas
{
    READY = 1,
    RUNNING = 2,
    SUSPENDED = 3,
    FINISHED = 4
};
// ------------------------------------------------------

// Type
// ------------------------------------------------------
enum task_mode
{
    USER_MODE,
    KERNEL_MODE
};
// ------------------------------------------------------
// ======================================================

// Estrutura que define um Task Control Block (TCB)
typedef struct task_t
{
    struct task_t *prev, *next;     // ponteiros para usar em filas
    ucontext_t context;             // contexto armazenado da tarefa
    enum status_das_tarefas status; // pronta, rodando, suspensa, terminada...
    enum task_mode task_type;       // tipo de tarefa: user/kernel
    int id;                         // identificador da tarefa
    int vg_id;                      // ID da pilha da tarefa no Valgrind
    int base_prio;                  // prioridade estatica
    int prio;                       // prioridade dinamica
    int quantum;                    // QUANTUM
    int waiting;                    // esperando a tarefa terminar
    unsigned int exec_time;         // tempo de execucao total
    unsigned int cpu_time;          // tempo de execucao do processador
    unsigned int activations;       // quantidade de ativacoes
    unsigned int exit_code;         // codigo de saida
    unsigned int sleeping_time;     // tempo adormecido
} task_t;

// estrutura que define um semáforo
typedef struct
{
    // preencher quando necessário
} semaphore_t;

// estrutura que define um mutex
typedef struct
{
    // preencher quando necessário
} mutex_t;

// estrutura que define uma barreira
typedef struct
{
    // preencher quando necessário
} barrier_t;

// estrutura que define uma fila de mensagens
typedef struct
{
    // preencher quando necessário
} mqueue_t;

#endif
