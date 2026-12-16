#ifndef STUDENT_H
#define STUDENT_H
#include <string>
class Student
{
public:
    std::string w_name, w_groop, w_ocen;
    float w_usp;

    void Wod(std::string name, std::string grop, std::string ocen);
    void Print();
    void Save(std::ostream& out);
    void Menu();
    void AlgorUsp(std::string w_ocen);

    std::string get_name() const { return w_name; }//геттер
    void set_name(std::string name) { w_name = name; }//сеттер
};

#endif // STUDENT_H
