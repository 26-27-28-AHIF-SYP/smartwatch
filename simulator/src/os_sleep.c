#include "os_sleep.h"

#include <time.h>

void os_sleep_ms(unsigned int milliseconds)
{
  struct timespec duration;
  duration.tv_sec = milliseconds / 1000;
  duration.tv_nsec = (long)(milliseconds % 1000) * 1000000L;
  nanosleep(&duration, NULL);
}
