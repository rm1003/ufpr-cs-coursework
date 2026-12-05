#include "ppos_data.h"

int tid = 0;
ucontext_t ContextMain;
task_t mainTask;
task_t *tasks;
task_t *currentTask, *dispatcherTask;

task_t *scheduler();
void dispatcher ();
int task_init (task_t *task, void (*start_routine)(void *),  void *arg);

// Esta função inicializa as estruturas internas do SO
void ppos_init ()
{
    /* Desativa o buffer da saída padrão */
    setvbuf (stdout, 0, _IONBF, 0);

    mainTask.id = tid++;
    mainTask.context = ContextMain;
    mainTask.status = RODANDO;
    mainTask.prev = NULL;
    mainTask.next = NULL;

    // Atribuindo tarefa principal para a fila de tarefas
    currentTask = &mainTask;

    #ifdef DEBUG
    //printf("%p\n", currentTask);
    #endif

    dispatcherTask = malloc(sizeof(task_t));
    if (!dispatcherTask) {
        perror("Erro ao alocar dispatcherTask");
        exit(1);
    }
    task_init(dispatcherTask, dispatcher, NULL);

    return;
}

int task_init (task_t *task, void (*start_routine)(void *),  void *arg)
{   
    char *stack;
    // Inicializando as tarefas
    getcontext(&task->context);

    stack = malloc(STACKSIZE);
    if (!stack) {
      perror ("Erro na criação da pilha: \n");
      return -1;
    }
    
    task->context.uc_stack.ss_sp = stack;
    task->context.uc_stack.ss_size = STACKSIZE;
    task->context.uc_stack.ss_flags = 0;
    task->context.uc_link = 0;

    task->vg_id = VALGRIND_STACK_REGISTER(stack, stack + STACKSIZE);

    task->id = tid++;
    task->status = PRONTA;
    task->prev = NULL;
    task->next = NULL;

    makecontext(&task->context, (void*)(*start_routine), 1, arg);

    queue_append((queue_t**) &tasks, (queue_t*) task);

    return task->id;
}

int task_switch (task_t *task)
{
    task_t *oldTask = currentTask; // Salva a tarefa anterior
    currentTask = task; // Salva a tarefa atual 

    #ifdef DEBUG
    //printf("Switching from %d to %d\n", oldTask->id, task->id);
    #endif

    swapcontext(&oldTask->context, &currentTask->context);
    return 0;
}

void task_exit (int exit_code)
{
    if (currentTask->id == dispatcherTask->id) {
        if (dispatcherTask) {
            //free(dispatcherTask->context.uc_stack.ss_sp);
            VALGRIND_STACK_DEREGISTER(dispatcherTask->vg_id);
            free(dispatcherTask);
        }
        exit(exit_code);
    }

    #ifdef DEBUG
    //printf("-%d-%d-\n", currentTask->id, mainTask->id);
    #endif
    if (currentTask && currentTask->id != mainTask.id && currentTask->id != dispatcherTask->id) {
        queue_remove((queue_t**) &tasks, (queue_t*) currentTask);
        currentTask->status = TERMINADA;
    }
    task_switch(dispatcherTask);
    return;
}

int task_id ()
{
    return currentTask->id;
}

void task_yield ()
{
    queue_remove((queue_t**) &tasks, (queue_t*) currentTask);
    currentTask->status = PRONTA;
    queue_append((queue_t**) &tasks, (queue_t*) currentTask);
    task_switch(dispatcherTask);
    return;
}

task_t *scheduler()
{
    return tasks;
}

void dispatcher ()
{
    task_t *next;
    queue_remove((queue_t**) &tasks, (queue_t*) dispatcherTask);
    while (queue_size((queue_t*) tasks) > 0) {
        next = scheduler();
        if (next != NULL) {
            task_switch(next);
        }
        switch (next->status) {
            case PRONTA:
                break;
            case RODANDO:
                break;
            case SUSPENSA:
                break;
            case TERMINADA:
                free(next->context.uc_stack.ss_sp);
                VALGRIND_STACK_DEREGISTER(next->vg_id);
                break;
        }
    }
    task_exit(0);
}