/*
===============================================================================
file: randomized.c
author: davi campos ribeiro e ruibin mei
last modified: 31/05/2026
description: implementation of randomized leader election
===============================================================================
*/

#include "common.h"
#include "election.h"
#include "event.h"
#include "msg_queue.h"

void print_bits(int *bits, int n) {
  printf("[");
  for (int i = 0; i < n; i++) {
    printf("%3d", bits[i]);
  }
  printf("  ]\n");
}

static void randomized_log(struct simulation *s, struct message *m) {
    struct process *current = CURRENT_PROC(s);
    struct process *next = NEXT_PROC(s, current);

    if (current->id == m->src) 
      ROUND_LOG("process %d sent his bit=%d to process %d\n", current->current_round, m->src, m->src, next->id);
    else 
      ROUND_LOG("process %d forwarded  process %d  bit=%d to process %d\n",
         current->current_round, current->id, m->src, m->msg, next->id);
}

int round_complete(struct simulation *s) {
  struct process *current = CURRENT_PROC(s);
  for (int i = 0; i < s->proc_count; i++)
    if (current->bits[i] == -1)
      return 0;
  return 1;
}

void recv_bit(struct simulation *s, int id, int msg) {
  struct process *current = CURRENT_PROC(s);
  struct process *next = NEXT_PROC(s, current);

  // shouldnt happen because theres no faults (but computers are funny so u
  // never know)
  if (current->bits[id] != -1) {
    ROUND_LOG("process %d received new bit=%d from %d before the round finished",
       current->current_round, current->id, msg, id);
    printf("previously received bit=%d from him\n", current->bits[id]);
    return; // ignore msg if received
  }

  current->bits[id] = msg;
  current->received_count++;
  
  ROUND_LOG("process %d received bit %d from %d (bits received = %d/%ld) ", 
      current->current_round, current->id, msg,
      id, current->received_count, s->proc_count);
  print_bits(current->bits, s->proc_count);

  // forward message in case the current process wasnt the one who sent it
  if (id != current->id) {
    enqueue_msg(&current->out_queue, id, msg);
    schedule(SEND, 1, next->id);
  }

  // finish round
  int ones = 0;
  if (round_complete(s)) {
    int leader_id = -1;
    for (int i = 0; i < s->proc_count; i++) {
      if (current->bits[i] == 1) {
        ones++;
        leader_id = i;
      }
    }

    ROUND_LOG("process %d finished the round\n", 
      current->current_round, current->id, ones);

    if (ones == 1) {
      ROUND_LOG("=== process %d elected %d as the leader ===\n", current->current_round, current->id, leader_id);
      // for logs
      for(int i = 0; i < s->proc_count; i++) {
        s->processes[i].candidate = leader_id;
      }
      s->election_end = time();
      return;
    }

    // if no leader update and reset some stuff
    current->current_round++;
    current->received_count = 0;

    ROUND_LOG("process %d still has %d processes on the run\n", current->current_round, current->id, ones);

    for (int i = 0; i < s->proc_count; i++) current->bits[i] = -1;  
    if (current->bit == 1) {
      current->bit = rand() % 2;
    } else if (ones == 0) {
      ROUND_LOG("process %d has no candidates in this round!!\n", current->current_round, current->id);
      s->election_end= time();
      return;
    }

      ROUND_LOG("process %d has bit=%d \n", current->current_round, current->id, current->bit);

    // send new bit
    enqueue_msg(&current->out_queue, current->id, current->bit);
    schedule(SEND, 1, next->id);
  }
}

void randomized_election(struct simulation *s) {
  int cnt = 0;

  for (int i = 0; i < s->proc_count; i++) cnt += s->initial_candidates[i];

  if (cnt) {
    s->deliver = recv_bit;
    s->log = randomized_log;
    s->election_start = time();
    // select_candidates
    for (int i = 0; i < s->proc_count; i++) {
      struct process *current = &s->processes[i]; 
      current->current_round = 1;
      current->received_count = 0;
      current->bit = s->initial_candidates[i];
      
      for (int j = 0; j < s->proc_count; j++) current->bits[j] = -1;
      enqueue_msg(&current->out_queue, i, current->bit);
      schedule(SEND, 1, i);
      ROUND_LOG("process %d has bit=%d \n", current->current_round, i, current->bit);
    }
  } else {
    printf("no candidates\n");
    s->election_end = s->election_start;
  }

  schedule(FINISH, MAX_RUNTIME + 1, -1);
}
