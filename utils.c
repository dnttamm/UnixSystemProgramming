// utils.c
#include <unistd.h>
#include <math.h>

// Writes a null-terminated string to the given file descriptor, one character at a time
void write_str(int fd, const char *str) {
    while (*str) write(fd, str++, 1);
}

// Converts an integer to a string and writes it to the file descriptor
void write_number(int fd, int num) {
    char buf[12];      // Buffer to hold number string (enough for 32-bit int including sign)
    int i = 0;

    if (num == 0) {
        write(fd, "0", 1);
        return;
    }

    // Handle negative numbers
    if (num < 0) {
        write(fd, "-", 1);
        num = -num;
    }

    // Convert digits to characters in reverse order
    while (num > 0) {
        buf[i++] = '0' + (num % 10);
        num /= 10;
    }

    // Write digits in correct order
    while (i--) write(fd, &buf[i], 1);
}

// Writes a formatted message for each child: index, number, and prime check result
void write_int_msg(int fd, int index, int value, int is_prime_flag) {
    write_str(fd, "Child ");
    write_number(fd, index);
    write_str(fd, " completed the task: ");
    write_number(fd, value);

    if (is_prime_flag) {
        write_str(fd, " is a prime number.\n");
    } else {
        write_str(fd, " is NOT a prime number.\n");
    }
}

// Converts a character array (not null-terminated) to an integer
int to_int(char *buffer, int len) {
    int num = 0;

    for (int i = 0; i < len; i++) {
        num = num * 10 + (buffer[i] - '0');  // Convert each character to digit and build number
    }

    return num;
}

// Checks if a number is prime
int is_prime(int n) {
    if (n <= 1) return 0;           // 0 and 1 are not prime
    if (n == 2) return 1;           // 2 is prime
    if (n % 2 == 0) return 0;       // Even numbers > 2 are not prime

    // Only check odd divisors up to sqrt(n)
    for (int i = 3; i <= (int)sqrt(n); i += 2) {
        if (n % i == 0) return 0;   // Found a divisor, not prime
    }

    return 1;                       // No divisors found, it's prime
}
