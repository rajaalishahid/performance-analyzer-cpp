#include <windows.h>
#include <pdh.h>
#include <pdhmsg.h>
#include <iostream>
#include <fstream>
#include <iomanip>

#pragma comment(lib, "pdh.lib")

using namespace std;

// -------------------- CPU MONITOR --------------------
double getCPUUsage() {
    static PDH_HQUERY cpuQuery;
    static PDH_HCOUNTER cpuTotal;
    static bool initialized = false;

    if (!initialized) {
        PdhOpenQuery(NULL, NULL, &cpuQuery);
        PdhAddCounter(cpuQuery, L"\\Processor(_Total)\\% Processor Time", NULL, &cpuTotal);
        PdhCollectQueryData(cpuQuery);
        initialized = true;
        Sleep(1000);
    }

    PDH_FMT_COUNTERVALUE counterVal;
    PdhCollectQueryData(cpuQuery);
    PdhGetFormattedCounterValue(cpuTotal, PDH_FMT_DOUBLE, NULL, &counterVal);

    return counterVal.doubleValue;
}

// -------------------- RAM MONITOR --------------------
double getRAMUsage() {
    MEMORYSTATUSEX memInfo;
    memInfo.dwLength = sizeof(MEMORYSTATUSEX);
    GlobalMemoryStatusEx(&memInfo);
    return memInfo.dwMemoryLoad;
}

// -------------------- DISK MONITOR --------------------
double getDiskUsage() {
    ULARGE_INTEGER freeBytesAvailable, totalNumberOfBytes, totalNumberOfFreeBytes;

    GetDiskFreeSpaceEx(L"C:\\", &freeBytesAvailable, &totalNumberOfBytes, &totalNumberOfFreeBytes);

    double used = (double)(totalNumberOfBytes.QuadPart - totalNumberOfFreeBytes.QuadPart);
    double total = (double)totalNumberOfBytes.QuadPart;

    return (used / total) * 100.0;
}

// -------------------- STATUS CHECK --------------------
string checkStatus(double value) {
    if (value < 70)
        return "Normal";
    else if (value < 90)
        return "Warning";
    else
        return "CRITICAL";
}

// -------------------- LOGGING --------------------
void logReport(double cpu, double ram, double disk) {
    ofstream file("hardware_report.txt", ios::app);

    SYSTEMTIME time;
    GetLocalTime(&time);

    file << "[" << time.wDay << "/"
        << time.wMonth << "/"
        << time.wYear << " "
        << time.wHour << ":"
        << time.wMinute << "] ";

    file << "CPU: " << fixed << setprecision(2) << cpu << "%, ";
    file << "RAM: " << ram << "%, ";
    file << "Disk: " << disk << "%\n";

    file.close();
}

// -------------------- MAIN --------------------
int main() {

    while (true) {

        system("cls");

        double cpu = getCPUUsage();
        double ram = getRAMUsage();
        double disk = getDiskUsage();

        cout << "=====================================\n";
        cout << "     HARDWARE HEALTH MONITOR\n";
        cout << "=====================================\n\n";

        cout << fixed << setprecision(2);

        cout << "CPU Usage   : " << cpu << "%   -> " << checkStatus(cpu) << endl;
        cout << "RAM Usage   : " << ram << "%   -> " << checkStatus(ram) << endl;
        cout << "Disk Usage  : " << disk << "%   -> " << checkStatus(disk) << endl;

        // Alert System
        if (cpu > 90 || ram > 90 || disk > 95) {
            cout << "\n!!! SYSTEM ALERT: CRITICAL RESOURCE USAGE !!!\n";
            Beep(1000, 500);
        }

        logReport(cpu, ram, disk);

        Sleep(2000); // refresh every 2 seconds
    }

    return 0;
}
