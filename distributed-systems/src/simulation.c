/*
===============================================================================
file: simulation.c
author: davi campos ribeiro e ruibin mei
last modified: 31/05/2026
description: initialization of structures & smpl for the simulation 
===============================================================================
*/

#include <sys/queue.h>
#include "common.h"
#include "simulation.h"

static int init_process(struct simulation *simulation, int i) {
  struct process *p;
  char fa_name[32];
  p = &simulation->processes[i];

  sprintf(fa_name, "%d", i);
  p->id = i;
  p->fa_id = facility(fa_name, 1);

  p->states = calloc(simulation->proc_count, sizeof *p->states);
  if (!p->states) {
    perror("Failed to allocate state vector");
    return errno;
  }

  p->bits = calloc(simulation->proc_count, sizeof *p->bits);
  if (!p->bits) {
    perror("Failed to allocate bits vector");
    return errno;
  }

  for (int j = 0; j < simulation->proc_count; j++) p->states[j] = UNKNOWN;
  p->states[p->id] = CORRECT;

  for (int j = 0; j < simulation->proc_count; j++) p->bits[j] = -1;

  LIST_INIT(&p->out_queue);
  LIST_INIT(&p->in_queue);

  p->candidate = -1;
  p->msg_sent = 0;
  p->msg_recv = 0;

  p->current_round = 0;
  p->received_count = 0;
  p->bit = -1;

  return 0;
}

// free the processes with id <= i and the process vector
static void free_processes(struct simulation *simulation, int i) {
  for (; i >= 0; i--) {
    free(simulation->processes[i].states);
    free(simulation->processes[i].bits);
  }
  free(simulation->processes);
}

static int init_processes(struct simulation *simulation) {
  int i;
  errno = 0;

  simulation->processes = calloc(simulation->proc_count, sizeof *simulation->processes);
  if (!simulation->processes) {
    perror("Failed to allocate process structures");
    return errno; 
  }

  // initialize each procress structure
  for (i = 0; i < simulation->proc_count; i++) if (init_process(simulation, i)) break;  

  // free in case it didnt initialize all processes 
  if (i < simulation->proc_count) free_processes(simulation, i);   

  return errno;
}

int setup_simulation(struct simulation *simulation) {
  int err;

  // setup smp
  smpl(0, PROGRAM_NAME);
  reset();
  stream(THREAD_NUM);

  // setup simulation struct
  simulation->max_runtime = MAX_RUNTIME;

  simulation->msg_count = 0;
  if (!simulation->seed)
    simulation->seed = 100;

  err = init_processes(simulation);
  if (err) {
    perror("Failed to initialize the process");
    return err;
  }

  simulation->initial_candidates = calloc(simulation->proc_count, sizeof *simulation->initial_candidates);
  if (!simulation->initial_candidates) {
    perror("Failed to alloc initial candidates vector");
    return errno;
  }

  return 0;
}

void finish_simulation(struct simulation *simulation) {
  free_processes(simulation, simulation->proc_count - 1);
  free(simulation->initial_candidates);
  return;
}
