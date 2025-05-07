#include "Database.h"

#include <iostream>
#include <mysqlx/xdevapi.h>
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

        //cout << "Connected to MySQL Database Successfully!" << endl;

        // Create Query
        //unique_ptr<PreparedStatement> pstmt(con->prepareStatement("SELECT 'Hello from MySQL!'"));
        //ResultSet* res = pstmt->executeQuery();

        //while (res->next()) {
        //    cout << res->getString(1) << endl;
        //}

        //delete res;  // Free ResultSet

    }
    catch (SQLException& e) {
        std::cout << "ERROR: " << e.what() << endl;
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
        std::cout << "ERROR: " << e.what() << endl;
        return false;
    }

    return true;
}
bool Database::signUp(string user, string pass) {
    try {
        //an updated way to excute SQL queries and connect to database using c++ connecter vesion 8+
        // Connect to database
        mysqlx::Session session("localhost", 33060, "user", "password");
        mysqlx::Schema db = session.getSchema("COMP20121");

        //find the account_id
        mysqlx::Table students = db.getTable("Students");
        auto result = students.select("account_id") // TODO: explain
            .where("student_id = :studentID") 
            .bind("studentID", user)
            .execute();
        if (result.count() == 0) {
            std::cout << "Student not found." << endl;
            return false;
        }
        mysqlx::Row row = result.fetchOne();
        int accID = row[0]; 

        /* updating the username and password into the correct row 
        in the Users table */
        mysqlx::Table users = db.getTable("Users");
        users.update()
            .set("username", user)
            .set("password", pass)
            .where("account_id = :accId")
            .bind("accId", accID)
            .execute();
        session.close();
    }
    catch (const mysqlx::Error& err) {
        std::cerr << "Error: " << err.what() << std::endl;
    }
}

bool Database::isValidStudentID(string studentID) {
    try {
        //an updated way to excute SQL queries and connect to database using c++ connecter vesion 8+
        // Connect to database
        mysqlx::Session session("localhost", 33060, "user", "password");
        mysqlx::Schema db = session.getSchema("COMP20121");

        //searching for the studentID
        mysqlx::Table students = db.getTable("Students");
        auto result = students.select("student_id")
            .where("student_id = :studentID") /* :studentID is a named place holder in sql which
            lets you safely insert a value without manually concatenating strings - prevents
            sql injecttions*/
            .bind("studentID", studentID)
            .execute();
        if (result.count() == 0) {
            std::cout << "Student not found." << endl;
            return false;
        }
    }
    catch (const mysqlx::Error& err) {
        std::cerr << "Error: " << err.what() << std::endl;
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

        std::cout << "Connected to Database Successfully!" << endl;

        // Create Query
        unique_ptr<PreparedStatement> pstmt(con->prepareStatement("SELECT is_admin FROM Users WHERE Username = ? AND Password = ?"));
        pstmt->setString(1, user);
        pstmt->setString(2, pass);

        unique_ptr<sql::ResultSet> res(pstmt->executeQuery());

        if (res->next()) {
            if (res->getInt("is_admin") == 1) {
                std::cout << "verified admin " << endl;

                return true;
            }
        }
        else {
            std::cout << "Invalid username or password." << std::endl;
        }
        
    }
    catch (SQLException& e) {
        std::cout << "ERROR: " << e.what() << endl;
        return false;
    }

    return true;
}

bool Database::enrollStudent(string studentID, string firstname, string surname, string DOB, string year, string course) {
    try {
        //an updated way to excute SQL queries and connect to database using c++ connecter vesion 8+
        // Connect to database
        mysqlx::Session session("localhost", 33060, "user", "password");
        mysqlx::Schema db = session.getSchema("COMP20121");

        //added info into user account table first 
        mysqlx::Table users = db.getTable("Users");
        auto result = users.insert("firstname", "surname", "is_admin", "account_type") // TODO: explain
            .values(firstname, surname, 0, "Student")
            .execute();

        std::cout << "Added user account info:" << std::endl;
        //getting the account_id to increment into the student table
        int accID = result.getAutoIncrementValue(); // returns the last auto incremented value
        
        mysqlx::Table students = db.getTable("Students");
        students.insert("account_id", "student_id", "firstname", "surname", "DOB", "year", "course")
            .values(accID,studentID, firstname, surname, DOB, year, course)
            .execute();
        std::cout << "Added student to database" << endl;

        session.close();
    }
    catch (const mysqlx::Error& err) {
        std::cerr << "Error: " << err.what() << std::endl;
    }
}
bool Database::deleteStudent(string studentID) {
    try {
        //an updated way to excute SQL queries and connect to database using c++ connecter vesion 8+
        // Connect to database
        mysqlx::Session session("localhost", 33060, "user", "password");
        mysqlx::Schema db = session.getSchema("COMP20121");

        //finding the account_id using the student_id
        mysqlx::Table students = db.getTable("Students");
        auto result = students.select("account_id")
            .where("student_id = :sid") /*: sid is a named place holder in sql which
            lets you safely insert a value without manually concatenating strings - prevents
            sql injecttions*/
            .bind("sid", studentID)
            .execute();
        if (result.count() == 0) {
            std::cout << "Student not found." << endl;
            return false;
        }

        int accountID = result.fetchOne()[0];

            
        // removing from the user table 
         db.getTable("Users")
            .remove()
            .where("account_id = :accountID")
            .bind("accountID", accountID)
            .execute();

         std::cout << "User and associated student record deleted successfully (CASCADE)." << endl;

         session.close();
         return true;
    }
    catch (const mysqlx::Error& err) {
        std::cerr << "Error: " << err.what() << std::endl;
    }
}
bool Database::studentSearch(string studentID) {
    //an updated way to excute SQL queries and connect to database using c++ connecter vesion 8+
       // Connect to database
    try{
        mysqlx::Session session("localhost", 33060, "user", "password");
        mysqlx::Schema db = session.getSchema("COMP20121");

        //finding student using their ID
        mysqlx::Table students = db.getTable("Students");
        mysqlx::RowResult result = students
            .select("student_id", "firstname", "surname", "DOB", "year", "course")
            .where("student_id = :id")
            .bind("id", studentID)
            .execute();
        if (result.count() == 0) {
            std::cout << "Student not found." << endl;
            return false;
        }
        else {
            for (mysqlx::Row row : result) {
                std::cout << "ID: " << row[0].get<std::string>() << "\n"
                    << "First Name: " << row[1].get<std::string>() << "\n"
                    << "Surname: " << row[2].get<std::string>() << "\n"
                    << "DOB: " << row[3].get<std::string>() << "\n"
                    << "Year: " << row[4].get<std::string>() << "\n"
                    << "Course: " << row[5].get<std::string>() << std::endl;
            }
        }


     
          session.close();
        return true;
    }
    catch (const mysqlx::Error& err) {
    std::cerr << "Error: " << err.what() << std::endl;
    }
}
bool Database::editStudent(string studentID, string newFirstname, string newSurname, string newDOB, string newYear, string newCourse) {
    try {
        // Connect to MySQL
        mysqlx::Session session("localhost", 33060, "user", "password", "COMP20121");

        // Get schema and table
        mysqlx::Schema db = session.getSchema("COMP20121");
        mysqlx::Table students = db.getTable("Students");

        // updateing the student infor
        mysqlx::Result result = students
            .update()
            .set("firstname", newFirstname)
            .set("surname", newSurname)
            .set("DOB", newDOB)
            .set("year", newYear)
            .set("course", newCourse)
            .where("student_id = :id")
            .bind("id", studentID)
            .execute();

        if (result.getAffectedItemsCount() == 0) {
            std::cout << "No student found with ID: " << studentID << std::endl;
        }
        else {
            std::cout << "Student with ID " << studentID << " updated successfully." << std::endl;
        }

        session.close();
    }
    catch (const mysqlx::Error& err) {
        cerr << "MySQL error: " << err.what() <<endl;
    }
}
bool Database::displayAllStudents() {
    try {
        // Connect to the MySQL database
        mysqlx::Session session("localhost", 33060, "user", "password", "COMP20121");
        mysqlx::Schema db = session.getSchema("COMP20121");
        mysqlx::Table students = db.getTable("Students");

        // Query to get all students
        mysqlx::RowResult result = students
            .select("account_id", "student_id", "firstname", "surname", "DOB", "year",
                "course", "student_group")
            .execute();

        // Print the results
        cout << "Available Students:\n";
        for (mysqlx::Row row : result) {
            int account_id = row[0].get<int>();
            string student_id = row[1].get<string>();
            string firstname = row[2].get<string>();
            string surname = row[3].get<string>();
            string DOB = row[4].get<string>();
            string year = row[5].get<string>();
            string course = row[6].get<string>();
            //string studentGroup = row[7].get<string>();
            cout << "ID: " << account_id <<
                " | StudentID: " << student_id <<
                " | Firstname: " << firstname <<
                " | Surname: " << surname <<
                " | DOB:" << DOB <<
                " | year:" << year <<
                " | course:" << course << endl;
               // " | student_group:" << studentGroup << endl;
        }

        session.close();
    }
    catch (const mysqlx::Error& err) {
        cerr << "MySQL Error: " << err.what() << std::endl;
    }
}

bool Database::registerLecturer(string staffID, string firstname, string surname, string department, string email) {
    try {
        //an updated way to excute SQL queries and connect to database using c++ connecter vesion 8+
        // Connect to database
        mysqlx::Session session("localhost", 33060, "user", "password");
        mysqlx::Schema db = session.getSchema("COMP20121");

        //added info into user account table first 
        mysqlx::Table users = db.getTable("Users");
        auto result = users.insert("firstname", "surname", "is_admin", "account_type") // TODO: explain
            .values(firstname, surname, 0, "Lecturer")
            .execute();

        std::cout << "Added user account info:" << std::endl;
        //getting the account_id to increment into the lecturer table
        int accID = result.getAutoIncrementValue(); // returns the last auto incremented value

        mysqlx::Table students = db.getTable("Lecturer");
        students.insert("account_id", "staff_id", "firstname", "surname", "department", "email")
            .values(accID, staffID, firstname, surname, department, email)
            .execute();
        std::cout << "Added lecturer to database" << endl;

        session.close();
    }
    catch (const mysqlx::Error& err) {
        std::cerr << "Error: " << err.what() << std::endl;
    }
}
bool Database::displayAllStaff() {
    try {
        // Connect to the MySQL database
        mysqlx::Session session("localhost", 33060, "user", "password", "COMP20121");
        mysqlx::Schema db = session.getSchema("COMP20121");
        mysqlx::Table lecturers = db.getTable("Lecturers");

        // Query to get all staff
        mysqlx::RowResult result = lecturers
            .select("account_id", "staff_id", "firstname", "surname", "department", "email")
            .execute();

        // Print the results
        cout << "Available Staff:\n";
        for (mysqlx::Row row : result) {
            int account_id = row[0].get<int>();
            string staff_id = row[1].get<string>();
            string firstname = row[2].get<string>();
            string surname = row[3].get<string>();
            string department = row[4].get<string>();
            string email = row[5].get<string>();
            cout << "ID: " << account_id <<
                " | StaffID: " << staff_id <<
                " | Firstname: " << firstname <<
                " | Surname: " << surname <<
                " | Department:" << department <<
                " | Email:" << email << endl;
        }

        session.close();
    }
    catch (const mysqlx::Error& err) {
        cerr << "MySQL Error: " << err.what() << std::endl;
    }

}
bool Database::deleteStaff(string staffID) {
    try {
        //an updated way to excute SQL queries and connect to database using c++ connecter vesion 8+
        // Connect to database
        mysqlx::Session session("localhost", 33060, "user", "password");
        mysqlx::Schema db = session.getSchema("COMP20121");

        //finding the account_id using the student_id
        mysqlx::Table lecturers = db.getTable("Lecturers");
        auto result = lecturers.select("account_id")
            .where("staff_id = :staffID")
            .bind("staffID", staffID)
            .execute();
        if (result.count() == 0) {
            std::cout << "Staff member not found." << endl;
            return false;
        }

        int accountID = result.fetchOne()[0];


        // removing from the user table 
        db.getTable("Users")
            .remove()
            .where("account_id = :accountID")
            .bind("accountID", accountID)
            .execute();

        std::cout << "User and associated staff record deleted successfully (CASCADE)." << endl;

        session.close();
        return true;
    }
    catch (const mysqlx::Error& err) {
        std::cerr << "Error: " << err.what() << std::endl;
    }
}
bool Database::editStaff(string staffID, string newFirstname, string newSurname, string newDepartment, string newEmail) {
    try {
        // Connect to MySQL
        mysqlx::Session session("localhost", 33060, "user", "password", "COMP20121");

        // Get schema and table
        mysqlx::Schema db = session.getSchema("COMP20121");
        mysqlx::Table students = db.getTable("Students");

        // updateing the student infor
        mysqlx::Result result = students
            .update()
            .set("firstname", newFirstname)
            .set("surname", newSurname)
            .set("department", newDepartment)
            .set("email", newEmail)
              .bind("id", staffID)
            .execute();

        if (result.getAffectedItemsCount() == 0) {
            std::cout << "No staff member found with ID: " << staffID << std::endl;
        }
        else {
            std::cout << "Student with ID " << staffID << " updated successfully." << std::endl;
        }

        session.close();
    }
    catch (const mysqlx::Error& err) {
        std::cerr << "MySQL error: " << err.what() << std::endl;
    }
}


int Database::getListOfCourses() {

}
bool Database::displayCourses() {
    try {
        // Connect to the MySQL database
        mysqlx::Session session("localhost", 33060, "user", "password", "COMP20121");
        mysqlx::Schema db = session.getSchema("COMP20121");
        mysqlx::Table courses = db.getTable("Courses");

        // Query to get all courses
        mysqlx::RowResult result = courses
            .select("course_id", "course_code", "course_name", "course_leader","module_1","module_2","module_3","module_4","module_5","module_6")
            .execute();

        // Print the results
        cout << "Available Courses:\n";
        for (mysqlx::Row row : result) {
            int id = row[0].get<int>();
            string code = row[1].get<string>();
            string name = row[2].get<string>();
            string courseLeader = row[4].get<string>();
            string module1 = row[4].get<string>();
            string module2 = row[5].get<string>();
            string module3 = row[6].get<string>();
            string module4 = row[7].get<string>();
            string module5 = row[8].get<string>();
            string module6 = row[9].get<string>();
            cout << "ID: " << id << " | Code: " << code << " | Name: " << name <<
                " | Course Leader : " << courseLeader <<
                " | Module 1:" << module1 <<
                " | Module 2:" << module2 <<
                " | Module 3:" << module3 <<
                " | Module 4:" << module4 <<
                " | Module 5:" << module5 <<
                " | Module 6:" << module6 << endl;
        }

        session.close();
    }
    catch (const mysqlx::Error& err) {
        cerr << "MySQL Error: " << err.what() << std::endl;
    }
}
bool Database::createCourse(string modules[6], string courseCode, string name, string courseLeader) {
    try {
        //an updated way to excute SQL
        //  queries and connect to database using c++ connecter vesion 8+
        // Connect to database
        mysqlx::Session session("localhost", 33060, "user", "password");
        mysqlx::Schema db = session.getSchema("COMP20121");

       //inserting info into course table in the database:
        mysqlx::Table students = db.getTable("Courses");
        students.insert("course_code", "course_name", "course_leader", "module_1", "module_2", "module_3", "module_4", "module_5", "module_6")
            .values(courseCode, name, courseLeader, modules[0], modules[1], modules[2], modules[3], modules[4], modules[5])
            .execute();
        std::cout << "Added course to database" << endl;

        session.close();
    }
    catch (const mysqlx::Error& err) {
        std::cerr << "Error: " << err.what() << std::endl;
    }
}
int Database::getCourseID(string courseCode) {
    try {
        // Connect to MySQL
        mysqlx::Session session("localhost", 33060, "root", "yourpassword", "COMP20121");

        // Get schema and table
        mysqlx::Schema db = session.getSchema("COMP20121");
        mysqlx::Table courses = db.getTable("Course");

        //finding the course_id using the course_code
        auto result = courses.select("course_id")
            .where("course_code = :courseCode") 
            .bind("courseCode", courseCode)
            .execute();
        if (result.count() == 0) {
            std::cout << "course not found." << endl;
            return false;
        }

        int courseID = result.fetchOne()[0];

        return courseID;
    }
    catch (const mysqlx::Error& err) {
        std::cerr << "MySQL error: " << err.what() << std::endl;
    }
}
bool Database::editCourse(int courseID, string newModules[6], string newCourseCode, string newName, string newCourseLeader) {
    try{
    // Connect to MySQL
    mysqlx::Session session("localhost", 33060, "root", "yourpassword", "COMP20121");

    // Get schema and table
    mysqlx::Schema db = session.getSchema("COMP20121");
    mysqlx::Table courses = db.getTable("Course");

    // updateing the student infor
    mysqlx::Result result = courses
        .update()
        .set("course_code", newCourseCode)
        .set("course_name", newName)
        .set("course_leader", newCourseLeader)
        .set("module_1", newModules[0])
        .set("modlue_2", newModules[1])
        .set("modlue_3", newModules[2])
        .set("modlue_4", newModules[3])
        .set("modlue_5", newModules[4])
        .set("modlue_6", newModules[5])
        .where("course_id = :courseID")
        .bind("courseID", courseID)
        .execute();

    if (result.getAffectedItemsCount() == 0) {
        std::cout << "No course found with ID: " << courseID << std::endl;
    }
    else {
        std::cout << "course with ID " << courseID << " updated successfully." << std::endl;
    }

    session.close();
}
catch (const mysqlx::Error& err) {
    std::cerr << "MySQL error: " << err.what() << std::endl;
}
}
bool Database::deleteCourse(string courseCode) {
    try {
        //an updated way to excute SQL queries and connect to database using c++ connecter vesion 8+
        // Connect to database
        mysqlx::Session session("localhost", 33060, "user", "password");
        mysqlx::Schema db = session.getSchema("COMP20121");

        mysqlx::Table courses = db.getTable("Courses");
        auto result = courses.select("course_code")
            .where("course_code = :courseCode") 
            .bind("courseCode", courseCode)
            .execute();
        if (result.count() == 0) {
            std::cout << "Course not found." << endl;
            return false;
        }

       
         db.getTable("Course")
            .remove()
            .where("course_code = :courseCode")
            .bind("courseCode", courseCode)
            .execute();

        std::cout << "Course was successfully deleted" << endl;

        session.close();
        return true;
    }
    catch (const mysqlx::Error& err) {
        std::cerr << "Error: " << err.what() << std::endl;
    }
}

bool Database::addRoom(string roomNo, string building, string campusName, string roomType) {
    try {
        mysqlx::Session session("localhost", 33060, "user", "password");
        mysqlx::Schema db = session.getSchema("COMP20121");

        //inserting info into campus table in the database:
        mysqlx::Table campus = db.getTable("Campus_info");
        
        campus.insert("room_no", "building", "campus", "room_type")
            .values(roomNo, building, campusName, roomType)
            .execute();

        cout << "Room added successfully." << std::endl;
        return true;

    }
    catch (const mysqlx::Error& err) {
        std::cerr << "Error: " << err.what() << std::endl;
    }
}
bool Database::getRoomID(string roomNo) {
    try {
        // Connect to MySQL
        mysqlx::Session session("localhost", 33060, "root", "yourpassword", "COMP20121");

        // Get schema and table
        mysqlx::Schema db = session.getSchema("COMP20121");
        mysqlx::Table campus = db.getTable("Campus_info");

        //finding the room_id using the room_no
        auto result = campus.select("room_id")
            .where("room_no = :roomNo")
            .bind("roomno", roomNo)
            .execute();
        if (result.count() == 0) {
            std::cout << "room not found." << endl;
            return false;
        }

        int roomID = result.fetchOne()[0];

        return roomID;
    }
    catch (const mysqlx::Error& err) {
        std::cerr << "MySQL error: " << err.what() << std::endl;
    }
}
bool Database::editRoom(int roomID,string newRoomNo, string newBuilding, string newCampusName, string newRoomType) {
    try {
        mysqlx::Session session("localhost", 33060, "user", "password");
        mysqlx::Schema db = session.getSchema("COMP20121");

        //updating room info:
        mysqlx::Table campus = db.getTable("Campus_info");
        mysqlx::Result result = campus
            .update()
            .set("room_no",newRoomNo )
            .set("building", newBuilding)
            .set("campus", newCampusName)
            .set("room_type", newRoomType)
            .where("room_id = :roomID")
            .bind("roomID", roomID)
            .execute();

        
        cout << "Room edited successfully." << std::endl;
        return true;

    }
    catch (const mysqlx::Error& err) {
        std::cerr << "Error: " << err.what() << std::endl;
    }
}
bool Database::deleteRoom(string roomNo) {
    try {
        mysqlx::Session session("localhost", 33060, "user", "password");
        mysqlx::Schema db = session.getSchema("COMP20121");

        //inserting info into campus table in the database:
        mysqlx::Table campus = db.getTable("Campus_info");

        cout << "Room deleted successfully." << std::endl;
        return true;

    }
    catch (const mysqlx::Error& err) {
        std::cerr << "Error: " << err.what() << std::endl;
    }
}
bool Database::displayAllCampusInfo() {
    try {
        // Connect to the MySQL database
        mysqlx::Session session("localhost", 33060, "user", "password", "COMP20121");
        mysqlx::Schema db = session.getSchema("COMP20121");
        mysqlx::Table campus = db.getTable("Campus_info");

        // Query to get all campus
        mysqlx::RowResult result = campus
            .select("room_id", "room_no", "room_type", "building", "campus")
            .execute();

        // Print the results
        cout << "Available Rooms on Campus:\n";
        for (mysqlx::Row row : result) {
            int id = row[0].get<int>();
            string roomID = row[1].get<string>();
            string roomNo = row[2].get<string>();
            string roomType = row[4].get<string>();
            string building = row[4].get<string>();
            string campus = row[5].get<string>();
              cout << "ID: " << id <<
                " | Room No. : " << roomID << 
                " | Room type : " << roomType <<
                " | Building : " << building <<
                " | Campus :" << campus << endl;
        }

        session.close();
    }
    catch (const mysqlx::Error& err) {
        cerr << "MySQL Error: " << err.what() << std::endl;
    }
}
bool Database::displayRoomStatus() {
    try {
        // Connect to the MySQL database
        mysqlx::Session session("localhost", 33060, "user", "password", "COMP20121");
        mysqlx::Schema db = session.getSchema("COMP20121");
        mysqlx::Table roomStatus = db.getTable("Is_Occupied_Timetable");

        // Query to get all courses
        mysqlx::RowResult result = roomStatus
            .select("room_id", "time_slot", "in_use")
            .execute();

        // Print the results
        cout << "Available Rooms:\n";
        for (mysqlx::Row row : result) {
            int roomID = row[0].get<int>();
            string timeSlot = row[1].get<string>();
            string inUse = row[2].get<string>();
             cout << "ID : " << roomID << 
                " | Time Slot : " << timeSlot <<
                " | In Use : " << inUse << endl;
        }

        session.close();
    }
    catch (const mysqlx::Error& err) {
        cerr << "MySQL Error: " << err.what() << std::endl;
    }
}

bool Database::createStudentGroup(string letter) {
    try {
        // Connect to the database
        mysqlx::Session session("localhost", 33060, "user", "password");
        mysqlx::Schema db = session.getSchema("COMP20121");

        // Dynamically create the table name
        string tableName = "Student_group_" + letter;

        // Define the SQL query to create the table
        string createQuery = "CREATE TABLE " + tableName + " ("
            "student_id VARCHAR(100) NULL, "
            "firstname VARCHAR(100) NULL, "
            "surname VARCHAR(100) NULL, "
            "course_code VARCHAR(100) NULL,"
            "student_group VARCHAR(100) NULL";

        // Execute the query to create the table
        session.sql(createQuery).execute();

        cout << "Table " << tableName << " created successfully." << endl;
        return true;
    }
    catch (const mysqlx::Error& err) {
        cerr << "MySQL Error: " << err.what() << endl;
        return false;
    }
}
bool Database::assignStudentToGroup(string tableName,string studentID, string firstname, string surname, string courseCode, string studentGroup) {
    try {
        mysqlx::Session session("localhost", 33060, "user", "password");
        mysqlx::Schema db = session.getSchema("COMP20121");

        //inserting info into campus table in the database:
        mysqlx::Table campus = db.getTable(tableName);

        campus.insert("student_id", "firstName", "surname", "student_group")
            .values(studentID, firstname, surname, studentGroup)
            .execute();

        cout << "student added successfully." << std::endl;
        return true;

    }
    catch (const mysqlx::Error& err) {
        std::cerr << "Error: " << err.what() << std::endl;
    }
}

bool Database::createTimetable(string studentGroup, string classType, string moduleName, string lecturer, string campus, string building, string roomCode, string roomType, string timeSlot, string day) {
    try {
        // Connect to the database
        mysqlx::Session session("localhost", 33060, "user", "password");
        mysqlx::Schema db = session.getSchema("COMP20121");

        // Dynamically create the table name
        string tableName = "TimeTable_" + studentGroup;

        // Define the SQL query to create the table
        string createQuery = "CREATE TABLE " + tableName + " ("
            "class_type VARCHAR(100) NULL, "
            "module VARCHAR(100) NULL, "
            "lecturer VARCHAR(100) NULL, "
            "campus VARCHAR(100) NULL,"
            "building VARCHAR(100) NULL,"
            "room_code VARCHAR(100) NULL,"
            "room_type VARCHAR(100) NULL,"
            "time_slot VARCHAR(100) NULL,"
            "day VARCHAR(100) NULL";

        // Execute the query to create the table
        session.sql(createQuery).execute();

        //inserting timetable
        mysqlx::Table timetable = db.getTable(tableName);

        timetable.insert("class_type", "module", "lecturer", "campus","building","room_code","room_type","time_slot","day")
            .values(classType, moduleName, lecturer, campus,building, roomCode, roomType, timeSlot, day)
            .execute();


        cout << "Table " << tableName << " created successfully." << endl;
        return true;
    }
    catch (const mysqlx::Error& err) {
        cerr << "MySQL Error: " << err.what() << endl;
        return false;
    }
}
bool Database::displayTimetable() {

}
