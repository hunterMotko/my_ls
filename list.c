#include "list.h"
#include "utils.h"
#include <dirent.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAXSIZE 100
enum { NONE, ALL, TIME, ALL_TIME } FLAG;

int list(char *name, int flag) {
  DIR *dir_stream;
  dir_stream = opendir(name);
  if (dir_stream == NULL) {
    return 1;
  }

  char *dirs[MAXSIZE];
  int len = 0;
  struct dirent *dir_read;
  while ((dir_read = readdir(dir_stream)) != NULL)
    dirs[len++] = str_dup(dir_read->d_name);

  if (closedir(dir_stream) == -1) {
    return -1;
  }

  q_sort(dirs, 0, len - 1, str_cmp);
  print_list(dirs, len, flag);

  int i = 0;
  while (i < len)
    free(dirs[i++]);

  return 0;
}

int get_flag(char *f) {
  ++f;
  if (str_cmp(f, "a") == 0)
    return ALL;
  else if (str_cmp(f, "t") == 0)
    return TIME;
  else if (str_cmp(f, "at") == 0 || str_cmp(f, "ta") == 0)
    return ALL_TIME;
  return -1;
}

void print_list(char *dirs[], int len, int flag) {
  int i = 0;
  if (flag == TIME) {
    q_sort(dirs, 0, len - 1, cmp_time);
  }
  while (i < len) {
    if (flag == NONE &&
        (str_cmp(dirs[i], ".") == 0 || str_cmp(dirs[i], "..") == 0)) {
      i++;
      continue;
    }
    write(1, dirs[i], str_len(dirs[i]));
    write(1, "\n", 1);
    i++;
  }
}