#include "storage.h"
#include "wal.h"

#include <iostream>
#include <fstream>
#include <map>
#include <cstdio>

using namespace std;

bool Storage::saveData(const string& key,
                       const string& value,
                       bool deleteKey) {
    map<string, string> data;

    // Load existing data.
    ifstream input("data/storage.txt");

    string storedKey, storedValue;

    while (input >> storedKey >> storedValue) {
        data[storedKey] = storedValue;
    }

    input.close();

    // Apply the requested operation in memory.
    if (deleteKey) {
        data.erase(key);
    } else {
        data[key] = value;
    }

    // Write updated data to a temporary file.
    ofstream output("data/temp.txt");

    if (!output.is_open()) {
        cout << "Error: Could not create temporary storage file."
             << endl;
        return false;
    }

    map<string, string>::iterator it;

    for (it = data.begin(); it != data.end(); ++it) {
        output << it->first << " " << it->second << endl;
    }

    output.close();

    if (!output) {
        cout << "Error: Could not write storage data." << endl;
        return false;
    }

    // Replace the old storage file.
    remove("data/storage.txt");

    if (rename("data/temp.txt", "data/storage.txt") != 0) {
        cout << "Error: Could not replace storage file." << endl;
        return false;
    }

    return true;
}

bool Storage::applySet(const string& key, const string& value) {
    return saveData(key, value, false);
}

bool Storage::applyDelete(const string& key) {
    return saveData(key, "", true);
}

void Storage::setValue(const string& key, const string& value) {
    WriteAheadLog wal;

    // Record the operation before changing storage.
    if (!wal.appendRecord("SET " + key + " " + value)) {
        cout << "Could not write operation to WAL." << endl;
        return;
    }

    if (!wal.commitTransaction()) {
        cout << "Could not commit transaction." << endl;
        return;
    }

    if (applySet(key, value)) {
        cout << "Value stored successfully!" << endl;
    } else {
        cout << "Operation committed. Recovery may be needed."
             << endl;
    }
}

void Storage::updateValue(const string& key, const string& value) {
    if (getValue(key) == "Key not found!") {
        cout << "Key does not exist. Update cancelled." << endl;
        return;
    }

    setValue(key, value);
}

string Storage::getValue(const string& key) {
    ifstream file("data/storage.txt");

    string storedKey, storedValue;

    while (file >> storedKey >> storedValue) {
        if (storedKey == key) {
            file.close();
            return storedValue;
        }
    }

    file.close();
    return "Key not found!";
}

void Storage::deleteValue(const string& key) {
    if (getValue(key) == "Key not found!") {
        cout << "Key does not exist." << endl;
        return;
    }

    WriteAheadLog wal;

    if (!wal.appendRecord("DELETE " + key)) {
        cout << "Could not write operation to WAL." << endl;
        return;
    }

    if (!wal.commitTransaction()) {
        cout << "Could not commit transaction." << endl;
        return;
    }

    if (applyDelete(key)) {
        cout << "Delete operation completed!" << endl;
    } else {
        cout << "Operation committed. Recovery may be needed."
             << endl;
    }
}