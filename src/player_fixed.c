#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/stat.h>

#define DEBIND "\033[H\x1b[10B"

int parseOnly = 0;
//int loop = 0;

struct VPheader {
  uint16_t width;
  uint16_t height;
  uint8_t fps;
  uint64_t fileSize;
};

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
  struct VPheader* fileHead = malloc(sizeof(struct VPheader));

  struct stat st;
  if (stat(v[1], &st) == 0)
    fileHead->fileSize = st.st_size;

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
    ch = (uint8_t) fgetc(file_ptr);
    i++;
    // width
    //printf("Did iterate! %d\n", i);
    if(i == 0) {
      fileHead->width = (uint8_t)fgetc(file_ptr) << 8 | ch;
      i++;
      printf("width grabbed: %u\n", fileHead->width);
      continue;
    }
    // height
    if(i == 2) {
      fileHead->height = (uint8_t)fgetc(file_ptr) << 8 | ch;
      i++;
      printf("height grabbed: %u\n", fileHead->height);
      continue;
    }
    // fps
    if(i == 4) {
      fileHead->fps = ch;
      printf("fps grabbed: %d\n", fileHead->fps);
      continue;
    }

  }
  uint64_t sobufLen = ( (fileHead->width * fileHead->height) * sizeof("\x1b[48;2;255;255;255m  ") ) +
               ( (size_t) sizeof("\n") * ( (fileHead->fileSize-4) / fileHead->width ) ) +
               ( (size_t) sizeof(DEBIND) * ( ( (fileHead->fileSize-4) / fileHead->width) / fileHead->height) );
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

      if((frameI) % fileHead->width == 0)
        printf("\n");
      if((frameI/fileHead->width) % fileHead->height == 0) {
        printf(DEBIND);
        gettimeofday(&lastReadInt_chk, NULL);

        int64_t ufps = (int64_t) (1000000L/fileHead->fps);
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
