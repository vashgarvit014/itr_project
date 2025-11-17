#ifndef DATA_HANDLER_H
#define DATA_HANDLER_H

#include <string>
#include <vector>
#include <fstream>
#include <filesystem>
#include <nlohmann/json.hpp>
#include "book.h"
#include "user.h"
#include "transaction.h"

using json = nlohmann::json;
namespace fs = std::filesystem;

class DataHandler {
private:
    std::string dataDir;
    BookManager* bookManager;
    UserManager* userManager;
    TransactionManager* transactionManager;

public:
    DataHandler(BookManager* bm, UserManager* um, TransactionManager* tm, const std::string& dir = "data");
    ~DataHandler();

    bool loadData();
    bool saveData();
    void createDataDirectory();
};

#endif // DATA_HANDLER_H