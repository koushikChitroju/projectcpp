#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

class Student {
private:
    string name;
    int rollNo;
    float marks[5];
    float average;
    char grade;

public:
    void input();
    void calculate();
    void display();
    void saveToFile();
    void readFromFile();
};

void Student::input() {
    cout << "Enter student's name: ";
    cin.ignore();
    getline(cin, name);
    cout << "Enter roll number: ";
    cin >> rollNo;
    cout << "Enter marks for 5 subjects:\n";
    for (int i = 0; i < 5; i++) {
        cout << "Subject " << i + 1 << ": ";
        cin >> marks[i];
    }
    calculate();
}

void Student::calculate() {
    float total = 0;
    for (int i = 0; i < 5; i++) {
        total += marks[i];
    }
    average = total / 5;

    if (average >= 90)
        grade = 'A';
    else if (average >= 80)
        grade = 'B';
    else if (average >= 70)
        grade = 'C';
    else if (average >= 60)
        grade = 'D';
    else
        grade = 'F';
}
void Student::display() {
    cout << "\n---- STUDENT REPORT CARD ----\n";
    cout << "Name       : " << name << endl;
    cout << "Roll No    : " << rollNo << endl;
    cout << "Marks      : ";
    for (int i = 0; i < 5; i++) {
        cout << marks[i] << " ";
    }
    cout << "\nAverage    : " << fixed << setprecision(2) << average << endl;
    cout << "Grade      : " << grade << endl;
}

void Student::saveToFile() {
    ofstream file("report_card.txt", ios::app);
    if (file.is_open()) {
        file << name << "," << rollNo;
        for (int i = 0; i < 5; i++) {

            file << "," << marks[i];

        }
        file << "," << average << "," << grade << "\n";

        file.close();
        cout << "✅ Report saved to file.\n";
    } else {
        cout << " Error opening file for writing.\n";
    }
}

void Student::readFromFile() {
    ifstream file("report_card.txt");
    if (file.is_open()) {

        string line;

        cout << "\n----- All Stored Report Cards -----\n";

        while (getline(file, line)) {
            cout << line << endl;
        }
        file.close();
    } else {

        cout << " Error opening file for reading.\n";

    }
}

int main() {
    Student s;
    int choice;

    do {
        cout << "\n--- STUDENT REPORT CARD SYSTEM ---\n";
        cout << "1. Add New Report\n";
        cout << "2. View All Reports\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:

                s.input();
                s.display();
                s.saveToFile();
                break;
            case 2:

                s.readFromFile();
                break;
            case 3:

                cout << "Exiting...\n";
                break;

            default:
                cout << "Invalid choice!\n";

        }

    } while (choice != 3);

    return 0;
}