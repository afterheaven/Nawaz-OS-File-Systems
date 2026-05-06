#include <iostream>
#include <fstream>

using namespace std;

struct Student {
    int id;
    char name[50];
    int age;
};

int main() {
    Student students[5] = {
        {1, "Anna", 20},
        {2, "Beth", 21},
        {3, "Carly", 22},
        {4, "Diamond", 23},
        {5, "Emma", 24}
    };
    
    FILE* file = fopen("students.db", "wb");
    if (!file) {
        cout << "Error opening file!" << endl;
        return 1;
    }
    fwrite(students, sizeof(Student), 5, file);
    fclose(file);
    
    cout << "Students data has been written to students.db" << endl;
    
    return 0;
}