// Author: Davi Campos Ribeiro
// Last Modified: 22/04/26
// Desc: Simulation of N process that test until it finds the next correct in the ring 

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include "smpl.h"

#define MAX_RUNTIME 120
#define THREAD_NUM 1
#define PROGRAM_NAME "Simulation of N process with independent time"

#define CURRENT_PROC(sim) &sim->process[sim->token]
#define NEXT_PROC(sim, p) &sim->process[(p->id + 1) % sim->proc_count]  

enum states_t {
  TEST,
  FAULT,
  RECOVERY
};

struct process{
  int id;
  int fa_id;
};

struct simulation{
  struct process *process;
  long int proc_count;
  int max_runtime;          // max number of iterations of main loop
  int token;                // current proc 
  int event;                // current event
};

/* task ---------------------------------------------------------------------*/

int setup_simulation(struct simulation *simulation) {
  int err;

  // setup smp
  smpl(0, PROGRAM_NAME);
  reset();
  stream(THREAD_NUM);

  // setup simulation struct
  simulation->max_runtime = MAX_RUNTIME;

  err = init_process(simulation);
  if (err) {
    perror("Failed to initialize the process");
    return err;
  }

  return 0;
}

int init_process(struct simulation *simulation) {
  char fa_name[32];
  errno = 0;

  simulation->process = calloc(simulation->proc_count, sizeof *simulation->process);
  if (!simulation->process) {
    perror("Failed to allocate process structures");
    return errno; 
  }

  for (int i = 0; i < simulation->proc_count; i++) {
    sprintf(fa_name, "%d", i);
    simulation->process[i].id = i;
    simulation->process[i].fa_id = facility(fa_name, 1);
  }

  return 0;
}


int handle_event(struct simulation *sim) {
  struct process *current = CURRENT_PROC(sim);
  struct process *next = NEXT_PROC(sim, current);
  switch (sim->event) {
      case TEST:
        if (status(current->fa_id)) break;

        for (;;next = NEXT_PROC(sim, next)) {
          if  (current == next) {
            printf("process %d tested all process as crashed at %4.1f\n", current->id, next->id, time());
            break;
          }

          if (status(next->fa_id)) {
            printf("process %d tested  %d as crashed at %4.1f\n", current->id, next->id, time());
          } else {
            printf("process %d tested  %d as correct at %4.1f\n", current->id, next->id, time());
            break;
          }
        }
        schedule(TEST, 30, current->id);
        break;
      case FAULT:
        request(current->fa_id, current->id, 0);
        printf("process %d failed at %4.1f\n", current->id, time());
        break;
      case RECOVERY:
        release(current->fa_id, current->id);
        printf("process %d recovered at %4.1f\n", current->id, time());
        schedule(TEST, 1, current->id);
        break;
      default:
        printf("process %d has encountered a unexpected event at %4.1f\n", current->id, time());
        break;
    }

  return 0;
}

void schedule_events(struct simulation *simulation) {
  // Schedule testing on the moment 30 for every process
  for (int i = 0; i < simulation->proc_count; i++) schedule(TEST, 30, i);

  // Schedule a failure and recovery for process 1
  schedule(FAULT, 31, 1);
  schedule(FAULT, 31, 2);
  schedule(RECOVERY, 61, 1);
 
}

void run_simulation(struct simulation *simulation) {
  cause(&simulation->event, &simulation->token);
  for (;time() <= simulation->max_runtime; cause(&simulation->event, &simulation->token))
    handle_event(simulation);
}


int main(int argc, char **argv) {
  static struct simulation simulation;
  int err;

  errno = 0;
  if (argc != 2) {
    printf("Usage: tempo <number of process>\n");
    return EXIT_FAILURE;    
  }

  simulation.proc_count = strtol(argv[1], NULL, 10);
  if ((errno == ERANGE) || (simulation.proc_count <= 0)) {
    errno = ERANGE; //set for negative case
    perror("Invalid number of process given");
    return EXIT_FAILURE;    
  }

  err = setup_simulation(&simulation);
  if (err) {
    perror("Failed to setup simulation");
    return EXIT_FAILURE;
  }
  
  schedule_events(&simulation);
 
  run_simulation(&simulation);

  free(simulation.process);

  return EXIT_SUCCESS;
}

