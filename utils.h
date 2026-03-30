// utils.h
#ifndef UTILS_H
#define UTILS_H

// Writes a string to a file descriptor (e.g., STDOUT_FILENO)
void write_str(int fd, const char *str);

// Writes an integer to a file descriptor
void write_number(int fd, int num);

// Writes a formatted message about whether a number is prime
void write_int_msg(int fd, int index, int value, int is_prime_flag);

// Converts a string of digits (not null-terminated) to an integer
int to_int(char *buffer, int len);

// Checks whether an integer is a prime number
int is_prime(int n);

#endif
