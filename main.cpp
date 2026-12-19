
#include <iostream>
#include <string>
#include <cstdlib>
#include <fstream>
#include <vector>
#include <windows.h>

#include "storage.h"
#include "recovery.h"
#include "wal.h"

using namespace std;


// ==========================================
// CHILD PROCESS TASK
// ==========================================

// The child process inspects the stored key-value records.

int runWorker() {

    cout << "\n===== CHILD PROCESS =====" << endl;
    cout << "Child process started." << endl;

    // Open the project's storage file.
    ifstream file("data/storage.txt");

    if (!file.is_open()) {
        cout << "Could not open storage file." << endl;
        return 1;
    }

    string key, value;
    int recordCount = 0;

    cout << "\nInspecting stored records..." << endl;

    // Read and display each stored key-value record.
    while (file >> key >> value) {

        cout << "Key: " << key
             << " | Value: " << value << endl;

        recordCount++;
    }

    file.close();

    cout << "\nStorage inspection completed." << endl;
    cout << "Total stored records: " << recordCount << endl;
    cout << "Child process finished." << endl;

    return 0;
}


// ==========================================
// PARENT PROCESS TASK
// ==========================================

// Creates a separate child process and waits for it to finish.
void runWorkerProcess() {

    char executablePath[MAX_PATH];

    DWORD pathLength = GetModuleFileNameA(
        NULL, executablePath, MAX_PATH
    );

    if (pathLength == 0 || pathLength >= MAX_PATH) {
        cout << "Could not locate program executable." << endl;
        return;
    }

    string command = "\"" + string(executablePath) + "\" --worker";

    vector<char> commandLine(command.begin(), command.end());
    commandLine.push_back('\0');

    STARTUPINFOA startupInfo;
    PROCESS_INFORMATION processInfo;

    ZeroMemory(&startupInfo, sizeof(startupInfo));
    ZeroMemory(&processInfo, sizeof(processInfo));

    startupInfo.cb = sizeof(startupInfo);

    cout << "\nCreating child process..." << endl;

    BOOL created = CreateProcessA(
        executablePath,
        &commandLine[0],
        NULL,
        NULL,
        FALSE,
        0,
        NULL,
        NULL,
        &startupInfo,
        &processInfo
    );

    if (!created) {
        cout << "Failed to create child process." << endl;
        cout << "Windows error code: " << GetLastError() << endl;
        return;
    }

    cout << "Child process created successfully!" << endl;
    cout << "Child Process ID: " << processInfo.dwProcessId << endl;

    cout << "\nParent process is waiting for child..." << endl;

    DWORD waitResult = WaitForSingleObject(
        processInfo.hProcess, INFINITE
    );

    if (waitResult == WAIT_OBJECT_0) {

        DWORD exitCode;

        if (GetExitCodeProcess(processInfo.hProcess, &exitCode)) {
            cout << "Child process completed." << endl;
            cout << "Child exit code: " << exitCode << endl;
        } else {
            cout << "Could not retrieve child exit code." << endl;
        }

    } else {
        cout << "Waiting for child process failed." << endl;
    }

    CloseHandle(processInfo.hProcess);
    CloseHandle(processInfo.hThread);

    cout << "Parent process continues execution." << endl;
}


// ==========================================
// MAIN FUNCTION
// ==========================================

int main(int argc, char* argv[]) {

    // Check whether this program was launched as a child process.
    if (argc > 1 && string(argv[1]) == "--worker") {
        return runWorker();
    }

    Storage storage;
    Recovery recovery;

    // Automatically recover the system when the program starts.
    recovery.recover();

    int choice;
    string key, value;

    while (true) {

        cout << "\n===== CRASH RECOVERY DEMO =====" << endl;
        cout << "1. SET value" << endl;
        cout << "2. GET value" << endl;
        cout << "3. DELETE value" << endl;
        cout << "4. UPDATE value" << endl;
        cout << "5. Recover system" << endl;
        cout << "6. Simulate committed crash" << endl;
        cout << "7. Exit" << endl;
        cout << "8. Simulate incomplete transaction" << endl;
        cout << "9. Run child process (Process Management)" << endl;

        cout << "\nEnter choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number." << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }


        // OPTION 1: SET
        if (choice == 1) {

            cout << "Enter key: ";
            cin >> key;

            cout << "Enter value: ";
            cin >> value;

            storage.setValue(key, value);
        }


        // OPTION 2: GET
        else if (choice == 2) {

            cout << "Enter key: ";
            cin >> key;

            cout << "Value: " << storage.getValue(key) << endl;
        }


        // OPTION 3: DELETE
        else if (choice == 3) {

            cout << "Enter key: ";
            cin >> key;

            storage.deleteValue(key);
        }


        // OPTION 4: UPDATE
        else if (choice == 4) {

            cout << "Enter key to update: ";
            cin >> key;

            cout << "Enter new value: ";
            cin >> value;

            storage.updateValue(key, value);
        }


        // OPTION 5: RECOVERY
        else if (choice == 5) {

            recovery.recover();
        }


        // OPTION 6: SIMULATE COMMITTED CRASH
        else if (choice == 6) {

            cout << "\nSimulating committed crash..." << endl;

            WriteAheadLog wal;

            if (!wal.appendRecord("SET crash_demo recovered") ||
                !wal.commitTransaction()) {

                cout << "Could not create crash demonstration record."
                     << endl;
                continue;
            }

            cout << "Transaction committed to WAL." << endl;
            cout << "System crashed before updating storage!" << endl;

            abort();
        }


        // OPTION 7: EXIT
        else if (choice == 7) {

            cout << "Exiting program..." << endl;
            break;
        }


        // OPTION 8: SIMULATE INCOMPLETE TRANSACTION
        else if (choice == 8) {

            cout << "\nSimulating incomplete transaction..." << endl;

            WriteAheadLog wal;

            if (!wal.appendRecord("SET incomplete_demo lost")) {

                cout << "Could not write incomplete transaction."
                     << endl;
                continue;
            }

            cout << "Operation recorded in WAL." << endl;
            cout << "Transaction was NOT committed!" << endl;

            abort();
        }


        // OPTION 9: PROCESS MANAGEMENT
        else if (choice == 9) {

            runWorkerProcess();
        }



        // INVALID OPTION
        else {

            cout << "Invalid choice!" << endl;
        }
    }

    return 0;
}
