#include "list.h"

int main(int argc, char *argv[]) {
  if (argc == 1) {
		return list(".", 0);
  } 
	int flag = 0;
	char *dirs[3];
	int dc = 0;
	for (int i = 1; i < argc; i++) {
		if (argv[i][0] == '-') {
			flag |= parse_flags(argv[i], flag); 
		} else {
			dirs[dc++] = argv[i];
		}
	}

	if (dc == 0) {
		return list(".", flag);
	} else {
		for (int i = 0; i < dc; i++) {
			int res = list(dirs[i], flag);
			if (res != 0)
				return res;
		}
	}

  return 0;
}
