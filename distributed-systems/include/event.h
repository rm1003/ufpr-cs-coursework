/*
===============================================================================
file: event.h
author: davi campos ribeiro e ruibin mei
last modified: 30/05/2026
description: export generic event handler 
===============================================================================
*/
#ifndef EVENT_H
#define EVENT_H

#include "simulation.h"

enum event_t {
  TEST,
  FAULT,
  SEND,
  RECV,
  RECOVERY,
  FINISH,
  ROUND
};

// handles the event currently on simulation->event
int handle_event(struct simulation *s);

#endif
