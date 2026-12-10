#ifndef GRADE_SYSTEM_H
#define GRADE_SYSTEM_H

#include <vector>
#include <string>
#include "Users.h"
#include "Models.h"

// Класс-посредник (паттерн Mediator), управляющий пользователями, предметами, докладами, лабами и оценками
class GradeSystem {
private:
    std::vector<Teacher*> teachers;
    std::vector<Student*> students;
    std::vector<Subject> subjects;
    std::vector<Report> reports;
    std::vector<LabWork> labs;
    std::vector<LabSubmission> labSubmissions;

    int nextUserId = 1;
    int nextSubjectId = 1;
    int nextReportId = 1;
    int nextLabId = 1;

    // Внутренние методы проверки привязки преподавателя и зачисления студента на предмет
    bool isTeacherAssigned(int teacherId, int subjectId) const;
    bool isStudentEnrolled(int studentId, int subjectId) const;

public:
    // Деструктор: освобождает динамическую память, выделенную под преподавателей и студентов
    ~GradeSystem();

    // Действия Суперпользователя (создание учётных записей, предметов и назначение на курсы)
    int addTeacher(const Superuser& admin, const std::string& name);
    int addStudent(const Superuser& admin, const std::string& name);
    int addSubjectByAdmin(const Superuser& admin, const std::string& name);
    void assignTeacherToSubject(const Superuser& admin, int teacherId, int subjectId);
    void assignStudentToSubject(const Superuser& admin, int studentId, int subjectId);

    // Действия Преподавателя (управление предметом, создание заданий, утверждение и оценивание работ)
    int addSubjectByTeacher(const Teacher& teacher, const std::string& name);
    void assignTeacher(const Teacher& teacher, int targetTeacherId, int subjectId);
    void assignStudent(const Teacher& teacher, int studentId, int subjectId);
    int addReport(const Teacher& teacher, int subjectId, const std::string& topic);
    int addLabWork(const Teacher& teacher, int subjectId, const std::string& title);
    void approveReportRegistration(const Teacher& teacher, int reportId);
    void gradeReport(const Teacher& teacher, int reportId, bool passed);
    void gradeLabWork(const Teacher& teacher, int labId, int studentId, bool accepted, int grade = 0);
    void printSubjectGrades(const Teacher& teacher, int subjectId) const;

    // Действия Студента (запись/отказ от доклада, самозапись о сдаче работ и просмотр своих оценок)
    void registerForReport(const Student& student, int reportId);
    void cancelReportRegistration(const Student& student, int reportId);
    void submitReport(const Student& student, int reportId);
    void submitLabWork(const Student& student, int labId);
    void printStudentGrades(const Student& student) const;

    // Выгрузка итоговой ведомости успеваемости в текстовый файл
    void exportResultsToFile(const std::string& filename) const;

    // Вспомогательные геттеры для получения указателей на пользователей по их ID
    Teacher* getTeacher(int id) const;
    Student* getStudent(int id) const;
};

#endif
