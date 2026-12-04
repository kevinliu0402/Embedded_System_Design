/*
 * Userspace program that communicates with the vga_ball device driver
 * through ioctls
 *
 * Stephen A. Edwards
 * Columbia University
 */

#include <stdio.h>
#include "vga_ball.h"
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>

int vga_ball_fd;

/* Read and print the ball position */
void print_position(void)
{
  vga_ball_arg_t vla;
  
  if (ioctl(vga_ball_fd, VGA_BALL_READ_POSITION, &vla)) {
      perror("ioctl(VGA_BALL_READ_POSITION) failed");
      return;
  }
  printf("x=%u y=%u\n", vla.x, vla.y);
}

/* Set the ball position */
void set_position(unsigned short x, unsigned short y)
{
  vga_ball_arg_t vla;
  vla.x = x;
  vla.y = y;
  if (ioctl(vga_ball_fd, VGA_BALL_WRITE_POSITION, &vla)) {
      perror("ioctl(VGA_BALL_WRITE_POSITION) failed");
      return;
  }
}

int main()
{
  int x = 320, y = 240;
  int dx = 4, dy = 3;
  const int radius = 12;
  int i;
  static const char filename[] = "/dev/vga_ball";

  printf("VGA ball Userspace program started\n");

  if ( (vga_ball_fd = open(filename, O_RDWR)) == -1) {
    fprintf(stderr, "could not open %s\n", filename);
    return -1;
  }

  printf("initial state: ");
  print_position();

  for (i = 0 ; i < 2000 ; i++) {
    if (x + dx < radius || x + dx > 639 - radius)
      dx = -dx;
    if (y + dy < radius || y + dy > 479 - radius)
      dy = -dy;

    x += dx;
    y += dy;
    set_position((unsigned short) x, (unsigned short) y);
    usleep(16000); /* ~60 updates/sec */
  }
  
  printf("VGA BALL Userspace program terminating\n");
  return 0;
}
