#ifndef FILEIO_H
#define FILEIO_H

int read_numbers(const char *filename, int **array, int *size);
int write_numbers(const char *filename, const int array[], int size);

#endif
