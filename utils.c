#include <sys/stat.h>
#include <stdlib.h>

char lower(char c) { return (c >= 'A' && c <= 'Z') ? c += 'a' - 'A' : c; }

int str_cmp(char *s, char *t) {
	for (; *s == *t; s++, t++)
		if (*s == '\0')
			return 0;
	return lower(*s) - lower(*t);
}

int cmp_time(char *s, char *t) {
  struct stat sb1, sb2;
  lstat(s, &sb1);
  lstat(t, &sb2);
  return sb2.st_mtime - sb1.st_mtime;
}

void swap(char *v[], int i, int j) {
  char *tmp = v[i];
  v[i] = v[j];
  v[j] = tmp;
}

void q_sort(char **v, int left, int right, int (*cmp)(char *, char *)) {
  if (left >= right)
    return;
  swap(v, left, (left + right) / 2);
  int last = left;
  for (int i = left + 1; i <= right; i++)
    if (cmp(v[i], v[left]) < 0)
      swap(v, ++last, i);

  swap(v, left, last);
  q_sort(v, left, last - 1, cmp);
  q_sort(v, last + 1, right, cmp);
}

int str_len(char *s) {
  char *p = s;
  while (*p != '\0')
    p++;
  return p - s;
}

void str_cpy(char *s, char *t) {
  while ((*s++ = *t++))
    ;
}

char *str_dup(char *s) {
  char *p = (char *)malloc(str_len(s) + 1);
  if (p != NULL)
    str_cpy(p, s);
  return p;
}