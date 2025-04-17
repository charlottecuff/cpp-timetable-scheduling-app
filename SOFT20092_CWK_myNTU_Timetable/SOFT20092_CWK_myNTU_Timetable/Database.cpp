#include "Database.h"

#include <iostream>
#include <mysql_driver.h>
#include <mysql_connection.h>
#include <cppconn/prepared_statement.h>
#include <windows.h>  // For Sleep()

using namespace std;
using namespace sql;

Database::Database() {
}
Database::~Database() {
}

int Database::connectToDatabase() {
    try {
        // Create MySQL Driver Instance
        mysql::MySQL_Driver* driver = mysql::get_mysql_driver_instance();

        // Connect to the MySQL Docker Container
        unique_ptr<Connection> con(driver->connect("tcp://localhost:3306", "user", "password"));

        // Select Database
        con->setSchema("COMP20121");

        cout << "Connected to MySQL Database Successfully!" << endl;

        // Create Query
        unique_ptr<PreparedStatement> pstmt(con->prepareStatement("SELECT 'Hello from MySQL!'"));
        ResultSet* res = pstmt->executeQuery();

        while (res->next()) {
            cout << res->getString(1) << endl;
        }

        delete res;  // Free ResultSet

    }
    catch (SQLException& e) {
        cout << "ERROR: " << e.what() << endl;
        return 1;
    }

    return 0;
}

bool Database::userLogin(string user, string pass) {
    try {
        // Create MySQL Driver Instance
        mysql::MySQL_Driver* driver = mysql::get_mysql_driver_instance();

        // Connect to the MySQL Docker Container
        unique_ptr<Connection> con(driver->connect("tcp://localhost:3306", "user", "password"));

        // Select Database
        con->setSchema("COMP20121");

        //cout << "Connected to Database Successfully!" << endl;
        std::cout << "CHECKING CREDENTIALS PLEASE WAIT ..." << std::endl;
        Sleep(3000);
        // Create Query
        unique_ptr<PreparedStatement> pstmt(con->prepareStatement("SELECT * FROM Users WHERE Username = ? AND Password = ?"));
        pstmt->setString(1, user);
        pstmt->setString(2, pass);

        unique_ptr<sql::ResultSet> res(pstmt->executeQuery());
        
        if (res->next()) {
            std::cout << "Login successful!" << std::endl;
            Sleep(1000);
        }
        else {
            std::cout << "Invalid username or password." << std::endl;
            return false;
        }
    }
    catch (SQLException& e) {
        cout << "ERROR: " << e.what() << endl;
        return false;
    }

    return true;
}

bool Database::isAdmin(string user, string pass) {
    try {
        // Create MySQL Driver Instance
        mysql::MySQL_Driver* driver = mysql::get_mysql_driver_instance();

        // Connect to the MySQL Docker Container
        unique_ptr<Connection> con(driver->connect("tcp://localhost:3306", "user", "password"));

        // Select Database
        con->setSchema("COMP20121");

        cout << "Connected to Database Successfully!" << endl;

        // Create Query
        unique_ptr<PreparedStatement> pstmt(con->prepareStatement("SELECT is_admin FROM Users WHERE Username = ? AND Password = ?"));
        pstmt->setString(1, user);
        pstmt->setString(2, pass);

        unique_ptr<sql::ResultSet> res(pstmt->executeQuery());

        if (res->next()) {
            if (res->getInt("is_admin") == 1) {
                cout << "verified admin " << endl;

                return true;
            }
        }
        else {
            std::cout << "Invalid username or password." << std::endl;
        }
        
    }
    catch (SQLException& e) {
        cout << "ERROR: " << e.what() << endl;
        return false;
    }

    return true;
}

//bool Data::