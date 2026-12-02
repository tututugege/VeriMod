#include "support.h"
int main(void) {
  initialise_board();
  initialise_benchmark();
  start_trigger();
  int res = benchmark();
  stop_trigger();
  return verify_benchmark(res) ? 0 : 1;
}
