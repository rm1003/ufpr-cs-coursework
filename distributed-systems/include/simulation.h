/*
===============================================================================
file: simulation.h
author: davi campos ribeiro e ruibin mei
last modified: 31/05/2026
description: simulation definitions 
===============================================================================
*/

#ifndef SIMULATION_H
#define SIMULATION_H

#include <sys/queue.h>

/* constants ----------------------------------------------------------------*/

#define MAX_RUNTIME 120
#define THREAD_NUM 1
#define PROGRAM_NAME "distributed leader election in a ring"

/* macros -------------------------------------------------------------------*/

#define CURRENT_PROC(sim) &sim->processes[sim->token]
#define NEXT_PROC(sim, p) &sim->processes[(p->id + 1) % sim->proc_count]  
#define PREV_PROC(sim, p) &sim->processes[(p->id + sim->proc_count - 1) % sim->proc_count]  

/* enums --------------------------------------------------------------------*/

// werent used on leader election as of 28/05
enum states_t {
  UNKNOWN = -1,
  CORRECT, 
  CRASHED
};

// algorithms available
enum election_t {
  CHANG_ROBERTS,
  RANDOMIZED,
  ELECTION_ALGO_MAX
};

// modes for the selection of candidates
enum mode_t{
  ALL,    // all processes are candidates
  RANDOM, // random process are candidates
  SINGLE, // a single random process is candidate
  NONE,   // no candidates
  MODE_MAX
};


/* structs --------------------------------------------------------------------*/

struct message {
  int src;
  int msg;
  LIST_ENTRY(message) entries;
};

LIST_HEAD(msg_queue, message);

struct process{
  int id;
  int fa_id;                  // facility id
  enum states_t *states;

  int msg_sent;               // numbers of messages sent
  int msg_recv;               // numbers of messages received

  int *bits;                  // tracks the other process' bits

  struct msg_queue out_queue; // keeping messages to send 
  struct msg_queue in_queue;  // messages to be received

  int current_round;
  int received_count;         // bits received in the round
  int bit;
  int candidate;
};

struct simulation; // forward declaration for function pointer 
struct simulation{
  enum election_t algo;     // algorithm to run
  enum mode_t mode;         // mode to choose candidates 
  long int seed;                 // seed used on srand 
  int *initial_candidates;  // used for logging the initial candidates at the
                            // final report
                            
  struct process *processes;
  long int proc_count;
  int max_runtime;          // max number of iterations of main loop
  int token;                // current proc 
  int event;                // current event
  
  int election_start;
  int election_end;
  int msg_count;
  
  void (*log)(struct simulation *, struct message *m); // algo defines behavior
  void (*deliver)(struct simulation *, int, int); // algo defines behavior  
};


int setup_simulation(struct simulation *simulation); 

void finish_simulation(struct simulation *simulation);

#endif
