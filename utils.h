#ifndef UTILS_H
#define UTILS_H

#include <time.h>

typedef struct {
  char *cur;
  struct timespec ts;
} f_info;

int str_len(char *);
void str_cpy(char *, char *);
char *str_dup(char *);
char *cmb_path(char *, char *);

void swap(f_info *, int, int);
void swap_str(char **, int, int);
int time_cmp(f_info, f_info);
int str_cmp(char *, char *);
int f_info_cmp(f_info, f_info);

void q_sort_str(char *arr[], int left, int right);
void q_sort(f_info *, int, int, int (*)(f_info, f_info));

int cmp_strings(void *a, void *b);
void g_swap(void *a, void *b, int size);
int cmp_f_info_name(void *a, void *b);
void my_qsort(void *base, size_t nel, size_t size, int (*cmp)(void *, void *));
int cmp_f_info_time(void *a, void *b);

#endif
