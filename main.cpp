#include <iostream>
#include "server.h"
#include "json.hpp"


int main() {
    server S;
    int BookID;
    string BookNam;
    int ID;
    string iname;
    string idate;
    int ch;
    while (true) {
        cout << "1.Issue 2.Add Book 3.Delete Book 4.View Stock 5.Exit" << endl;
        cin >> ch;
        if (ch == 1) {

            cout << "Enter book ID: ";
            cin >> ID;
            cout << "Enter name of the person to whom the book is issued: ";
            cin >> iname;
            cout << "Enter date: ";
            cin>> idate;
            nlohmann::json j = S.Pull(ID);
            j["Issued?"] = true;
            j["Issue Date"] = idate;
            j["Issued To"] = iname;
            S.add(j);
            S.upload();
        }
        else if (ch == 2) {

            cout << "Enter Book ID: ";
            cin >> BookID;
            cout << "Enter Book Name: ";
            cin >> BookNam;
            S.add(BookNam,BookID);
            S.upload();
        }
        else if (ch == 3) {
            S.upload();
            cout << "Enter Book ID: ";
            cin >> BookID;
            S.delRecord(BookID);
            S.delStock(BookID);
        }
        else if (ch == 4) {
            S.upload();
            S.traverseAll();
        }
        else if (ch==5) {
            break;
        }else {
            cout << "Invalid Option!" << "\n";
        }
    }


}