#define _POSIX_C_SOURCE 199309L     // define for timespec ts

// main.c
#include <unistd.h>     // for read, write, close, fork, pipe
#include <fcntl.h>      // for open
#include <stdlib.h>     // for exit, malloc
#include <sys/wait.h>   // for wait
#include "utils.h"      // custom utility functions
#include <time.h>

#define MAX_NUMBERS 100
#define BUFFER_SIZE 32

int main(int argc, char *argv[]) {
    // Check for correct usage
    if (argc != 2) {
        write_str(STDOUT_FILENO, "Usage: ./prime <file_name>\n");
        return 1;
    }

    // Open the file for reading
    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) {
        write_str(STDOUT_FILENO, "Error: Cannot open file.\n");
        return 1;
    }

    char ch, buffer[BUFFER_SIZE];
    int nums[MAX_NUMBERS];
    int num_count = 0, buf_len = 0;

    // Read characters one-by-one and parse integers
    while (read(fd, &ch, 1) > 0) {
        if (ch >= '0' && ch <= '9') {
            buffer[buf_len++] = ch;  // collect digit
        } else if ((ch == '\n' || ch == ' ') && buf_len > 0) {
            nums[num_count++] = to_int(buffer, buf_len);
            buf_len = 0;
        }
    }

    // Handle last number if file doesn't end with space/newline
    if (buf_len > 0) nums[num_count++] = to_int(buffer, buf_len);
    close(fd); // close the file

    int total = nums[0];  // First number in file = how many values to check
    if (total > MAX_NUMBERS - 1) total = MAX_NUMBERS - 1;

    int ptc[total][2], ctp[total][2]; // Pipes: parent-to-child and child-to-parent
    pid_t pids[total];

    for (int i = 0; i < total; i++) {
        pipe(ptc[i]); // Create pipe: parent to child
        pipe(ctp[i]); // Create pipe: child to parent

        pids[i] = fork(); // Create a child process

        if (pids[i] == 0) {
            // Child process
            close(ptc[i][1]);   // Close write-end from parent
            close(ctp[i][0]);   // Close read-end from parent

            int value;
            read(ptc[i][0], &value, sizeof(int)); // Read number to check
            close(ptc[i][0]);   // Close read-end after reading

            int result = is_prime(value); // Check primality
            struct timespec ts;
            ts.tv_sec = 0;            // seconds
            ts.tv_nsec = 200000000L;  // nanoseconds (200 ms)
            nanosleep(&ts, NULL);

            write(ctp[i][1], &result, sizeof(int)); // Send result back
            close(ctp[i][1]);   // Close write-end after writing
            exit(0);            // Exit child
        }

        // Parent process
        close(ptc[i][0]); // Close read-end for writing
        close(ctp[i][1]); // Close write-end for reading

        write(ptc[i][1], &nums[i + 1], sizeof(int)); // Send number to child
        close(ptc[i][1]); // Close write-end after sending
    }

    // Parent waits for all children and reads results
    for (int i = 0; i < total; i++) {
        int result;
        wait(NULL); // Wait for any child to finish
        read(ctp[i][0], &result, sizeof(int)); // Read result from child
        close(ctp[i][0]); // Close read-end

        // Print the result
        write_int_msg(STDOUT_FILENO, i, nums[i + 1], result);
    }

    return 0;
}
