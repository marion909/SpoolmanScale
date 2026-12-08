#pragma once

#include <stdint.h>

// The scale talks to one inventory only: the one the app syncs into it
// (services/app_store.h). There is nothing to switch any more; the counter
// stays so that work started on another task keeps its guard. It only moves
// when the app replaces the whole inventory with a new snapshot.
uint32_t backendGeneration();
void backendBumpGeneration();
