#include "utils.h"
#include <stdlib.h>
#include <sys/stat.h>

char lower(char c) { return (c >= 'A' && c <= 'Z') ? c += 'a' - 'A' : c; }
int cmp_strings(void *a, void *b) { 
	return str_cmp(*(char **)a, *(char **)b); 
}

void g_swap(void *a, void *b, int size) {
  unsigned char *p = a, *q = b, tmp;
  for (int i = 0; i < size; i++) {
    tmp = p[i];
    p[i] = q[i];
    q[i] = tmp;
  }
}
int cmp_f_info_name(void *a, void *b) {
  f_info *fa = (f_info *)a;
  f_info *fb = (f_info *)b;
  return str_cmp(fa->cur, fb->cur);
}

void my_qsort(void *arr, size_t nel, size_t size, int (*cmp)(void *, void *)) {
  if (nel < 2)
    return;
  char *ptr = (char *)arr;
  size_t piv = 0;
  for (size_t i = 1; i < nel; i++) {
    if (cmp(ptr + (i * size), ptr) < 0) {
      piv++;
      g_swap(ptr + (piv * size), ptr + (i * size), size);
    }
  }
  g_swap(ptr, ptr + (piv * size), size);
  my_qsort(ptr, piv, size, cmp);
  my_qsort(ptr + ((piv + 1) * size), nel - piv - 1, size, cmp);
}

int cmp_f_info_time(void *a, void *b) {
  f_info *fa = (f_info *)a;
  f_info *fb = (f_info *)b;
  if (fb->ts.tv_sec != fa->ts.tv_sec) {
    return (fb->ts.tv_sec > fa->ts.tv_sec) ? 1 : -1;
  }
  if (fb->ts.tv_nsec != fa->ts.tv_nsec) {
    return (fb->ts.tv_nsec > fa->ts.tv_nsec) ? 1 : -1;
  }
  return str_cmp(fa->cur, fb->cur);
}

int str_cmp(char *s, char *t) {
  for (; *s == *t; s++, t++)
    if (*s == '\0')
      return 0;
  return *s - *t;
}

int f_info_cmp(f_info s, f_info t) {
  for (; *s.cur == *t.cur; s.cur++, t.cur++)
    if (*s.cur == '\0')
      return 0;
  return *s.cur - *t.cur;
}

int time_cmp(f_info s, f_info t) {
  // default to seconds then check nano sec?
  if (t.ts.tv_sec != s.ts.tv_sec) {
    return (t.ts.tv_sec > s.ts.tv_sec) ? 1 : -1;
  }
  if (t.ts.tv_nsec != s.ts.tv_nsec) {
    return (t.ts.tv_nsec > s.ts.tv_nsec) ? 1 : -1;
  }
  return str_cmp(s.cur, t.cur);
}

void swap(f_info v[], int i, int j) {
  f_info tmp = v[i];
  v[i] = v[j];
  v[j] = tmp;
}

void swap_str(char *v[], int i, int j) {
  char *tmp = v[i];
  v[i] = v[j];
  v[j] = tmp;
}

void q_sort_str(char *arr[], int left, int right) {
  if (left >= right)
    return;
  swap_str(arr, left, (left + right) / 2);
  int last = left;
  for (int i = left + 1; i <= right; i++)
    if (str_cmp(arr[i], arr[left]) < 0)
      swap_str(arr, ++last, i);

  swap_str(arr, left, last);
  q_sort_str(arr, left, last - 1);
  q_sort_str(arr, last + 1, right);
}

void q_sort(f_info files[], int left, int right, int (*cmp)(f_info, f_info)) {
  if (left >= right)
    return;

  swap(files, left, (left + right) / 2);
  int last = left;
  for (int i = left + 1; i <= right; i++)
    if (cmp(files[i], files[left]) < 0)
      swap(files, ++last, i);

  swap(files, left, last);
  q_sort(files, left, last - 1, cmp);
  q_sort(files, last + 1, right, cmp);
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

char *cmb_path(char *par, char *child) {
  int l1 = str_len(par);
  int l2 = str_len(child);
  char *path = malloc(l1 + l2 + 2);
  if (!path)
    return NULL;
  str_cpy(path, par);
  char *p = path + l1;
  if (l1 > 0 && *(p - 1) != '/')
    *p++ = '/';
  str_cpy(p, child);
  return path;
}
