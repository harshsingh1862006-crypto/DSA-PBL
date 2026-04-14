
#ifndef DSAPBL_SERVER_H
#define DSAPBL_SERVER_H
#include "backEnd.h"
#include <list>
#include <filesystem>
#include <fstream>
#include <algorithm>

using namespace std;
class server{
    list<backEnd> temp;
    list<backEnd> data;

public:backEnd get(int index) {
        auto it = temp.begin();
        advance(it, index);
        return *it;
    }
public:void add() {
        backEnd bac;
        temp.push_back(bac);
    }
public:void add(const std::string &bname, int bnum) {
        backEnd bac;
        bac.define(bname, bnum);
        temp.push_back(bac);
    }
public:void add(nlohmann::json j) {
        backEnd be;
        be.define(j);
        temp.push_back(be);
    }

public:void del(int index) {
        auto it = temp.begin();
        advance(it, index);
        temp.erase(it);
    }

public:void delRecord(int bookNum) {
        namespace fs = std::filesystem;
        fs::path dir = "stock";
        std::error_code ec;
        fs::create_directories(dir, ec);
        fs::path target = dir / (std::to_string(bookNum) + ".json");
        string filename = target.string();
        if (fs::exists(filename)) {
            fs::remove(filename);
        } else {
            cout << "File does not exist.\n";
        }
    }

public:nlohmann::json getfile(int bookID) {
        namespace fs = std::filesystem;
        nlohmann::json j;
        fs::path dir = "stock";
        std::error_code ec;
        fs::create_directories(dir, ec);
        fs::path target = dir / (to_string(bookID) + ".json");
        std::ifstream data(target);

        if (!data) throw std::runtime_error("Failed to open file: " + target.string());
        data >> j;

        std::ofstream file(target, std::ios::trunc);
        file << j.dump(4);

        return j;
    }

public:void traverse() {
        auto it = temp.begin();
        for (int i=0; i< temp.size();i++) {
            it->printall();
            advance(it,1);
        }
    }
public:void traverseAll() {
        fetchAll();
        auto it = data.begin();
        for (int i=0; i< data.size();i++) {
            it->printall();
            advance(it,1);
        }
    }

public:void upload() {
        auto it = temp.begin();
        for (int i=0; i< temp.size();i++) {
            it->commit();
            this->addStock(it->ID());
            advance(it,1);
        }
        temp.clear();
    }

public:void fetchAll() {
        vector<int> Data = pullStock();
        data.clear();

        for (int i: Data) {
            backEnd bac;
            bac.define(Pull(i));
            this->data.push_back(bac);
        }
    }

public:void addStock(int ID) {
        namespace fs = std::filesystem;
        vector<int> arr = this->pullStock();
        int flag = 0;
        for (int i : arr) {
            if (i == ID) {
                flag += 1;
                cout << "this book is already added!" << "\n";
                return;
            }
        }
        if (flag == 0) {
            nlohmann::json j;
            arr.push_back(ID);
            std::error_code ec;
            if (!fs::exists("stock") && !fs::is_directory("stock")) {
                fs::create_directories("stock", ec);
            }
            fs::path target  = "stock/stock.json";
            std::ifstream open(target);
            open >> j;
            j["Files"] = arr;
            std::ofstream file("stock/stock.json", std::ios::trunc);
            if (!file) throw std::runtime_error("Failed to open file: " + target.string());
            file << j.dump(4);
        }
    }
public:void delStock(int ID) {
        namespace fs = std::filesystem;
        vector<int> arr = this->pullStock();
        int flag = 0;
        for (int i=0;i < sizeof(arr);i++) {
            if (arr[i] == ID) {
                arr.erase(arr.begin() + i);
                break;
            }
        }
        if (flag == 0) {
            nlohmann::json j;
            arr.push_back(ID);
            std::error_code ec;
            if (!fs::exists("stock") && !fs::is_directory("stock")) {
                fs::create_directories("stock", ec);
            }
            fs::path target  = "stock/stock.json";
            std::ifstream open(target);
            open >> j;
            j["Files"] = arr;
            std::ofstream file("stock/stock.json", std::ios::trunc);
            if (!file) throw std::runtime_error("Failed to open file: " + target.string());
            file << j.dump(4);
        }
    }

public:nlohmann::json Pull(int bookNum) {
        namespace fs = std::filesystem;
        nlohmann::json j;
        nlohmann::json k;
        fs::path dir = "stock";
        std::error_code ec;
        fs::create_directories(dir, ec);
        fs::path target = dir / (std::to_string(bookNum) + ".json");
        std::ifstream data(target);

        if (!data) throw std::runtime_error("Failed to open file: " + target.string());
        data >> j;
        k = j;
        std::ofstream file(target, std::ios::trunc);
        file << j.dump(4);

        return k;
    }

public:vector<int> pullStock() {
        namespace fs = std::filesystem;
        nlohmann::json j;
        fs::path dir = "stock";
        std::error_code ec;
        fs::create_directories(dir, ec);
        fs::path target = dir / ("stock.json");
        std::ifstream data(target);

        if (!data) throw std::runtime_error("Failed to open file: " + target.string());
        data >> j;

        std::ofstream file(target, std::ios::trunc);
        file << j.dump(4);

        return j["Files"];
    }

};


#endif //DSAPBL_SERVER_H