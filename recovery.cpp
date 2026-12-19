#include "recovery.h"
#include "wal.h"
#include "storage.h"

#include <iostream>
#include <sstream>
#include <vector>

using namespace std;

void Recovery::recover() {
    WriteAheadLog wal;
    Storage storage;

    vector<string> records = wal.readRecords();
    vector<string> pending;

    cout << "\nStarting crash recovery..." << endl;

    if (records.empty()) {
        cout << "No pending log records found." << endl;
        return;
    }

    // Process the WAL records in their original order.
    for (size_t i = 0; i < records.size(); i++) {

        if (records[i] == "COMMIT") {

            // Apply only operations followed by COMMIT.
            for (size_t j = 0; j < pending.size(); j++) {
                stringstream ss(pending[j]);

                string operation;
                string key;
                string value;

                ss >> operation >> key;

                if (operation == "SET") {
                    ss >> value;

                    if (!ss || !storage.applySet(key, value)) {
                        cout << "Recovery failed while applying SET."
                             << endl;
                        return;
                    }
                }
                else if (operation == "DELETE") {

                    if (!storage.applyDelete(key)) {
                        cout << "Recovery failed while applying DELETE."
                             << endl;
                        return;
                    }
                }
                else {
                    cout << "Invalid operation in WAL." << endl;
                    return;
                }
            }

            // Start collecting the next transaction.
            pending.clear();
        }
        else {
            pending.push_back(records[i]);
        }
    }

    // Any remaining pending operations were never committed.
    if (!pending.empty()) {
        cout << "Incomplete transaction found and ignored." << endl;
    }

    // Clear the log only after successful recovery.
    if (wal.clearLog()) {
        cout << "Recovery process completed!" << endl;
    } else {
        cout << "Recovery completed, but WAL could not be cleared."
             << endl;
    }
}