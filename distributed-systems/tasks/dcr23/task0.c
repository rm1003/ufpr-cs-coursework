// Author: Davi Campos Ribeiro
// Last Modified: 20/04/26
// Desc: Simulation of N process with independent time

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include "smpl.h"

#define MAX_RUNTIME 120
#define THREAD_NUM 1
#define PROGRAM_NAME "Simulation of N process with independent time"

enum states_t {
  TEST,
  FAULT,
  RECOVERY
};

struct process{
  int id;
};

struct simulation{
  struct process *process;
  long int proc_count;
  int max_runtime;          // max number of iterations of main loop
  int token;                // current proc 
  int event;                // current event
};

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
    simulation->process[i].id = facility(fa_name, 1);
  }

  return 0;
}

int handle_event(struct simulation *simulation) {
  switch (simulation->event) {
      case TEST:
        if (status(simulation->process[simulation->token].id) != 0) break;
        printf("process %d is testing at %4.1f\n", simulation->token, time());
        schedule(TEST, 30, simulation->token);
        break;
      case FAULT:
        request(simulation->process[simulation->token].id, simulation->token, 0);
        printf("process %d failed at %4.1f\n", simulation->token, time());
        break;
      case RECOVERY:
        release(simulation->process[simulation->token].id, simulation->token);
        printf("process %d recovered at %4.1f\n", simulation->token, time());
        schedule(TEST, 1, simulation->token);
        break;
      default:
        printf("process %d has encountered a unexpected event at %4.1f\n", simulation->token, time());
        break;
    }

  return 0;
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


  // Schedule testing on the moment 30 for every process
  for (int i = 0; i < simulation.proc_count; i++) schedule(TEST, 30, i);

  // Schedule a failure and recovery for process 1
  schedule(FAULT, 31, 1);
  schedule(RECOVERY, 61, 1);

  cause(&simulation.event, &simulation.token);

  for (;time() <= simulation.max_runtime; cause(&simulation.event, &simulation.token))
    handle_event(&simulation);
  free(simulation.process);

  return EXIT_SUCCESS;
}

