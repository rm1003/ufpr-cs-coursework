/*
===============================================================================
file: election.h
author: davi campos ribeiro e ruibin mei
last modified: 29/05/2026
description: leader election exports algorithms and candidate modes 
===============================================================================
*/
#ifndef ELECTIONS_H
#define ELECTIONS_H

#include "simulation.h"


/* functions ----------------------------------------------------------------*/

// chooses the candidates on the given mode, p.candidate=1 is a candidate =0 isnt
void select_candidates(struct simulation *s, enum mode_t m);

// all election algo will consider that select_candidates was called previously
void chang_roberts_election(struct simulation *s);

void randomized_election(struct simulation *s);

#endif
