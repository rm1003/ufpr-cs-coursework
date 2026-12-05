#include "ppos_data.h"

// Variaveis globais
int tid = 0;
int ec = 0;
unsigned int waiting_tasks = 0;
unsigned int system_clock = 0;
ucontext_t ContextMain;
task_t mainTask, dispatcherTask;
task_t *tasks, *suspend_tasks, *sleeping_tasks;
task_t *currentTask;

// Variaveis do timer e sinais
static struct itimerval timer;
static struct sigaction saction;
//int actual_ticks = 0;

// Functions
// ============================================================================================
void ppos_init ();
int task_init (task_t *task, void (*start_routine)(void *),  void *arg);
int task_switch (task_t *task);
void task_exit (int exit_code);
int task_id ();
void task_yield ();
task_t *scheduler();
void dispatcher ();
void task_setprio (task_t *task, int prio);
int task_getprio (task_t *task);
void timer_handler ();
void timer_setup ();
unsigned int systime ();
int task_wait (task_t *task);
void task_suspend (task_t **queue);
void task_awake (task_t *task, task_t **queue);
void wakeUpTask (int id);
int queue_search(queue_t *queue, queue_t *elem);
void task_sleep(int t);
void check_sleeping_tasks();
// ============================================================================================

// ============================================================================================
// ppos_init
// ============================================================================================
// Esta função inicializa as estruturas internas do SO
void ppos_init ()
{
    /* Desativa o buffer da saída padrão */
    setvbuf (stdout, 0, _IONBF, 0);

    mainTask.id = tid++;
    //mainTask.context = ContextMain;
    mainTask.status = RUNNING;
    mainTask.prev = NULL;
    mainTask.next = NULL;
    mainTask.base_prio = MAX_PRIO_USER;
    mainTask.prio = MAX_PRIO_USER;
    mainTask.task_type = USER_MODE;
    mainTask.exec_time = 0;
    mainTask.cpu_time = systime();
    mainTask.activations = 0;
    mainTask.exit_code = ec++;
    mainTask.waiting = -1;
    mainTask.sleeping_time = 0;
    getcontext(&mainTask.context);


    // Atribuindo tarefa principal
    currentTask = &mainTask;

    queue_append((queue_t**) &tasks, (queue_t*) &mainTask);

    timer_setup();

    task_init(&dispatcherTask, dispatcher, NULL);

    return;
}


// ============================================================================================
// task_init
// ============================================================================================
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
    // Context init
    task->context.uc_stack.ss_sp = stack;
    task->context.uc_stack.ss_size = STACKSIZE;
    task->context.uc_stack.ss_flags = 0;
    task->context.uc_link = 0;

    // Valgrind register
    task->vg_id = VALGRIND_STACK_REGISTER(stack, stack + STACKSIZE);

    // Task struct init
    task->id = tid++;
    task->status = READY;
    task->prev = NULL;
    task->next = NULL;
    task->base_prio = DEFAULT_PRIO;
    task->prio = DEFAULT_PRIO;
    task->quantum = QUANTUM_TICKS;

    if (task == &dispatcherTask) task->task_type = KERNEL_MODE;
    else task->task_type = USER_MODE;

    // Timers
    task->exec_time = systime();
    task->cpu_time = 0;
    task->activations = 0;

    task->exit_code = ec++;
    task->waiting = -1;
    task->sleeping_time = 0;

    makecontext(&task->context, (void*)(*start_routine), 1, arg);

    queue_append((queue_t**) &tasks, (queue_t*) task);

    return task->id;
}


// ============================================================================================
// task_switch
// ============================================================================================
int task_switch (task_t *task)
{
    task_t *oldTask = currentTask; // Salva a tarefa anterior
    currentTask = task; // Salva a tarefa atual
    currentTask->status = RUNNING;
    currentTask->quantum = QUANTUM_TICKS;
    currentTask->activations++;
    swapcontext(&oldTask->context, &currentTask->context);
    return 0;
}


// ============================================================================================
// task_exit
// ============================================================================================
void task_exit (int exit_code)
{   
    // tempo de execucao
    unsigned int end_time = system_clock - currentTask->exec_time;
    printf("Task %d exit: execution time %u ms, processor time %u ms, %u activations\n",
            currentTask->id, end_time, currentTask->cpu_time, currentTask->activations);
    if (currentTask->id == dispatcherTask.id) {
        VALGRIND_STACK_DEREGISTER(dispatcherTask.vg_id);
        exit(exit_code);
    }

    wakeUpTask(currentTask->id);

    if (currentTask && currentTask->id != dispatcherTask.id) {
        currentTask->status = FINISHED;
        //queue_remove((queue_t**) &tasks, (queue_t*) currentTask);
    }

    task_switch(&dispatcherTask);
    return;
}


// ============================================================================================
// task_id
// ============================================================================================
int task_id ()
{
    return currentTask->id;
}


// ============================================================================================
// task_yield
// ============================================================================================
void task_yield ()
{
    currentTask->status = READY;
    task_switch(&dispatcherTask);
    return;
}


// ============================================================================================
// scheduler
// ============================================================================================
task_t *scheduler()
{   
    task_t *highPrio, *nextTask;

    if (!tasks) return NULL;

    highPrio = tasks;
    nextTask = tasks->next;

    while (nextTask != tasks) {
        if (min(nextTask->prio, highPrio->prio)) {
            highPrio = nextTask;
        }
        nextTask = nextTask->next;
    }

    nextTask = tasks;
    do {
        // Envelhece a tarefa 
        if (max(nextTask->prio, (-20))) {
            nextTask->prio += TASK_AGING;
        }
        nextTask = nextTask->next;
    } while (nextTask->id != tasks->id);

    highPrio->prio = highPrio->base_prio;

    return highPrio;
}


// ============================================================================================
// dispatcher
// ============================================================================================
void dispatcher ()
{
    task_t *next;

    if (queue_search((queue_t*) tasks, (queue_t*) &dispatcherTask)) {
        queue_remove((queue_t**) &tasks, (queue_t*) &dispatcherTask);
    }
    while (tasks || sleeping_tasks || suspend_tasks) {
        check_sleeping_tasks();
        if (tasks)  {
            next = scheduler();
            if (!next) {
                perror("Erro na scheduler.");
                return;
            }

            dispatcherTask.status = SUSPENDED;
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
                    if (next->context.uc_stack.ss_sp) {
                        free(next->context.uc_stack.ss_sp);
                        next->context.uc_stack.ss_sp = NULL;
                    }
                    break;
            }
        }
    }
    task_exit(0);
}


// ============================================================================================
// task_setprio
// ============================================================================================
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


// ============================================================================================
// task_getprio
// ============================================================================================
int task_getprio (task_t *task)
{
    if (!task) return currentTask->base_prio;
    return task->base_prio;
}


// ============================================================================================
// timer_handler
// ============================================================================================
// Chamado a cada 1ms
// Funcao para incrementar o contador e quando atingir o maximo
// faz a preempcao chamando task_yield;
void timer_handler ()
{   
    system_clock++;
    currentTask->cpu_time++;
    if ((currentTask) && (currentTask->status == RUNNING) && (currentTask->task_type != KERNEL_MODE)) {
        currentTask->quantum--;
        if (currentTask->quantum == 0) {
            currentTask->status = READY;
            task_switch(&dispatcherTask);
        }
    }
    return;
}


// ============================================================================================
// timer_setup
// ============================================================================================
// Configuracao do temporizador usando setitimer()
// Gera sinal SIGALRM a cada 1ms
void timer_setup ()
{
    saction.sa_handler = timer_handler; // Funcao para tratamento de sinais recebidos
    sigemptyset(&saction.sa_mask); // Inicializa a mascara dde sinais bloqueados
    saction.sa_flags = 0; // Flag modo padrao
    // Registra a configuracao com o kernel
    if (sigaction(SIGALRM, &saction, NULL) < 0) {
        perror("Erro em sigaction");
        exit(1);
    }

    timer.it_value.tv_usec = ITTIMER;      // primeiro disparo, em micro-segundos
    timer.it_value.tv_sec = 0;          // primeiro disparo, em segundos
    timer.it_interval.tv_usec = ITTIMER;   // disparos subsequentes, em micro-segundos
    timer.it_interval.tv_sec = 0;       // disparos subsequentes, em segundos
    // Configura o timer real
    if (setitimer(ITIMER_REAL, &timer, NULL) < 0) {
        perror("Erro em setitimer");
        exit(1);
    }

    return;
}


// ============================================================================================
// systime
// ============================================================================================
unsigned int systime () 
{
    return system_clock;
}


// ============================================================================================
// task_wait
// ============================================================================================
int task_wait (task_t *task)
{   
    if (!task) return -1;
    if (task->status == FINISHED) return task->exit_code;

    currentTask->waiting = task->id;
    task_suspend(&suspend_tasks);

    return task->exit_code;
}


// ============================================================================================
// task_suspend
// ============================================================================================
void task_suspend (task_t **queue)
{   
    if (!queue) return;

    if (queue_search((queue_t*) tasks, (queue_t*) currentTask)) {
        queue_remove((queue_t**) &tasks, (queue_t*) currentTask);
    }

    currentTask->status = SUSPENDED;
    waiting_tasks++;

    queue_append((queue_t**) queue, (queue_t*) currentTask);

    task_switch(&dispatcherTask);
    return;
}


// ============================================================================================
// task_awake
// ============================================================================================
void task_awake (task_t *task, task_t **queue)
{
    if (!task) return;

    if (queue && *queue && queue_search((queue_t*) *queue, (queue_t*) task)) {
        queue_remove((queue_t**) queue, (queue_t*) task);
    }

    task->status = READY;
    queue_append((queue_t**) &tasks, (queue_t*) task);
    return;
}


// ============================================================================================
// wakeUpTask
// ============================================================================================
void wakeUpTask (int id)
{
    if (!suspend_tasks) return;
    int n = waiting_tasks;

    task_t *aux = suspend_tasks;
    task_t *next;

    while (n--) {
        next = aux->next;
        if (aux->waiting == id) {
            aux->waiting = -1;
            task_awake(aux, &suspend_tasks);
            waiting_tasks--;
        }
        aux = next;
    }
    return;
}


// ============================================================================================
// queue_search
// ============================================================================================
int queue_search(queue_t *queue, queue_t *elem)
{
    if (!queue || !elem) return 0;

    queue_t *aux = queue;
    do {
        if (aux == elem)
            return 1;
        aux = aux->next;
    } while (aux && aux != queue);

    return 0;
}



// ============================================================================================
// task_sleep
// ============================================================================================
void task_sleep(int t)
{
    if (t <= 0) return;

    // Desabilita para evitar condicoes de corrida
    sigset_t set;
    sigemptyset(&set);
    sigaddset(&set, SIGALRM);
    sigprocmask(SIG_BLOCK, &set, NULL);

    currentTask->sleeping_time = systime() + t;

    task_suspend(&sleeping_tasks);

    // Reabilita
    sigprocmask(SIG_UNBLOCK, &set, NULL);
}


// ============================================================================================
// check_sleeping_tasks
// ============================================================================================
void check_sleeping_tasks()
{
    if (!sleeping_tasks) return;

    sigset_t set;
    sigemptyset(&set);
    sigaddset(&set, SIGALRM);
    sigprocmask(SIG_BLOCK, &set, NULL);  // desabilita 

    int n = queue_size((queue_t*)sleeping_tasks);
    task_t *task = sleeping_tasks;
    task_t *next;

    for (int i = 0; i < n; i++)
    {
        next = task->next;
        if (task->sleeping_time <= systime()) {
            task_awake(task, &sleeping_tasks);
        }
        task = next;
    }

    sigprocmask(SIG_UNBLOCK, &set, NULL);  // reabilita
}
