#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>
#include <unistd.h>

void compare_stats(const char *path) {
    struct stat st, lst;
    // stat follows the link to the target
    stat(path, &st);
    // lstat looks at the link itself
    lstat(path, &lst);

    printf("Path: %-13s | stat Inode: %ld | lstat Inode: %ld", path, (long)st.st_ino, (long)lst.st_ino);
    
    if (st.st_ino != lst.st_ino) {
        printf(" -> DIFFERENT (Symlink detected)\n");
    } else {
        printf(" -> SAME\n");
    }
}

int main() {
    struct stat s1, s2;

    // --- Section 1.3: Open operations ---
    int fd_reg = open("test.txt", O_CREAT | O_RDWR, 0644);
    int fd_dir = open(".", O_RDONLY);
    int fd_link = open("link_to_test", O_RDONLY);
    
    // Question 4: Opening the same file twice
    int fd1 = open("test.txt", O_RDONLY);
    int fd2 = open("test.txt", O_RDONLY);

    // --- Section 1.4: i-node observation ---
    // Use fstat to get info from a File Descriptor
    fstat(fd1, &s1);
    fstat(fd2, &s2);

    printf("--- Question 4: Double Open i-nodes ---\n");
    printf("First Open  | FD: %d | i-node: %ld\n", fd1, (long)s1.st_ino);
    printf("Second Open | FD: %d | i-node: %ld\n", fd2, (long)s2.st_ino);

    printf("\n--- Question 3: stat vs lstat ---\n");
    compare_stats("test.txt");     // Standard file
    compare_stats(".");            // Directory
    compare_stats("link_to_test"); // Symbolic link
    compare_stats("hard_link");    // Hard link (must exist)

    close(fd_reg); close(fd_dir); close(fd_link);
    close(fd1); close(fd2);
    return 0;
}