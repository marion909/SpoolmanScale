#include "app/backend_switch.h"

static volatile uint32_t s_generation = 1;

uint32_t backendGeneration() { return s_generation; }
void backendBumpGeneration() { s_generation = s_generation + 1; }
