#ifndef STORAGE_H
#define STORAGE_H

#include <string>

class Storage {
public:
    void setValue(const std::string& key, const std::string& value);
    void updateValue(const std::string& key, const std::string& value);
    std::string getValue(const std::string& key);
    void deleteValue(const std::string& key);

    // These functions apply operations during recovery.
    bool applySet(const std::string& key, const std::string& value);
    bool applyDelete(const std::string& key);

private:
    bool saveData(const std::string& key,
                  const std::string& value,
                  bool deleteKey);
};

#endif