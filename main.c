#include "list.h"
#include "utils.h"
#include <stddef.h>
#include <stdio.h>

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
            if (dc >= 3) break;
			dirs[dc++] = argv[i];
		}
	}
	if (dc == 0) {
		return list(".", flag);
	} else {
		int i = 0;
		if (dc > 1) 
			my_qsort(dirs, (size_t)dc, sizeof(char *), cmp_strings);
			// q_sort_str(dirs, 0, dc-1);

		while(i < dc) {
			if (dc > 1) printf("%s:\n", dirs[i]);
			int res = list(dirs[i], flag);
			if (res != 0)
				return res;

			if (dc >1 && i < dc-1)
				printf("\n");
			i++;
		}
	}
  return 0;
}
