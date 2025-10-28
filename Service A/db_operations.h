#ifndef DB_OPERATIONS_H
#define DB_OPERATIONS_H

#include "data_read.h"
#include <vector>

void initializeDatabase();
void insertRecordsToDB(const std::vector<Record>& records);
std::vector<std::string> getAvailableCities();
std::vector<Record> getRecords(const std::string &city,
                               const std::string &from,
                               const std::string &to,
                               int limit,
                               int offset);

#endif // DB_OPERATIONS_H