/*
===============================================================================
file: common.h
author: davi campos ribeiro e ruibin mei
last modified: 27/05/2026
description:  common header file for .c 
===============================================================================
*/
#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include "smpl.h"

#define LOG(fmt, ...) printf("[%4.1f] " fmt, time(), ##__VA_ARGS__)
#define ROUND_LOG(fmt, ...) printf("[%4.1f][round %d] " fmt, time(), ##__VA_ARGS__)

#endif
