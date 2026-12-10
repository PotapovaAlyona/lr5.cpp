#include "GradeSystem.h"
#include <iostream>
#include <fstream>
#include <algorithm>

// Деструктор: освобождает динамическую память, выделенную под объекты преподавателей и студентов
GradeSystem::~GradeSystem() {
    for (auto t : teachers) delete t;
    for (auto s : students) delete s;
}

// Проверяет, закреплён ли преподаватель teacherId за предметом subjectId
bool GradeSystem::isTeacherAssigned(int teacherId, int subjectId) const {
    for (const auto& subj : subjects) {
        if (subj.id == subjectId && subj.teacherId == teacherId) return true;
    }
    return false;
}

// Проверяет, зачислен ли студент studentId на предмет subjectId
bool GradeSystem::isStudentEnrolled(int studentId, int subjectId) const {
    for (const auto& subj : subjects) {
        if (subj.id == subjectId) {
            return std::find(subj.studentIds.begin(), subj.studentIds.end(), studentId) != subj.studentIds.end();
        }
    }
    return false;
}

// Ищет и возвращает указатель на объект преподавателя по его ID
Teacher* GradeSystem::getTeacher(int id) const {
    for (auto t : teachers) if (t->getId() == id) return t;
    return nullptr;
}

// Ищет и возвращает указатель на объект студента по его ID
Student* GradeSystem::getStudent(int id) const {
    for (auto s : students) if (s->getId() == id) return s;
    return nullptr;
}

// --- Действия суперпользователя (администратора) ---

// Создаёт нового преподавателя с уникальным ID и добавляет его в систему
int GradeSystem::addTeacher(const Superuser&, const std::string& name) {
    int id = nextUserId++;
    teachers.push_back(new Teacher(id, name));
    std::cout << "[Admin] Добавлен преподаватель: " << name << " (ID: " << id << ")\n";
    return id;
}

// Создаёт нового студента с уникальным ID и добавляет его в систему
int GradeSystem::addStudent(const Superuser&, const std::string& name) {
    int id = nextUserId++;
    students.push_back(new Student(id, name));
    std::cout << "[Admin] Добавлен студент: " << name << " (ID: " << id << ")\n";
    return id;
}

// Создаёт новый учебный предмет от имени администратора (пока без назначенного преподавателя)
int GradeSystem::addSubjectByAdmin(const Superuser&, const std::string& name) {
    int id = nextSubjectId++;
    subjects.push_back({id, name, -1, {}});
    std::cout << "[Admin] Создан предмет: " << name << " (ID: " << id << ")\n";
    return id;
}

// Назначает преподавателя ответственным за указанный предмет
void GradeSystem::assignTeacherToSubject(const Superuser&, int teacherId, int subjectId) {
    for (auto& subj : subjects) {
        if (subj.id == subjectId) {
            subj.teacherId = teacherId;
            std::cout << "[Admin] Преподаватель ID " << teacherId << " назначен на предмет '" << subj.name << "'\n";
            return;
        }
    }
}

// Зачисляет студента на указанный предмет (если он ещё не был записан)
void GradeSystem::assignStudentToSubject(const Superuser&, int studentId, int subjectId) {
    for (auto& subj : subjects) {
        if (subj.id == subjectId) {
            if (!isStudentEnrolled(studentId, subjectId)) {
                subj.studentIds.push_back(studentId);
                std::cout << "[Admin] Студент ID " << studentId << " зачислен на предмет '" << subj.name << "'\n";
            }
            return;
        }
    }
}

// --- Действия преподавателя ---

// Создаёт новый предмет от имени преподавателя и автоматически привязывает его к автору
int GradeSystem::addSubjectByTeacher(const Teacher& teacher, const std::string& name) {
    int id = nextSubjectId++;
    subjects.push_back({id, name, teacher.getId(), {}});
    std::cout << "[Преподаватель " << teacher.getName() << "] Создал предмет '" << name << "' (ID: " << id << ") и привязан к нему.\n";
    return id;
}

// Назначает другого преподавателя на выбранный предмет
void GradeSystem::assignTeacher(const Teacher& teacher, int targetTeacherId, int subjectId) {
    for (auto& subj : subjects) {
        if (subj.id == subjectId) {
            subj.teacherId = targetTeacherId;
            std::cout << "[Преподаватель " << teacher.getName() << "] Назначил преподавателя ID " << targetTeacherId << " на предмет '" << subj.name << "'\n";
            return;
        }
    }
}

// Записывает студента на выбранный предмет от имени преподавателя
void GradeSystem::assignStudent(const Teacher& teacher, int studentId, int subjectId) {
    for (auto& subj : subjects) {
        if (subj.id == subjectId) {
            if (!isStudentEnrolled(studentId, subjectId)) {
                subj.studentIds.push_back(studentId);
                std::cout << "[Преподаватель " << teacher.getName() << "] Записал студента ID " << studentId << " на предмет '" << subj.name << "'\n";
            }
            return;
        }
    }
}

// Добавляет тему доклада по предмету (только если преподаватель закреплён за этим предметом)
int GradeSystem::addReport(const Teacher& teacher, int subjectId, const std::string& topic) {
    if (!isTeacherAssigned(teacher.getId(), subjectId)) return -1;
    int id = nextReportId++;
    reports.push_back({id, subjectId, topic});
    std::cout << "[Преподаватель " << teacher.getName() << "] Добавил доклад #" << id << ": \"" << topic << "\"\n";
    return id;
}

// Добавляет новую лабораторную работу по предмету
int GradeSystem::addLabWork(const Teacher& teacher, int subjectId, const std::string& title) {
    if (!isTeacherAssigned(teacher.getId(), subjectId)) return -1;
    int id = nextLabId++;
    labs.push_back({id, subjectId, title});
    std::cout << "[Преподаватель " << teacher.getName() << "] Добавил лаб. работу #" << id << ": \"" << title << "\"\n";
    return id;
}

// Подтверждает заявку студента на выбранный доклад
void GradeSystem::approveReportRegistration(const Teacher& teacher, int reportId) {
    for (auto& rep : reports) {
        if (rep.id == reportId && isTeacherAssigned(teacher.getId(), rep.subjectId) && rep.studentId != -1) {
            rep.isApproved = true;
            std::cout << "[Преподаватель " << teacher.getName() << "] Утвердил запись студента ID " << rep.studentId << " на доклад #" << reportId << "\n";
            return;
        }
    }
}

// Выставляет зачёт или незачёт за сданный студентом доклад
void GradeSystem::gradeReport(const Teacher& teacher, int reportId, bool passed) {
    for (auto& rep : reports) {
        if (rep.id == reportId && isTeacherAssigned(teacher.getId(), rep.subjectId) && rep.isSubmitted) {
            rep.grade = passed ? "Сдано" : "Не сдано";
            std::cout << "[Преподаватель " << teacher.getName() << "] Оценил доклад #" << reportId << ": " << rep.grade << "\n";
            return;
        }
    }
}

// Проверяет лабораторную работу студента: принимает с оценкой (1–10) или отклоняет на доработку
void GradeSystem::gradeLabWork(const Teacher& teacher, int labId, int studentId, bool accepted, int grade) {
    int subjId = -1;
    for (const auto& l : labs) if (l.id == labId) subjId = l.subjectId;
    if (!isTeacherAssigned(teacher.getId(), subjId)) return;

    for (auto& sub : labSubmissions) {
        if (sub.labId == labId && sub.studentId == studentId && sub.status == "На проверке") {
            if (accepted) {
                sub.status = "Сдана";
                sub.grade = (grade >= 1 && grade <= 10) ? grade : 5;
                std::cout << "[Преподаватель " << teacher.getName() << "] Принял лабу #" << labId << " у студента ID " << studentId << ". Оценка: " << sub.grade << "/10\n";
            } else {
                sub.status = "Отвергнута";
                sub.grade = 0;
                std::cout << "[Преподаватель " << teacher.getName() << "] Отверг лабу #" << labId << " у студента ID " << studentId << "\n";
            }
            return;
        }
    }
}

// Выводит в консоль текущую ведомость успеваемости всех студентов по выбранному предмету
void GradeSystem::printSubjectGrades(const Teacher& teacher, int subjectId) const {
    std::cout << "\n=== Ведомость по предмету ID " << subjectId << " (запрос от " << teacher.getName() << ") ===\n";
    for (const auto& subj : subjects) {
        if (subj.id == subjectId) {
            for (int stId : subj.studentIds) {
                Student* st = getStudent(stId);
                std::cout << "Студент: " << (st ? st->getName() : "Неизвестен") << " (ID " << stId << ")\n";
                for (const auto& rep : reports) {
                    if (rep.subjectId == subjectId && rep.studentId == stId) {
                        std::cout << "  - Доклад \"" << rep.topic << "\": " << rep.grade << "\n";
                    }
                }
                for (const auto& lab : labs) {
                    if (lab.subjectId == subjectId) {
                        std::string stStatus = "Не сдана";
                        int stGrade = 0;
                        for (const auto& sub : labSubmissions) {
                            if (sub.labId == lab.id && sub.studentId == stId) {
                                stStatus = sub.status;
                                stGrade = sub.grade;
                            }
                        }
                        std::cout << "  - Лаб. работа \"" << lab.title << "\": " << stStatus;
                        if (stStatus == "Сдана") std::cout << " (Оценка: " << stGrade << "/10)";
                        std::cout << "\n";
                    }
                }
            }
        }
    }
}
