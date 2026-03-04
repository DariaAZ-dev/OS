#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/stat.h>
#include <pwd.h>
#include <grp.h>
#include <time.h>

int main(int argc, char *argv[])
{
    DIR *dirp;
    struct dirent *dptr;
    struct stat st;

    // If no argument → current directory
    char *dirname;
    if (argc > 1)
        dirname = argv[1];
    else
        dirname = ".";

    dirp = opendir(dirname);

    if (dirp == NULL) {
        printf("Error opening directory\n");
        return -1;
    }

    while ((dptr = readdir(dirp)) != NULL) {
        char path[1024];
        sprintf(path, "%s/%s", dirname, dptr->d_name);
        if (lstat(path, &st) == -1) {
            perror("lstat");
            continue;
        }
        struct passwd *pw = getpwuid(st.st_uid);
        struct group  *gr = getgrgid(st.st_gid);
        char *time_str = ctime(&st.st_mtime);

        if (S_ISDIR(st.st_mode)) printf("d");
        else if (S_ISLNK(st.st_mode)) printf("l");
        else printf("-");
        printf((st.st_mode & S_IRUSR) ? "r" : "-");
        printf((st.st_mode & S_IWUSR) ? "w" : "-");
        printf((st.st_mode & S_IXUSR) ? "x" : "-");
        printf((st.st_mode & S_IRGRP) ? "r" : "-");
        printf((st.st_mode & S_IWGRP) ? "w" : "-");
        printf((st.st_mode & S_IXGRP) ? "x" : "-");
        printf((st.st_mode & S_IROTH) ? "r" : "-");
        printf((st.st_mode & S_IWOTH) ? "w" : "-");
        printf((st.st_mode & S_IXOTH) ? "x " : "- ");
        // Number of links
        printf("%2lu ", st.st_nlink);

        // Owner and group
        printf("%s %s ", pw ? pw->pw_name : "?", gr ? gr->gr_name : "?");

        // File size
        printf("%5ld ", st.st_size);

        // Time
        printf("%.12s ", time_str + 4);

        // File name
        printf("%s\n", dptr->d_name);
    }

    closedir(dirp);

    return 0;
}