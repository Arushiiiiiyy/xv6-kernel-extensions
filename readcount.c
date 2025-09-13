#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fcntl.h"

int main(void) {
    // 1. Call getreadcount() first
    int initial_count = getreadcount();
    printf("Initial read count: %d\n", initial_count);

    // 2. Read 100 bytes from a file
    char buf[100];
    int fd = open("testfile.txt", O_CREATE | O_WRONLY);
    if (fd < 0) {
        printf("Error creating test file\n");
        exit(1);
    }
    write(fd, "writing 100 bytes for the read test.................................................................", 100);
    close(fd);

    fd = open("testfile.txt", O_RDONLY);
    if (fd < 0) {
        printf("Error opening test file for reading\n");
        exit(1);
    }

    printf("Reading 100 bytes from testfile.txt...\n");
    int n = read(fd, buf, sizeof(buf));
    if (n < 0) {
        printf("Error reading from file\n");
        exit(1);
    }
    close(fd);
    unlink("testfile.txt"); // Clean up the file

    // 3. Call getreadcount() again and verify
    int final_count = getreadcount();
    printf("Final read count: %d\n", final_count);
    printf("Bytes read during this program: %d\n", final_count - initial_count);

    if ((final_count - initial_count) >= 100) {
        printf("SUCCESS: Read count increased by at least 100 bytes!\n");
    } else {
        printf("FAILURE: Read count did not increase as expected.\n");
    }

    exit(0);
}