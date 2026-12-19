#ifndef WAL_H
#define WAL_H

#include <string>
#include <vector>

class WriteAheadLog {
public:
    bool appendRecord(const std::string& record);
    bool commitTransaction();

    std::vector<std::string> readRecords();

    bool clearLog();
};

#endif