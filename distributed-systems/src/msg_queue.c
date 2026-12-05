/*
===============================================================================
file: msg_queue.c
author: davi campos ribeiro e ruibin mei
last modified: 28/05/2026
description: msg queue helpers 
===============================================================================
*/

#include "common.h"
#include "msg_queue.h"

struct message* enqueue_msg(struct msg_queue *head, int src, int msg) {
  struct message *new_msg = malloc(sizeof(struct message));
  new_msg->src = src;
  new_msg->msg = msg;

  if (LIST_EMPTY(head)) {
    LIST_INSERT_HEAD(head, new_msg, entries);
  } else {
    struct message *last = LIST_FIRST(head);
    while (LIST_NEXT(last, entries) != NULL) {
      last = LIST_NEXT(last, entries);
    }
    LIST_INSERT_AFTER(last, new_msg, entries);
  }
  return new_msg;
}

struct message* dequeue_msg(struct msg_queue *head) {
  if (LIST_EMPTY(head)) {
    return NULL;
  }
    struct message *msg = LIST_FIRST(head);
    LIST_REMOVE(msg, entries);
    return msg;
}
