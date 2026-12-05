/*
===============================================================================
file: election.c
author: davi campos ribeiro e ruibin mei
last modified: 28/05/2026
description: non algorithm specific leader election stuff 
===============================================================================
*/

#include "common.h"
#include "simulation.h"
#include "election.h"

// this function select the candidates and puts them on the initial candidates
// array. This function must be run before running a election algorithm. Each
// mode is explained along with its enumeration on simulation.h
void select_candidates(struct simulation* s, enum mode_t m) {
  switch (m) {
    case ALL:
      for (int i = 0; i < s->proc_count; i++) s->initial_candidates[i] = 1;
      break;
    case RANDOM:
      for (int i = 0; i < s->proc_count; i++) s->initial_candidates[i] = rand() % 2;
      break;
    case SINGLE:
      for (int i = 0; i < s->proc_count; i++) s->initial_candidates[i] = 0;
      s->initial_candidates[rand() % s->proc_count] = 1;
      break;
    case NONE:
      for (int i = 0; i < s->proc_count; i++) s->initial_candidates[i] = 0;
      break;
  }
}
