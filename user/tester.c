/*
symlink tester
*/
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fcntl.h"

int main(void)
{
  int fd;

  fd = open("target", O_CREATE | O_RDWR);
  write(fd, "hello", 5);
  close(fd);

  symlink("target", "link");

  fd = open("link", 0);

  if(fd >= 0)
    printf("open through symlink succeeded\n");
  else
    printf("open through symlink failed\n");

  close(fd);
  exit(0);
}                                          