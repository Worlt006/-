#include <iostream>
#include <Student.h>
#include <windows.h>
#include <clocale>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

int main()
{
    setlocale(LC_ALL, "Russian");
    SetConsoleCP(1251);        // кодировка ввода (Windows-1251)
    SetConsoleOutputCP(1251);  // кодировка вывода

    ofstream Fin;//файл ввода
    ifstream Fon;//файл вывода,один и тот же
    vector<Student> students;//временный буфер
    vector<string> students2;//временный буфер сортировки
    string a,b,c, st, usp, target,t;//a,b,c - вводимые данные: имя,группа,оценки;usp - успеваемость;st-получение имени через геттер для удаления;
                                  //target-имя для удаления; t-временая строка.
    string oc, temp, line;//oc -оценки итог;  temp-общее число строк в файле; line -запомнить строку
    int x1=1,x2=1;//переменные циклов;
    int s, chot=0;
    Student stud;//класс
    Fin.open("C:/Users/User/OneDrive/Desktop/ООП/Самостоятельная/Fin.txt", ios_base::app);//открытие фалов для записи
    Fon.open("C:/Users/User/OneDrive/Desktop/ООП/Самостоятельная/Fin.txt");//открытие файла для вывода
    if (Fin)
    {
        while (x1==1)
        {
            Fon.clear();
            Fon.close();
            Fon.open("C:/Users/User/OneDrive/Desktop/ООП/Самостоятельная/Fin.txt");
            chot=0;
            while (getline(Fon, temp))//цыкл проверки заполненности
            {
                chot++;
            }
            chot=chot/4;
            stud.Menu();
            cout<<endl;
            cout<<"Введенно студентов: "<<chot<<endl;
            cout<<"-> ";
            cin>>s;
            if (s==1)
            {
                if (chot<4)
                {
                    cin.ignore();
                    cout<<"Фамилия и инициаллы - ";
                    getline(cin, a);
                    cout<<endl;
                    cout<<"Учебная группа - ";
                    cin>>b;
                    cout<<endl;
                    cout<<"Оценки (5-ть штук) - ";
                    while (x2==1)
                    {
                        for (int i=1;i<6;i++)
                        {
                            cin>>oc;
                            if (oc=="1" || oc=="2" || oc=="3" || oc=="4" || oc=="5")
                            {
                                c=c+oc;
                                oc="";
                                x2=0;
                            }
                            else
                            {
                                cout<<"Ошибка! Введите оценки из 5-ти бальной системы оценивания!"<<endl;
                                cout<<"Повторите ввод"<<endl;
                                c="";
                                i=0;
                                x2=1;
                                break;
                            }
                        }
                    }
                    chot=chot+1;
                    stud.AlgorUsp(c);
                    stud.Wod(a,b,c);
                    stud.Print();
                    stud.Save(Fin);
                    Fin.flush();//принудительный сброс в файл(
                    if (Fin.eof())
                    {
                        cout<<"Данные закончились";
                    }
                }
                else
                {
                    cout<<"Студентов 10-ть"<<endl;
                }
            }
            else if (s==2)
            {
                st = stud.get_name();//геттер-прдоставление доступа
                Fin.flush();
                Fin.close();
                if (Fon.is_open())
                {
                    Fon.clear();
                    Fon.close();
                    Fon.open("C:/Users/User/OneDrive/Desktop/ООП/Самостоятельная/Fin.txt");
                    while (true)
                    {
                        if (!getline(Fon, a))  break;
                        if (!getline(Fon, b)) break;
                        if (!getline(Fon, c))  break;
                        if (!getline(Fon, usp)) break;
                        Student s;
                        s.Wod(a,b,c);   // заполняем поля
                        s.AlgorUsp(c);           // пересчитываем средний балл
                        students.push_back(s);
                    }
                }
                // --- спрашиваем фамилию ---
                cin.ignore();
                cout << "Фамилия студента для удаления: ";
                getline(cin, target);
                stud.set_name(target);//реализация сеттера
                bool found = false;
                for (int i = 0; i < (int)students.size(); i++)
                {
                    if (students[i].get_name() == target)   // <-- вот зачем геттер
                    {
                        students.erase(students.begin() + i);
                        found = true;
                        break;
                    }
                }

                if (!found)
                {
                    cout << "Студент \"" << target << "\" не найден.\n";
                }
                else
                {
                    // --- перезаписываем файл целиком---
                    Fin.open("C:/Users/User/OneDrive/Desktop/ООП/Самостоятельная/Fin.txt");
                    for (int i = 0; i < (int)students.size(); i++)
                    {
                        students[i].Save(Fin);
                    }
                    Fin.flush();
                    Fin.close();
                    cout << "Студент удалён, файл перезаписан.\n";
                }
                Fin.open("C:/Users/User/OneDrive/Desktop/ООП/Самостоятельная/Fin.txt", ios_base::app);
            }
            else if (s==3)
            {
                Fon.clear();
                Fon.close();
                Fon.open("C:/Users/User/OneDrive/Desktop/ООП/Самостоятельная/Fin.txt");
                if (Fon.is_open())
                {
                    students2.clear();
                    while (getline(Fon, temp))//убрать пробелы
                    {
                        if (!temp.empty())
                        {
                            students2.push_back(temp);
                        }
                    }
                }
                Fon.close();
                chot=0;
                chot = students2.size()/4;//считаем по векору
                if (chot==0)
                {
                    cout<<"Список пуст, введите студентов (пункт 1)."<<endl;
                }
                else
                {
                    for (int i=0;i<chot-1;i++)//сортировка пузырьком
                    {
                        for (int j=0;j<chot-1-i;j++)
                        {
                            if (stof(students2[j*4+3])>stof(students2[(j+1)*4+3]))
                            {
                                for (int k = 0; k < 4; k++)
                                {
                                    t = students2[j*4+k];
                                    students2[j*4+k]=students2[(j+1)*4+k];
                                    students2[(j+1)*4+k]=t;
                                }
                            }
                        }
                    }
                }
                cout << ">=======--------------------------\n";
                for (int i = 0; i < (int)students2.size(); i=i+4)
                {
                    cout<<"Студент: ";
                    cout << students2[i] << endl;
                    cout<<"Группа: ";
                    cout << students2[i+1] << endl;
                    cout<<"Оценки: ";
                    cout << students2[i+2] << endl;
                    cout<<"Успеваемость: ";
                    cout << students2[i+3] << endl;
                    cout << ">=======--------------------------\n";
                }
                cout<<endl;
            }
            else if (s==4)
            {
                cout<<endl;
                cout<<"Наши хорошисты/отличники!!!"<<endl;
                Fon.clear();
                Fon.close();
                Fon.open("C:/Users/User/OneDrive/Desktop/ООП/Самостоятельная/Fin.txt");
                int l=0;
                string line1,line2,line3;
                line="";
                while (getline(Fon,line))
                {
                    l=l+1;
                    if (l==1) {line1=line;}
                    if (l==2) {line2=line;}
                    if (l==3) {line3=line;}
                    if (l==4)
                    {
                        int kol=0;
                        for (int i=1;i<6;i++)
                        {
                            if (line3[i]!='3' && line3[i]!='2' && line3[i]!='1')
                            {
                                kol=kol+1;
                            }
                        }
                        if (kol==5)
                        {
                            cout << ">=======--------------------------\n";
                            cout<<"Студент: "<<line1<<endl;
                            cout<<"Группа: "<<line2<<endl;
                            cout<<"Отметки: "<<line3<<endl;
                            cout << ">=======--------------------------\n";
                        }
                        kol=0;
                        l=0;
                        line1="";
                        line2="";
                        line3="";
                        line="";
                    }
                }
            }
            else if (s==5)
            {
                x1=0;
                cout<<endl;
                cout<<"Завершение программы, до новых встреч!!! *машет рукой*";
                cout<<endl;
            }
            else
            {
                cout<<"Неизвестная комнада, повторите ввод!"<<endl;
                cout<<endl;
            }
        }
    }
    else
    {
        cout<<"Ошибка открытия файла <Ввода>!"<<endl;
    }
    Fin.close();
    Fon.close();
    return 0;
}
