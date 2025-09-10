#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/stat.h>

int parseOnly = 0;
//int loop = 0;

int main(int c, char** v) {
  if(c < 2)
  {
    printf("Usage: %s <video> <audio> <-info> \nTIP: Use encoder.sh to generate video.\n", v[0]);
    return 1;
  }
  if(c > 2)
  {
    int argsI;
    for(argsI = 2; argsI < c; argsI++) {
      if(strcmp(v[argsI], "-info") == 0) parseOnly = 1;
      //if(strcmp(v[argsI], "-loop") == 0) loop = 1;
    }
  }
  printf("Playing %s\n", v[1]);

  FILE *file_ptr;

  // Character buffer that stores the read character
  // till the next iteration
  int ch_uncast;
  uint8_t ch;

  // Opening file in reading mode
  file_ptr = fopen(v[1], "r");

  if (NULL == file_ptr) {
    printf("file can't be opened \n");
    return 1;
  }
  int i = -1; // because just idk
  int frameI;

  // buffer to store pixel data in
  uint8_t color[3] = {255,255,255};


  // metadata
  uint16_t vidW, vidH;
  uint8_t fps;
  uint64_t fileSize = 640000; // set it to a assumption
  struct stat st;
  if (stat(v[1], &st) == 0)
    fileSize = st.st_size;

  struct timeval lastReadInt;
  struct timeval lastReadInt_chk;
  if(!parseOnly) {
    printf("\033[2J\033[H");
    /*if(c > 2) {
      char aplay_audioCmd[256];
      snprintf(aplay_audioCmd, sizeof(aplay_audioCmd), "aplay %s &", v[2]);
      system(aplay_audioCmd);
    }*/
    // this would play out of sync
  }
  gettimeofday(&lastReadInt,NULL);
  while (i != 5) {
    ch_uncast = fgetc(file_ptr);
    ch = (uint8_t) ch_uncast;
    i++;
    // width
    //printf("Did iterate! %d\n", i);
    if(i == 0) {
      vidW = ch;
      continue;
    }
    if(i == 1) {
      vidW = ch << 8 | vidW;
      printf("width grabbed: %u\n", vidW);
      continue;
    }
    // height
    if(i == 2) {
      vidH = ch;
      continue;
    }
    if(i == 3) {
      vidH = ch << 8 | vidH;
      printf("height grabbed: %u\n", vidH);
      continue;
    }
    // fps
    if(i == 4) {
      fps = ch;
      printf("fps grabbed: %d\n", fps);
      continue;
    }

  }
  uint64_t sobufLen = ( (vidW * vidH) * sizeof("\x1b[48;2;255;255;255m  ") ) +
               ( (size_t) sizeof("\n") * ( (fileSize-4) / vidW ) ) +
               ( (size_t) sizeof("\033[H\x1b[10B") * ( ( (fileSize-4) / vidW) / vidH) );
  //char sobuf[sobufLen+1000]; // good enough
  //setvbuf(stdout, sobuf, _IOFBF, sizeof(sobuf));
  while (ch_uncast != EOF) {
    ch_uncast = fgetc(file_ptr);
    ch = (uint8_t) ch_uncast;
    i++;

    //printf("Did iterate! %d\n", i);

    if(!parseOnly) {
      frameI = (i-4)/3;
      // color get
      if((i-5+1) % 3 != 0) {
        color[(i-5) % 3] = ch;
        continue;
      }
      printf("\x1b[48;2;%d;%d;%dm  ", color[0], color[1], (int) (color[2]*0.6));

      if((frameI) % vidW == 0)
        printf("\n");
      if((frameI/vidW) % vidH == 0) {
        printf("\033[H\x1b[10B");
        gettimeofday(&lastReadInt_chk, NULL);

        int64_t ufps = (int64_t) (1000000L/fps);
        int64_t urdInt =   ((
                              ( (1000000 * lastReadInt_chk.tv_sec) + lastReadInt_chk.tv_usec ) -
                              ( (1000000 * lastReadInt.tv_sec) + lastReadInt.tv_usec )
                            ));

        int64_t uTimeSleep = ufps - urdInt;
        //printf("ufps - urdInt = %d - %d = %d\n", ufps, urdInt, uTimeSleep);

        if(uTimeSleep > 0) {
          usleep(uTimeSleep/120);
        }
        gettimeofday(&lastReadInt, NULL);
      }
    }
  }
  printf("\033[0m\nEOF reached. Quitting.\n");
  // Closing the file
  fclose(file_ptr);
  return 0;
}
