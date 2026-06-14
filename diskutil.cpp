#include <iostream>
#include <windows.h>
#include <vector>
#include <string>
#include <iomanip>

int main() {
    // Set locale to support UTF-8 if needed, though for simple output it might not be strictly necessary
    // but good practice for Windows console.
    setlocale(LC_ALL, ".UTF8");

    wchar_t drives[512];
    DWORD dwSize = GetLogicalDriveStringsW(512, drives);

    if (dwSize == 0) {
        std::cerr << "Failed to get logical drives." << std::endl;
        return 1;
    }

    wchar_t* drive = drives;
    while (*drive) {
        // drive is a null-terminated string like "C:\", "D:\", etc.

        // We only care about fixed drives, but the user might want all. 
        // Let's check drive type.
        UINT type = GetDriveTypeW(drive);

        // For the purpose of this task, let's list all drives that have space info available.
        // Usually FIXED, REMOVABLE, CDROM, NETWORK.

        if (type != DRIVE_UNKNOWN && type != DRIVE_NO_ROOT_DIR) {
            wchar_t volumeName[MAX_PATH];
            DWORD volumeNameSize = MAX_PATH;

            // Get volume label
            if (GetVolumeInformationW(drive, volumeName, MAX_PATH, NULL, NULL, NULL, NULL, 0)) {
                // Volume info obtained
            }
            else {
                wcscpy_s(volumeName, L"Unknown");
            }

            ULARGE_INTEGER freeBytesAvailable, totalBytes, totalFreeBytes;
            if (GetDiskFreeSpaceExW(drive, &freeBytesAvailable, &totalBytes, &totalFreeBytes)) {
                // Print in format: Буква диска | метка диска | свободное место в байтах | всего менста в байтах
                // We need to convert wchar_t to something printable or use wcout.
                // Since we want it fast and simple, let's use std::wcout.

                std::wcout << drive[0] << L": | "
                    << volumeName << L" | "
                    << freeBytesAvailable.QuadPart << L" | "
                    << totalBytes.QuadPart << std::endl;
            }
        }

        drive += wcslen(drive) + 1;
    }

    return 0;
}
