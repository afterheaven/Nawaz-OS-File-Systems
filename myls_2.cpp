#include <iostream>
#include <string>
#include <iomanip>
//#include <stdlib.h> // For free()
#include <cstring>

// fix so pwd works
#ifdef _WIN32
#include <direct.h>
#define getcwd _getcwd
#else
#include <unistd.h>
#include <pwd.h>
#endif

#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>

using namespace std;

// function to sort an array of string of some size.
void sort(string n[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (n[j] > n[j+1]) {
                string temp = n[j];
                n[j] = n[j+1];
                n[j+1] = temp;
            }
        }
    }
}

// function to get permission from mode
string formatPermissions(mode_t mode) { // fixed typo
    string perms(10, '-');

    if (mode & S_IRUSR) perms[0] = 'r';
    if (mode & S_IWUSR) perms[1] = 'w';
    if (mode & S_IXUSR) perms[2] = 'x';
    if (mode & S_IRGRP) perms[3] = 'r';
    if (mode & S_IWGRP) perms[4] = 'w';
    if (mode & S_IXGRP) perms[5] = 'x';
    if (mode & S_IROTH) perms[6] = 'r';
    if (mode & S_IWOTH) perms[7] = 'w';
    if (mode & S_IXOTH) perms[8] = 'x';

    return perms;
}

// function to return "[DIR]     ", "[SYMLNK]  ", "[FILE]    ", "[OTHER]   "
// based on the mode
string fileType(mode_t mode) {
    if (S_ISDIR(mode)) return "[DIR]     ";
#if defined(S_ISLNK)
    if (S_ISLNK(mode)) return "[SYMLNK]  ";
#endif
    if (S_ISREG(mode)) return "[FILE]    ";
    return "[OTHER]   ";
}

// function to format time as [Month name] [day] [hour]:[min]
string formatTime(time_t t) {
    char buffer[20];
    struct tm * timeinfo = localtime(&t);
    strftime(buffer, sizeof(buffer), "%b %d %H:%M", timeinfo);
    return string(buffer);
}

int main() {
    char cwd[256];
    string names[256];
    string user_cmd;
    while (1) {
        getcwd(cwd, sizeof(cwd));
        cout << endl << cwd << "> ";

        getline(cin, user_cmd);

        if (user_cmd.substr(0, 2) == "ls") {
            DIR * dir = opendir(cwd);
            if (!dir) {
                cout << "Error opening directory " << cwd << endl;
                continue;
            }

            struct dirent * dir_entry;
            int i = 0;
            bool long_format = (user_cmd == "ls -l" || user_cmd == "ls -la" || user_cmd == "ls -al");
            bool show_all = (user_cmd == "ls -a" || user_cmd == "ls -la" || user_cmd == "ls -al");

            while ((dir_entry = readdir(dir)) != 0 && i < 256) {
                string current_name = dir_entry->d_name;
                if (!show_all && current_name[0] == '.') continue;
                names[i++] = current_name;
            }
            closedir(dir);

            sort(names, i);

            // display directory files
            for (int j = 0; j < i; j++) {
                if (long_format) {
                    struct stat file_stat;

#ifdef _WIN32
                    if (stat(names[j].c_str(), &file_stat) == 0) {
                        string owner = "unknown";
#else
                    if (lstat(names[j].c_str(), &file_stat) == 0) {
                        struct passwd *pw = getpwuid(file_stat.st_uid);
                        string owner = pw ? pw->pw_name : "unknown";
#endif
                        cout << fileType(file_stat.st_mode) << " "
                             << formatPermissions(file_stat.st_mode) << " "
                             << file_stat.st_nlink << " "
                             << setw(8) << owner << " "
                             << formatTime(file_stat.st_mtime) << " "
                             << file_stat.st_ino << " "
                             << names[j] << endl;
                    }
                } else {
                    cout << names[j] << "  ";
                    if ((j + 1) % 5 == 0) cout << endl;
                }
            }
            cout << endl;
        }
    }
    return 0;
}