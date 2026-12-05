#include "ppos_data.h"

int tid = 0;
task_t *currentTasks, *mainTask, *oldTask;

// Esta função inicializa as estruturas internas do SO
void ppos_init ()
{
    /* Desativa o buffer da saída padrão */
    setvbuf (stdout, 0, _IONBF, 0);

    // Inicializacao da tarefa principal
    mainTask = malloc(sizeof(task_t));
    if (!mainTask) {
        perror("Erro ao alocar memória para task");
        return;
    }

    mainTask->id = tid++;
    getcontext(&mainTask->context);
    mainTask->status = RODANDO;
    mainTask->prev = NULL;
    mainTask->next = NULL;

    // Atribuindo tarefa principal para a fila de tarefas
    currentTasks = mainTask;

    return;
}

int task_init (task_t *task, void (*start_routine)(void *),  void *arg)
{   
    char *stack;
    // Inicializando as tarefas
    getcontext(&task->context);

    stack = malloc(STACKSIZE);
    if (stack) {
        task->context.uc_stack.ss_sp = stack;
        task->context.uc_stack.ss_size = STACKSIZE;
        task->context.uc_stack.ss_flags = 0;
        task->context.uc_link = 0;
    } else {
      perror ("Erro na criação da pilha: \n");
      return -1;
    }

    task->id = tid++;
    task->status = PRONTA;
    task->prev = NULL;
    task->next = NULL;

    makecontext(&task->context, (void*)(*start_routine), 1, arg);

    return task->id;
}

int task_switch (task_t *task)
{
    oldTask = currentTasks; // Salva a tarefa anterior
    currentTasks = task; // Salva a tarefa atual 

    oldTask->status = SUSPENSA; // Tarefa antiga esta suspensa
    currentTasks->status = RODANDO; // Tarefa atual esta rodando

    swapcontext(&oldTask->context, &currentTasks->context);
    return 0;
}

void task_exit (int exit_code)
{
    // Swap para que a tarefa atual seja a main
    task_t *killedTask = currentTasks; // Recebe a tarefa atual
    currentTasks = mainTask; // Tarefa atual recebe a tarefa main
    currentTasks->status = RODANDO; // Tarefa main esta rodando

    swapcontext(&killedTask->context, &currentTasks->context);

    return;
}

int task_id ()
{
    return currentTasks->id;
}