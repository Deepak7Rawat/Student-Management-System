#include<iostream>
#include<mysql.h>

using namespace std;

#define HOST "localhost"
#define USER "root"
#define PASSWORD ""
#define DB "Deepak_Aniket"

MYSQL *conn;

void connectDB();
void addStudent();
void viewStudent();
void deleteStudent();
int main() {
    connectDB();
    int choice;

    while (true) {
        cout << "Student Management System\n";
        cout << "----------------------------\n";
        cout << "1. Add Student\n"
             << "2. View Student\n"
             << "3. Delete Student\n"
             << "4. Exit\n";
        cout << "Enter your choice - ";
        cin >> choice;

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                viewStudent();
                break;
            case 3:
                deleteStudent();
                break;
            case 4:
                return 0;
            default:
                cout << "Invalid Input" << endl;
                break;
        }
    }

    return 0;
}
void connectDB() {
    conn = mysql_init(NULL);
    if (!mysql_real_connect(conn, HOST, USER, PASSWORD, DB, 0, NULL, 0)) {
        cout << "Failed to connect to mysql : " << mysql_error(conn) << endl;
    }
    else {
        cout << "Connected Successfully" << endl;
    }

}
void addStudent() {
    cout << endl << "ADD NEW STUDENT" << endl;
    string name, course;
    int age;
    cout << "Enter name : ";
    cin >> name;
    cout << "Enter Age : ";
    cin >> age;
    cout << "Enter Course Name : ";
    cin >> course;

    char query[400];
    sprintf(query,
        "INSERT INTO STUDENTS(name, age, course) VALUES('%s', '%d', '%s')",
        name.c_str(), age, course.c_str()
    );

    cout << endl;

    if (mysql_query(conn, query)) {
        cout << "Insertion Failed : " << mysql_error(conn) << endl << endl;
    }
    else {
        cout << "Data Added Successfully!" << endl << endl;
    }
}
void viewStudent() {
    cout << endl << "STUDENT DATABASE" << endl << endl;
    cout << "-------------------------------------------------\n";

    if (mysql_query(conn, "SELECT * FROM STUDENTS")) {
        cout << "Query Failed!" << endl;
        return;
    }

    MYSQL_RES *res = mysql_store_result(conn);
    MYSQL_ROW row;

    cout << "ID\tNAME\tAGE\tCOURSE\n";
    cout << "-------------------------------------------------\n";

    while ((row = mysql_fetch_row(res))) {
        cout << row[0] << "\t"
             << row[1] << "\t"
             << row[2] << "\t"
             << row[3] << endl;
    }

    mysql_free_result(res);
    cout << endl << endl;
}
void deleteStudent() {
    cout << endl << "DELETE A RECORD" << endl;
    int id;
    cout << "Enter id : ";
    cin >> id;
    char query[400];

    sprintf(query, "DELETE FROM STUDENTS WHERE ID = %d", id);

    cout << endl;

    if (mysql_query(conn, query)) {
        cout << "Deletion Failed : " << mysql_error(conn) << endl << endl;
    }
    else {
        cout << "Record Deleted Successfully!" << endl << endl;
    }
}
