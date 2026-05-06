#include <iostream>
#include <cstdio>

using namespace std;

struct Student {
    int id;
    char name[50];
    int age;
};

int main() {
    FILE* file = fopen("students.db", "rb");
    Student s;

    fseek(file,2 * sizeof(Student), SEEK_SET); 
    fread(&s, sizeof(Student), 1, file);
    fclose(file);

    cout << "ID: " << s.id 
         << ", Name: " << s.name 
         << ", Age: " << s.age << endl;

    return 0;
}
