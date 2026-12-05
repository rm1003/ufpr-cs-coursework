/*
===============================================================================
file: msg_queue.h
author: davi campos ribeiro e ruibin mei
last modified: 27/05/2026
description: export msg queue helpers 
===============================================================================
*/
#ifndef MSG_QUEUE_H
#define MSG_QUEUE_H

#include <sys/queue.h>
#include "simulation.h"

struct message* enqueue_msg(struct msg_queue *head, int src, int msg);

struct message* dequeue_msg(struct msg_queue *head);

#endif
