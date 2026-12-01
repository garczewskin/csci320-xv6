/*
Symlink Test: Testing the symlink
*/
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fcntl.h"

void writefile(char *name, char *contents)
{
  int fd = open(name, O_CREATE | O_WRONLY);

  if(fd < 0){
    printf("FAILED: create %s\n", name);
    exit(1);
  }

  write(fd, contents, strlen(contents));
  close(fd);
}
void test_single_link(void)
{
  char buffer[10];
  printf("test_single_link: A points to target: ");

  unlink("target");
  unlink("A");

  writefile("target", "hello");

  symlink("target", "A");

  int fd = open("A", 0);

  if(fd < 0){
    printf("FAIL (file open)\n");
    exit(1);
  }
  if (read(fd, buffer, sizeof(buffer))!= 5) {
       printf("FAIL (file contents not correct)\n");
    exit(1);
  }
  
  close(fd);

  printf("PASS\n");
}

void test_two_link_chain(void)
{
  char buffer[10];
  printf("test_two_link_chain: A points to B who points to target: ");

  unlink("target");
  unlink("A");
  unlink("B");

  writefile("target", "x");

  symlink("B", "A");
  symlink("target", "B");

  int fd = open("A", 0);

  if(fd < 0){
    printf("FAIL\n");
    exit(1);
  }
  if (read(fd, buffer, sizeof(buffer))!= 1) {
       printf("FAIL (file contents not correct)\n");
    exit(1);
  }
  if (buffer[0]!='x'){
       printf("FAIL (file contents not correct)\n");
    exit(1);
  }
  close(fd);

  printf("PASS\n");
}

void test_long_chain(void)
{
  char buffer[10];
  printf("test_long_chain: A->B->C->D->target ");

  unlink("target");
  unlink("A");
  unlink("B");
  unlink("C");
  unlink("D");

  writefile("target", "x");

  symlink("B", "A");
  symlink("C", "B");
  symlink("D", "C");
  symlink("target", "D");

  int fd = open("A", 0);

  if(fd < 0){
    printf("FAIL\n");
    exit(1);
  }
  if (read(fd, buffer, sizeof(buffer))!= 1) {
       printf("FAIL (file contents not correct)\n");
    exit(1);
  }
  if (buffer[0]!='x'){
       printf("FAIL (file contents not correct)\n");
    exit(1);
  }
  close(fd);
  printf("PASS\n");
}

void
test_dangling(void)
{
  printf("test_dangling: A points to a file that does not exit: ");

  unlink("A");
  unlink("missing");

  symlink("missing", "A");

  int fd = open("A", 0);

  if(fd >= 0){
    printf("FAIL\n");
    close(fd);
    exit(1);
  }

  printf("PASS\n");
}

int main(void)
{
  test_single_link();
  test_two_link_chain();
  test_long_chain();
  test_dangling();

  printf("TESTS COMPLETE\n");
  exit(0);
}