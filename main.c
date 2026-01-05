#include "list.h"

int main(int argc, char *argv[]) {
  int flag;
  char *cur_dir = ".";
  if (argc == 1) {
    flag = 0;
  } else if (argc == 2) {
    if ((flag = get_flag(argv[1])) == -1)
      return -1;
  } else if (argc == 3) {
    if ((flag = get_flag(argv[1])) == -1)
      return -1;
    cur_dir = argv[2];
  } else {
    return -1;
  }

  int res = list(cur_dir, flag);
  if (res != 0)
    return res;

  return 0;
}