/*
===============================================================================
file: chang_roberts.c
author: davi campos ribeiro e ruibin mei
last modified: 28/05/2026
description: implementation of leader election based upon chang-roberts 
===============================================================================
*/

#include "common.h"
#include "msg_queue.h"
#include "event.h"
#include "simulation.h"

static void send_log(struct simulation *s, struct message *m) {
  struct process *current = CURRENT_PROC(s);
  struct process *next = NEXT_PROC(s, current);

  LOG("process %d sent %d as candidate to process %d\n", current->id, m->msg, next->id);
}

static void recv_candidate(struct simulation *s, int prev_id, int recv_candidate) {
  struct process *current = CURRENT_PROC(s);
  struct process *prev = PREV_PROC(s, current);
  int old_candidate;

  LOG("process %d received %d as candidate from %d\n", current->id, recv_candidate, prev_id);
  if (recv_candidate > current->candidate) {
    old_candidate = current->candidate;
    current->candidate = recv_candidate;
    LOG("process %d changed candidate from %d to %d\n", current->id, old_candidate, current->candidate);

    // send new candidate for the next
    enqueue_msg(&current->out_queue, current->id, current->candidate);
    schedule(SEND, 1, current->id);
  }

  // process message came back so he is the leader
  if (current->id == recv_candidate) {
    LOG("=== process %d was elected as leader ===\n", current->id);
    s->election_end = time();
  }
}  

void chang_roberts_election(struct simulation *s) {
  int cnt = 0;
  srand(10);

  // setup handlers
  s->deliver = recv_candidate;
  s->log = send_log;

  s->election_start = time();

  // prepare intial events
  printf("candidates: ");
  for (int i = 0; i < s->proc_count; i++) {
    if (s->initial_candidates[i]) { // if it was selected by select_candidates
      s->processes[i].candidate = i;
      printf("%3d", i);

      // schedule intial messages
      enqueue_msg(&s->processes[i].out_queue, i, i);
      schedule(SEND, 0, i);
      cnt++;
    } else {
      s->processes[i].candidate = -1;
    }
  }
  printf("\n");
  
  if(cnt == 0) {
    s->election_end = s->election_start;
    printf("No candidates !!");
  }

  printf("\n Time\n");
  schedule(FINISH, MAX_RUNTIME + 1, -1);
}

