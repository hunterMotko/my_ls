#include "list.h"
#include "utils.h"
#include <dirent.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#define MAXSIZE 1000

enum { NONE, ALL, TIME, ALL_TIME, TIME_ALL } FLAG;

int list(char *parent, int flag) {
  f_info files[MAXSIZE];
  int len = 0;

  DIR *dir_stream;
  dir_stream = opendir(parent);
  if (dir_stream == NULL) {
    return 1;
  }
  struct dirent *dir_read;
  while ((dir_read = readdir(dir_stream)) != NULL) {
    files[len].cur = str_dup(dir_read->d_name);
    char *path = (str_cmp(parent, ".") == 0) ? files[len].cur
                                             : cmb_path(parent, files[len].cur);

    struct stat sb;
    if (lstat(path, &sb) == -1) {
      files[len].ts.tv_sec = 0;
      files[len].ts.tv_nsec = 0;
    } else {
#ifdef __APPLE__
      files[len].ts = sb.st_mtimespec;
#else
      files[len].ts = sb.st_mtim;
#endif
    }
    len++;
  }

  if (closedir(dir_stream) == -1) {
    return -1;
  }
  // q_sort(files, 0, len - 1, f_info_cmp);
  my_qsort(files, (size_t)len, sizeof(f_info), cmp_f_info_name);
  print_list(files, len, flag);
  int i = 0;
  while (i < len)
    free(files[i++].cur);
  return 0;
}

int parse_flags(char *s, int flag) {
  s++;
  while (*s) {
    if (*s == 'a') {
      flag |= FLAG_A;
    } else if (*s == 't') {
      flag |= FLAG_T;
    } else {
      return -1;
    }
    s++;
  }
  return flag;
}

void print_list(f_info files[], int len, int flag) {
  int i = 0;
  if (flag == TIME || flag == ALL_TIME) {
    my_qsort(files, (size_t)len, sizeof(f_info), cmp_f_info_time);
    // q_sort(files, 0, len - 1, time_cmp);
  }
  while (i < len) {
    if ((flag != ALL && flag != ALL_TIME) && files[i].cur[0] == '.') {
      i++;
      continue;
    }
    printf("%s\n", files[i++].cur);
  }
}
