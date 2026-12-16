#include "Student.h"
#include <string>
#include <iostream>
#include <fstream>
using namespace std;
void Student::Wod(std::string name, std::string groop, std::string ocen)
{
    w_name=name;
    w_groop=groop;
    w_ocen=ocen;
}
void Student::Menu()
{
    cout<<">==========================<"<<endl;
    cout<<"            Меню            "<<endl;
    cout<<">==========================<"<<endl;
    cout<<"1-Добавить студента"<<endl;
    cout<<"2-Удалить студента"<<endl;
    cout<<"3-Вывести студентов"<<endl;
    cout<<"4-Вывести хорошистов и отличников"<<endl;
    cout<<"5-Завершение программы"<<endl;
}
void Student::Print()
{
    cout<<"-----------------------------"<<endl;
    cout<<"Студент: "<<w_name<<endl;
    cout<<"Группа: "<<w_groop<<endl;
    cout<<"Оценки: "<<w_ocen<<endl;
    cout<<"Успеваемость: "<<w_usp<<endl;
    cout<<"-----------------------------"<<endl;
}
void Student::Save(ostream& out)
{
    out << w_name<< "\n";   // строка 1: имя
    out << w_groop<< "\n";   // строка 2: группа
    out << w_ocen<< "\n";   // строка 3: оценки
    out << w_usp<< "\n";   // строка 4: успеваемость
}
void Student::AlgorUsp(std::string w_ocen)
{
    w_usp=0;
    for (int i=0;i<5;i++)
    {
        w_usp=w_usp+(w_ocen[i]-'0');
    }
    w_usp=w_usp/5;
}
