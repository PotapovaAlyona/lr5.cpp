#include <iostream>
#include <string>
#include <locale>
#include "GradeSystem.h"

using namespace std;

// Главная точка входа в консольное приложение системы учёта успеваемости
int main() {
    setlocale(LC_ALL, "Russian");

    // Инициализация системы-посредника (Mediator) и получение единственного экземпляра администратора (Singleton)
    GradeSystem sys;
    Superuser& admin = Superuser::getInstance();

    int roleChoice = -1;
    // Главный цикл выбора роли пользователя и основных действий системы
    while (roleChoice != 0) {
        cout << "\n=========================================\n";
        cout << "     СИСТЕМА УЧЕТА И ВЫСТАВЛЕНИЯ ОЦЕНОК  \n";
        cout << "=========================================\n";
        cout << "Выберите роль для входа:\n";
        cout << "1. Суперпользователь (" << admin.getName() << ")\n";
        cout << "2. Преподаватель\n";
        cout << "3. Студент\n";
        cout << "4. Выгрузить ведомость в файл (grades_report.txt)\n";
        cout << "0. Выход\n";
        cout << "> ";
        if (!(cin >> roleChoice)) break;

        // Ветка меню для Суперпользователя (управление преподавателями, студентами и предметами)
        if (roleChoice == 1) {
            int act = -1;
            while (act != 0) {
                cout << "\n--- Меню Суперпользователя ---\n";
                cout << "1. Добавить преподавателя\n";
                cout << "2. Добавить студента\n";
                cout << "3. Добавить предмет\n";
                cout << "4. Назначить преподавателя на предмет\n";
                cout << "5. Назначить студента на предмет\n";
                cout << "0. Назад\n> ";
                cin >> act;
                cin.ignore();

                if (act == 1) {
                    string name;
                    cout << "Введите ФИО преподавателя: ";
                    getline(cin, name);
                    sys.addTeacher(admin, name);
                } else if (act == 2) {
                    string name;
                    cout << "Введите ФИО студента: ";
                    getline(cin, name);
                    sys.addStudent(admin, name);
                } else if (act == 3) {
                    string name;
                    cout << "Введите название предмета: ";
                    getline(cin, name);
                    sys.addSubjectByAdmin(admin, name);
                } else if (act == 4) {
                    int tId, sId;
                    cout << "Введите ID преподавателя и ID предмета: ";
                    cin >> tId >> sId;
                    sys.assignTeacherToSubject(admin, tId, sId);
                } else if (act == 5) {
                    int stId, sId;
                    cout << "Введите ID студента и ID предмета: ";
                    cin >> stId >> sId;
                    sys.assignStudentToSubject(admin, stId, sId);
                }
            }
        }
        // Ветка меню для Преподавателя (авторизация по ID, создание заданий, проверка и оценивание работ)
        else if (roleChoice == 2) {
            int tId;
            cout << "Введите ваш ID преподавателя: ";
            cin >> tId;
            Teacher* teacher = sys.getTeacher(tId);
            if (!teacher) {
                cout << "[Ошибка] Преподаватель с таким ID не найден!\n";
                continue;
            }
            int act = -1;
            while (act != 0) {
                cout << "\n--- Меню Преподавателя (" << teacher->getName() << ") ---\n";
                cout << "1. Создать предмет (с автопривязкой)\n";
                cout << "2. Назначить другого преподавателя на предмет\n";
                cout << "3. Назначить студента на предмет\n";
                cout << "4. Добавить доклад по предмету\n";
                cout << "5. Добавить лабораторную работу по предмету\n";
                cout << "6. Утвердить регистрацию на доклад\n";
                cout << "7. Оценить доклад (сдано / не сдано)\n";
                cout << "8. Принять (1-10) или отвергнуть лабораторную работу\n";
                cout << "9. Посмотреть оценки всех студентов по предмету\n";
                cout << "0. Назад\n> ";
                cin >> act;
                cin.ignore();

                if (act == 1) {
                    string name;
                    cout << "Название предмета: ";
                    getline(cin, name);
                    sys.addSubjectByTeacher(*teacher, name);
                } else if (act == 2) {
                    int targetId, subjId;
                    cout << "ID преподавателя и ID предмета: ";
                    cin >> targetId >> subjId;
                    sys.assignTeacher(*teacher, targetId, subjId);
                } else if (act == 3) {
                    int stId, subjId;
                    cout << "ID студента и ID предмета: ";
                    cin >> stId >> subjId;
                    sys.assignStudent(*teacher, stId, subjId);
                } else if (act == 4) {
                    int subjId;
                    string topic;
                    cout << "ID предмета: ";
                    cin >> subjId;
                    cin.ignore();
                    cout << "Тема доклада: ";
                    getline(cin, topic);
                    sys.addReport(*teacher, subjId, topic);
                } else if (act == 5) {
                    int subjId;
                    string title;
                    cout << "ID предмета: ";
                    cin >> subjId;
                    cin.ignore();
                    cout << "Название лабораторной работы: ";
                    getline(cin, title);
                    sys.addLabWork(*teacher, subjId, title);
                } else if (act == 6) {
                    int repId;
                    cout << "ID доклада: ";
                    cin >> repId;
                    sys.approveReportRegistration(*teacher, repId);
                } else if (act == 7) {
                    int repId, passed;
                    cout << "ID доклада и результат (1 - сдано, 0 - не сдано): ";
                    cin >> repId >> passed;
                    sys.gradeReport(*teacher, repId, passed == 1);
                } else if (act == 8) {
                    int labId, stId, acc, grade = 0;
                    cout << "ID лабы, ID студента и решение (1 - принять, 0 - отвергнуть): ";
                    cin >> labId >> stId >> acc;
                    if (acc == 1) {
                        cout << "Оценка (от 1 до 10): ";
                        cin >> grade;
                    }
                    sys.gradeLabWork(*teacher, labId, stId, acc == 1, grade);
                } else if (act == 9) {
                    int subjId;
                    cout << "ID предмета: ";
                    cin >> subjId;
                    sys.printSubjectGrades(*teacher, subjId);
                }
            }
        }
        // Ветка меню для Студента (авторизация по ID, запись/отмена докладов, сдача работ и просмотр оценок)
        else if (roleChoice == 3) {
            int stId;
            cout << "Введите ваш ID студента: ";
            cin >> stId;
            Student* student = sys.getStudent(stId);
            if (!student) {
                cout << "[Ошибка] Студент с таким ID не найден!\n";
                continue;
            }
            int act = -1;
            while (act != 0) {
                cout << "\n--- Меню Студента (" << student->getName() << ") ---\n";
                cout << "1. Записаться на доклад\n";
                cout << "2. Отменить запись на доклад\n";
                cout << "3. Сдать доклад\n";
                cout << "4. Сдать лабораторную работу\n";
                cout << "5. Посмотреть свои оценки по всем предметам\n";
                cout << "0. Назад\n> ";
                cin >> act;

                if (act == 1) {
                    int repId;
                    cout << "ID доклада: ";
                    cin >> repId;
                    sys.registerForReport(*student, repId);
                } else if (act == 2) {
                    int repId;
                    cout << "ID доклада: ";
                    cin >> repId;
                    sys.cancelReportRegistration(*student, repId);
                } else if (act == 3) {
                    int repId;
                    cout << "ID доклада: ";
                    cin >> repId;
                    sys.submitReport(*student, repId);
                } else if (act == 4) {
                    int labId;
                    cout << "ID лабораторной работы: ";
                    cin >> labId;
                    sys.submitLabWork(*student, labId);
                } else if (act == 5) {
                    sys.printStudentGrades(*student);
                }
            }
        }
        // Выгрузка итоговой ведомости успеваемости в текстовый файл grades_report.txt
        else if (roleChoice == 4) {
            sys.exportResultsToFile("grades_report.txt");
        }
    }

    return 0;
}
