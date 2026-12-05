#include "ppos_data.h"

int tid = 0;
ucontext_t ContextMain;
task_t mainTask, dispatcherTask;
task_t *tasks;
task_t *currentTask;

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
    mainTask.status = RUNNING;
    mainTask.prev = &mainTask;
    mainTask.next = &mainTask;
    mainTask.base_prio = 99;
    mainTask.prio = 0;

    // Atribuindo tarefa principal para a fila de tarefas
    currentTask = &mainTask;

    task_init(&dispatcherTask, dispatcher, NULL);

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
    task->status = READY;
    task->prev = NULL;
    task->next = NULL;

    task->base_prio = 0;
    task->prio = 0;

    makecontext(&task->context, (void*)(*start_routine), 1, arg);

    queue_append((queue_t**) &tasks, (queue_t*) task);

    return task->id;
}

int task_switch (task_t *task)
{
    task_t *oldTask = currentTask; // Salva a tarefa anterior
    currentTask = task; // Salva a tarefa atual 

    swapcontext(&oldTask->context, &currentTask->context);
    return 0;
}

void task_exit (int exit_code)
{
    if (currentTask->id == dispatcherTask.id) {
        //free(dispatcherTask->context.uc_stack.ss_sp);
        VALGRIND_STACK_DEREGISTER(dispatcherTask.vg_id);
        exit(exit_code);
    }

    if (currentTask && currentTask->id != dispatcherTask.id) {
        currentTask->status = FINISHED;
    }
    task_switch(&dispatcherTask);
    return;
}

int task_id ()
{
    return currentTask->id;
}

void task_yield ()
{
    currentTask->status = READY;
    task_switch(&dispatcherTask);
    return;
}

task_t *scheduler()
{   
    task_t *highPrio, *nextTask;

    if (!tasks) return NULL;

    highPrio = tasks;
    nextTask = tasks;

    // Definindo a prioridade da tarefa anterior para prioridade inicial dele
    // + 1 para evitar o envelhecimento detro do loop
    tasks->prev->prio = tasks->prev->base_prio + 1;

    do {

        // Envelhece a tarefa 
        if (nextTask->prio > (-20)) {
            nextTask->prio += TASK_AGING;
        }

        // Procurando qual tem maior prioridade
        if (nextTask->prio <= highPrio->prio) {
            highPrio = nextTask;
        }
        
        nextTask = nextTask->next;
    } while (nextTask->id != tasks->id);


    highPrio->status = RUNNING;
    return highPrio;
}

void dispatcher ()
{
    task_t *next;

    queue_remove((queue_t**) &tasks, (queue_t*) &dispatcherTask);
    while (tasks) {
        next = scheduler();
        if (!next) {
            perror("Erro na scheduler.");
            return;
        }

        queue_remove((queue_t**) &tasks, (queue_t*) next);
        task_switch(next);

        switch (next->status) {
            case READY:
                queue_append((queue_t**) &tasks, (queue_t*) next);
                break;
            case RUNNING:
                break;
            case SUSPENDED:
                break;
            case FINISHED:
                free(next->context.uc_stack.ss_sp);
                VALGRIND_STACK_DEREGISTER(next->vg_id);
                break;
        }
    }
    task_exit(0);
}

void task_setprio (task_t *task, int prio) 
{
    if (prio > 20 || prio < (-20)) {
        perror("'prioridade' intervalo entre -20 a 20.");
        return;
    }
    if (task == NULL) return;
    task->base_prio = prio;
    task->prio = prio;
    return;
}

int task_getprio (task_t *task) {
    if (!task) return currentTask->base_prio;
    return task->base_prio;
}