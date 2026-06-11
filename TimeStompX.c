#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

int main(int argc, char *argv[]){
    if(argc != 3){
        printf("syntax ./TimeStomper malicious.exe target.exe");
        return 1;
    }

    char *malicious_f = argv[1];
    char *target_f = argv[2];

    HANDLE malfile = CreateFileA(
        malicious_f,
        FILE_WRITE_ATTRIBUTES,
        0,
        NULL,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        NULL
    );

    if(malfile == INVALID_HANDLE_VALUE){
        printf("createfileA failed : %lu\n", GetLastError());
        return 1;
    }

    printf("HANDLE = %p\n", (void *)malfile);

        HANDLE tarfile = CreateFileA(
        target_f,
        FILE_READ_ATTRIBUTES,
        FILE_SHARE_READ | FILE_SHARE_WRITE,
        NULL,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        NULL
    );

    if(tarfile == INVALID_HANDLE_VALUE){
        printf("createfileA failed : %lu\n", GetLastError());
        CloseHandle(malfile);
        return 1;
    }

    printf("HANDLE = %p\n", (void *)tarfile);
    FILETIME CreationTime, LastAccessTime, LastWriteTime;
    
    BOOL gettingtime = GetFileTime(
        tarfile,
        &CreationTime,
        &LastAccessTime,
        &LastWriteTime
    );

    if (!gettingtime){
        printf("error getting FILETIME: %lu\n", GetLastError());
        CloseHandle(malfile);
        CloseHandle(tarfile);
        return 1;
    }

    BOOL settingtime = SetFileTime(
        malfile,
        &CreationTime,
        &LastAccessTime,
        &LastWriteTime
    );

    if (!settingtime){
        printf("error setting FILETIME: %lu\n", GetLastError());
        CloseHandle(malfile);
        CloseHandle(tarfile);
        return 1;
    }
    printf("TIME successfully STOMPED!");
    CloseHandle(malfile);
    CloseHandle(tarfile);
}