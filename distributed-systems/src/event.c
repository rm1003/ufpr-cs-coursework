/*
===============================================================================
file: event.c
author: davi campos ribeiro e ruibin mei
last modified: 31/05/2026
description: event handlers 
===============================================================================
*/

#include "event.h"
#include "common.h"
#include "msg_queue.h"

static int send_msg(struct simulation *s) {
  struct process *current = CURRENT_PROC(s);
  struct process *next = NEXT_PROC(s, current);
  struct message *msg;

  // get msg to send
  msg = dequeue_msg(&current->out_queue);
  if (!msg)
    return 0;

  // update counters
  s->msg_count++;
  current->msg_sent++;

  // send msg effectively
  enqueue_msg(&next->in_queue, msg->src, msg->msg);
  schedule(RECV, 1, next->id);

  s->log(s, msg);
  free(msg);
}

static int recv_msg(struct simulation *s) {
  struct process *current = CURRENT_PROC(s);
  struct message *msg;

  current->msg_recv++;

  // get msg received
  msg = dequeue_msg(&current->in_queue);
  if (!msg)
    return 0;

  // deliver to the running algorithm
  s->deliver(s, msg->src, msg->msg);

  free(msg);
}

static void test(struct simulation *s) {
  struct process *current = CURRENT_PROC(s);
  struct process *next = NEXT_PROC(s, current);

  if (status(current->fa_id)) return;

  for (;;next = NEXT_PROC(s, next)) {
    if  (current == next) {
      LOG("process %d tested all process as crashed\n", current->id);
      return;
    }

    current->states[next->id] = status(next->fa_id) % 2;
    if (current->states[next->id]) {
      LOG("process %d tested  %d as crashed\n", current->id, next->id);
//      print_state_vector(current->id, current->states, s->proc_count);
    } else {
      LOG("process %d tested  %d as correct\n", current->id, next->id);
//      copy_state_vector(current, next, s->proc_count);
//      print_state_vector(current->id, current->states, s->proc_count);
      return;
    }
  }

  schedule(TEST, 30, current->id);
  return;
}

static void fault(struct simulation *s) {
  struct process *current = CURRENT_PROC(s);
  request(current->fa_id, current->id, 0);
  LOG("process %d failed\n", current->id);

  return;
}

static void recovery(struct simulation *s) {
  struct process *current = CURRENT_PROC(s);
  release(current->fa_id, current->id);
  LOG("process %d recovered\n", current->id);
  schedule(TEST, 1, current->id);

  return;
}

static void unexpected(struct simulation *s) {
  struct process *current = CURRENT_PROC(s);
  LOG("process %d has encountered a unexpected event\n", current->id);
}

// handles the event currently on simulation->event
int handle_event(struct simulation *s) {
  switch (s->event) {
    case SEND:
      send_msg(s); 
      break;
    case RECV:
      recv_msg(s); 
      break;
    case TEST:
      test(s);      
      break;
    case FAULT:
      fault(s);
      break;
    case RECOVERY:
      recovery(s);
      break;
    case FINISH:
      printf("Finish simulation...");
      break;
    default:
      unexpected(s);
      break;
  }
  return 0;
}

