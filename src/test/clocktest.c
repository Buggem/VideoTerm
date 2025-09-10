#include <stdio.h>
#include <stdint.h>
#include <unistd.h>
#include <sys/time.h>

void main() {
  struct timeval tv;
  struct timeval tv2;
  gettimeofday(&tv,NULL);

  uint64_t theTime = (1000000 * tv.tv_sec) + tv.tv_usec;
  usleep(1000000);
  uint64_t theTime2 = (1000000 * tv2.tv_sec) + tv2.tv_usec;
  printf("%u\n", theTime2 - theTime);
}
