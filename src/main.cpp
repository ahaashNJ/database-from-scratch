#include <iostream>
#include <fstream>

using namespace std;

struct Human
{
    char name[50];
    int age;
    float height;
};

int main()
{
    const int SIZE = 3;
    Human old_humans[SIZE] = {
        {"John", 20, 178.8},
        {"Matt", 35, 180.3},
        {"Adam", 43, 165.5}
    };

    fstream f;
    f.open("records.dat", ios::out | ios::binary);

    if (f.is_open()){
        f.write(reinterpret_cast<char*>(old_humans), SIZE * sizeof(Human));
        f.close();
    } 
    else
        cout << "ERROR!\n";

    Human new_humans[SIZE];
    f.open("records.dat", ios::in | ios::binary);

    if (f.is_open()){
        f.read(reinterpret_cast<char*>(new_humans), SIZE * sizeof(Human));
        f.close();
    } 
    else
        cout << "ERROR!\n";

    for(Human& human : new_humans)
    {
        cout << human.name << endl;
        cout << human.age << endl;
        cout << human.height << endl;
    }
}