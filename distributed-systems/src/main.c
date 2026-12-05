  /*
===============================================================================
file: main.c
author: davi campos ribeiro e ruibin mei
last modified: 28/05/2026
description: entry point, handles user input, runs the algo and shows report
===============================================================================
*/

#include "common.h" 
#include "simulation.h" 
#include "election.h"
#include "event.h"

struct simulation simulation;

int parse_arg(int argc, char **argv, struct simulation *s) {
  if (argc < 4) {
    errno = EINVAL;
    printf("Too few arguments\n");
    printf("Usage: tempo <number of process> <algorithm> <mode> <seed(default=100)>\n");
    printf("algorithm=%d for chang roberts\n", CHANG_ROBERTS);
    printf("algorithm=%d for randomized\n", RANDOMIZED);
    printf("mode=%d all process are candidates\n", ALL);
    printf("mode=%d a single random process is candidate\n", SINGLE);
    printf("mode=%d randdom process are candidates\n", RANDOM);
    printf("mode=%d no processes are candidates\n", NONE);
    return errno;    
  }

  s->proc_count = strtol(argv[1], NULL, 10);
  if ((errno == ERANGE) || (s->proc_count <= 0)) {
    errno = ERANGE; //set for negative case
    perror("Invalid number of process given");
    return errno;    
  }

  s->algo = strtol(argv[2], NULL, 10);
  if ((errno == ERANGE) || (s->algo < 0) || (s->algo >= ELECTION_ALGO_MAX)) {
    errno = ERANGE; //set for negative case
    perror("Invalid algorithm given");
    return errno;    
  }

  s->mode = strtol(argv[3], NULL, 10);
  if (errno == ERANGE || (s->mode >= MODE_MAX)){
    perror("Invalid mode given");
    return errno;    
  }

  if (argc >= 5) {
    s->seed = strtol(argv[4], NULL, 10);
    if (errno == ERANGE){
      perror("Invalid seed given");
      return errno;    
    }
  }

  return 0;
}

void final_report(struct simulation *s) {
  printf("===============================================================================\n"); 
  printf("%34s%s%34s\n","", "final report","");
  printf("===============================================================================\n"); 
  printf("%31s%s%31s\n","", "initial candidates","");
  printf("-------------------------------------------------------------------------------\n"); 
  printf("candidates:");
  for (int i = 0; i < s->proc_count; i++) if(s->initial_candidates[i]) printf("%3d", i); 
  printf("\n");

  printf("-------------------------------------------------------------------------------\n"); 
  printf("%26s%s%25s\n","", "leader per process at the end","");
  printf("-------------------------------------------------------------------------------\n"); 
  printf("process:   ");
  for (int i = 0; i < s->proc_count; i++) printf("%3d", i);
  printf("\n");

  printf("leader:    ");
  for (int i = 0; i < s->proc_count; i++) printf("%3d", s->processes[i].candidate); 
  printf("\n");

  printf("-------------------------------------------------------------------------------\n");
  printf("%22s%s%22s\n","", "messages sent & received per process","");
  printf("-------------------------------------------------------------------------------\n");
  printf("process:   ");
  for (int i = 0; i < s->proc_count; i++) printf("%3d", i); 
  printf("\n");

  printf("sent:      ");
  for (int i = 0; i < s->proc_count; i++) printf("%3d", s->processes[i].msg_sent); 
  printf("\n");

  printf("received:  ");
  for (int i = 0; i < s->proc_count; i++) printf("%3d", s->processes[i].msg_recv); 
  printf("\n");

  printf("-------------------------------------------------------------------------------\n");
  printf("%31s%s%30s\n","", "general information","");
  printf("-------------------------------------------------------------------------------\n");
  printf("number process:          %ld\n", s->proc_count);
  printf("time limit:              %d\n", s->max_runtime);
  printf("seed:                    %d\n", s->seed);
  printf("algo name:               ");
  if (simulation.algo == RANDOMIZED)
    printf("randomized algorithm\n");
  else
    printf("chang-roberts based algorithm\n");
  printf("election start:          %d\n", s->election_start);
  printf("election end:            %d\n", s->election_end);
  printf("total messages sent:     %d\n", s->msg_count);
}

int main(int argc, char **argv) {
  errno = 0;
  if (parse_arg(argc, argv, &simulation)) {
    perror("Failed to parse arguments");
    return EXIT_FAILURE;
  }

  if (setup_simulation(&simulation)) {
    perror("Failed to setup simulation");
    return EXIT_FAILURE;
  }

  srand(simulation.seed);

  printf("===============================================================================\n"); 
  printf("%25s%s%25s\n", "", "sistemas distribuidos prof. elias", "");
  printf("%18s%s%18s\n","", "implementation of distributed leader election", "");
  if (simulation.algo == RANDOMIZED)
    printf("%30s%s%30s\n","", "randomized algorithm", "");
  else
    printf("%25s%s%25s\n","", "chang-roberts based algorithm", "");
  printf("===============================================================================\n"); 

  select_candidates(&simulation, simulation.mode);

  if (simulation.algo == RANDOMIZED)
    randomized_election(&simulation);
  else
    chang_roberts_election(&simulation);

  // main loop 
  cause(&simulation.event, &simulation.token);
  for (;time() <= simulation.max_runtime; cause(&simulation.event, &simulation.token))
    handle_event(&simulation); 

  final_report(&simulation);
  finish_simulation(&simulation);

  return EXIT_SUCCESS;
}
