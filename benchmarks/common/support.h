#pragma once
#include <stdint.h>
#include <stddef.h>
#define CPU_MHZ 1
static inline void initialise_board(void) {}
static inline void start_trigger(void) {}
static inline void stop_trigger(void) {}
void initialise_benchmark(void);
int benchmark(void);
int verify_benchmark(int res);
#include "beebsc.h"
