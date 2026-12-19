#include "wal.h"

#include <fstream>

using namespace std;

bool WriteAheadLog::appendRecord(const string& record) {
    ofstream file("data/wal.txt", ios::app);

    if (!file.is_open()) {
        return false;
    }

    file << record << endl;
    file.flush();

    bool success = file.good();

    file.close();

    return success;
}

bool WriteAheadLog::commitTransaction() {
    ofstream file("data/wal.txt", ios::app);

    if (!file.is_open()) {
        return false;
    }

    file << "COMMIT" << endl;
    file.flush();

    bool success = file.good();

    file.close();

    return success;
}

vector<string> WriteAheadLog::readRecords() {
    vector<string> records;

    ifstream file("data/wal.txt");

    string line;

    while (getline(file, line)) {
        if (!line.empty()) {
            records.push_back(line);
        }
    }

    file.close();

    return records;
}

bool WriteAheadLog::clearLog() {
    ofstream file("data/wal.txt", ios::trunc);

    if (!file.is_open()) {
        return false;
    }

    file.close();

    return true;
}