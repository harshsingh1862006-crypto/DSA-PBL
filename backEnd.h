#ifndef DSAPBL_BACKEND_H
#define DSAPBL_BACKEND_H

#include <iostream>
#include <fstream>
#include "json.hpp"
#include <filesystem>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;
class backEnd {
    std::string bookName;
    int bookNum;
    bool issued;
    std::string issuedTo;
    std::string issueDate;

public:
    backEnd()
        : bookName(), bookNum(0), issued(false), issuedTo(), issueDate() {}

    int ID() {
        return this->bookNum;
    }

    void define(const std::string &bname, int bnum) {
        this->bookName = bname;
        this->bookNum = bnum;
    }
    void define(nlohmann::json j) {
        bookName = j["name"];
        bookNum = j["ID"];
        issued = j["Issued?"];
        issueDate = j["Issue Date"];
        issuedTo = j["Issued To"];
    }

    void defIssue(const std::string &isto, const std::string &date) {
        this->issuedTo = isto;
        this->issueDate = date;
        this->issued = true;
    }

    void commit() {
        namespace fs = std::filesystem;
        nlohmann::json j;
        j["name"] = bookName;
        j["ID"] = bookNum;
        j["Issued?"] = issued;
        j["Issue Date"] = issueDate;
        j["Issued To"] = issuedTo;

        fs::path dir = "stock";
        std::error_code ec;
        if (!fs::exists(dir) && !fs::is_directory(dir)) {
            fs::create_directories(dir, ec);
        }

        fs::path target = dir / (std::to_string(bookNum) + ".json");
        std::ofstream file(target, std::ios::trunc);
        if (!file) throw std::runtime_error("Failed to open file: " + target.string());
        file << j.dump(4);
    }

    void printall(){
        cout << bookName + " " << bookNum << " " << issued << " " << issuedTo << " " << issueDate << "\n";
    }
    nlohmann::json pull() {
        namespace fs = std::filesystem;
        nlohmann::json j;
        fs::path dir = "stock";
        std::error_code ec;
        fs::create_directories(dir, ec);
        fs::path target = dir / (std::to_string(bookNum) + ".json");
        std::ifstream data(target);

        if (!data) throw std::runtime_error("Failed to open file: " + target.string());
        data >> j;

        std::ofstream file(target, std::ios::trunc);
        file << j.dump(4);

        return j;
    }

};


#endif //DSAPBL_BACKEND_H