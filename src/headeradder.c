#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>


#define BUFFER_SIZE 4096

int main(int c, char** v) {
  if(c < 6)
  {
    printf("Usage: %s <input> <output> <width> <height> <framerate> \n", v[0]);
    return 1;
  }

  FILE *input = fopen(v[1], "rb");
  FILE *output = fopen(v[2], "wb");

  if (!input || !output) {
    perror("File error");
    return 1;
  }

  // Write the custom header
  uint16_t width = (uint16_t) atoi(v[3]);
  uint16_t height = (uint16_t) atoi(v[4]);
  uint8_t fps = (uint8_t) atoi(v[5]);

  fwrite(&width, sizeof(uint16_t), 1, output);
  fwrite(&height, sizeof(uint16_t), 1, output);
  fwrite(&fps, sizeof(uint8_t), 1, output);

  // Buffered copy
  uint8_t buffer[BUFFER_SIZE];
  size_t bytesRead;

  while ((bytesRead = fread(buffer, 1, BUFFER_SIZE, input)) > 0) {
    fwrite(buffer, 1, bytesRead, output);
  }

  fclose(input);
  fclose(output);
  printf("Header added successfully!\n");

  return 0;
}
