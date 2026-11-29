#include "GradeSystem.h"
#include <iostream>
#include <fstream>
#include <algorithm>

GradeSystem::~GradeSystem() {
    for (auto t : teachers) delete t;
    for (auto s : students) delete s;
}

bool GradeSystem::isTeacherAssigned(int teacherId, int subjectId) const {
    for (const auto& subj : subjects) {
        if (subj.id == subjectId && subj.teacherId == teacherId) return true;
    }
    return false;
}

bool GradeSystem::isStudentEnrolled(int studentId, int subjectId) const {
    for (const auto& subj : subjects) {
        if (subj.id == subjectId) {
            return std::find(subj.studentIds.begin(), subj.studentIds.end(), studentId) != subj.studentIds.end();
        }
    }
    return false;
}

Teacher* GradeSystem::getTeacher(int id) const {
    for (auto t : teachers) if (t->getId() == id) return t;
    return nullptr;
}

Student* GradeSystem::getStudent(int id) const {
    for (auto s : students) if (s->getId() == id) return s;
    return nullptr;
}

// Суперпользователь

int GradeSystem::addTeacher(const Superuser&, const std::string& name) {
    int id = nextUserId++;
    teachers.push_back(new Teacher(id, name));
    std::cout << "[Admin] Добавлен преподаватель: " << name << " (ID: " << id << ")\n";
    return id;
}

int GradeSystem::addStudent(const Superuser&, const std::string& name) {
    int id = nextUserId++;
    students.push_back(new Student(id, name));
    std::cout << "[Admin] Добавлен студент: " << name << " (ID: " << id << ")\n";
    return id;
}

int GradeSystem::addSubjectByAdmin(const Superuser&, const std::string& name) {
    int id = nextSubjectId++;
    subjects.push_back({id, name, -1, {}});
    std::cout << "[Admin] Создан предмет: " << name << " (ID: " << id << ")\n";
    return id;
}

void GradeSystem::assignTeacherToSubject(const Superuser&, int teacherId, int subjectId) {
    for (auto& subj : subjects) {
        if (subj.id == subjectId) {
            subj.teacherId = teacherId;
            std::cout << "[Admin] Преподаватель ID " << teacherId << " назначен на предмет '" << subj.name << "'\n";
            return;
        }
    }
}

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

// Преподаватель

int GradeSystem::addSubjectByTeacher(const Teacher& teacher, const std::string& name) {
    int id = nextSubjectId++;
    subjects.push_back({id, name, teacher.getId(), {}});
    std::cout << "[Преподаватель " << teacher.getName() << "] Создал предмет '" << name << "' (ID: " << id << ") и привязан к нему.\n";
    return id;
}

void GradeSystem::assignTeacher(const Teacher& teacher, int targetTeacherId, int subjectId) {
    for (auto& subj : subjects) {
        if (subj.id == subjectId) {
            subj.teacherId = targetTeacherId;
            std::cout << "[Преподаватель " << teacher.getName() << "] Назначил преподавателя ID " << targetTeacherId << " на предмет '" << subj.name << "'\n";
            return;
        }
    }
}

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

int GradeSystem::addReport(const Teacher& teacher, int subjectId, const std::string& topic) {
    if (!isTeacherAssigned(teacher.getId(), subjectId)) return -1;
    int id = nextReportId++;
    reports.push_back({id, subjectId, topic});
    std::cout << "[Преподаватель " << teacher.getName() << "] Добавил доклад #" << id << ": \"" << topic << "\"\n";
    return id;
}

int GradeSystem::addLabWork(const Teacher& teacher, int subjectId, const std::string& title) {
    if (!isTeacherAssigned(teacher.getId(), subjectId)) return -1;
    int id = nextLabId++;
    labs.push_back({id, subjectId, title});
    std::cout << "[Преподаватель " << teacher.getName() << "] Добавил лаб. работу #" << id << ": \"" << title << "\"\n";
    return id;
}

void GradeSystem::approveReportRegistration(const Teacher& teacher, int reportId) {
    for (auto& rep : reports) {
        if (rep.id == reportId && isTeacherAssigned(teacher.getId(), rep.subjectId) && rep.studentId != -1) {
            rep.isApproved = true;
            std::cout << "[Преподаватель " << teacher.getName() << "] Утвердил запись студента ID " << rep.studentId << " на доклад #" << reportId << "\n";
            return;
        }
    }
}

void GradeSystem::gradeReport(const Teacher& teacher, int reportId, bool passed) {
    for (auto& rep : reports) {
        if (rep.id == reportId && isTeacherAssigned(teacher.getId(), rep.subjectId) && rep.isSubmitted) {
            rep.grade = passed ? "Сдано" : "Не сдано";
            std::cout << "[Преподаватель " << teacher.getName() << "] Оценил доклад #" << reportId << ": " << rep.grade << "\n";
            return;
        }
    }
}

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

// студент

void GradeSystem::registerForReport(const Student& student, int reportId) {
    for (auto& rep : reports) {
        if (rep.id == reportId && rep.studentId == -1 && isStudentEnrolled(student.getId(), rep.subjectId)) {
            rep.studentId = student.getId();
            rep.isApproved = false;
            std::cout << "[Студент " << student.getName() << "] Записался на доклад #" << reportId << " (\"" << rep.topic << "\")\n";
            return;
        }
    }
}

void GradeSystem::cancelReportRegistration(const Student& student, int reportId) {
    for (auto& rep : reports) {
        if (rep.id == reportId && rep.studentId == student.getId()) {
            if (!rep.isApproved) {
                rep.studentId = -1;
                rep.isSubmitted = false;
                std::cout << "[Студент " << student.getName() << "] Отменил запись на доклад #" << reportId << " (доклад снова свободен)\n";
            } else {
                std::cout << "[Ошибка] Нельзя отменить запись на доклад #" << reportId << " — она уже утверждена преподавателем!\n";
            }
            return;
        }
    }
}

void GradeSystem::submitReport(const Student& student, int reportId) {
    for (auto& rep : reports) {
        if (rep.id == reportId && rep.studentId == student.getId() && rep.isApproved) {
            rep.isSubmitted = true;
            std::cout << "[Студент " << student.getName() << "] Отметил сдачу доклада #" << reportId << " (ожидает проверки)\n";
            return;
        }
    }
}

void GradeSystem::submitLabWork(const Student& student, int labId) {
    int subjId = -1;
    for (const auto& l : labs) if (l.id == labId) subjId = l.subjectId;
    if (!isStudentEnrolled(student.getId(), subjId)) return;

        for (auto& sub : labSubmissions) {
        if (sub.labId == labId && sub.studentId == student.getId()) {
            if (sub.status == "Отвергнута" || sub.status == "Не сдана") {
                sub.status = "На проверке";
                std::cout << "[Студент " << student.getName() << "] Повторно отправил лабу #" << labId << " на проверку\n";
            } else {
                std::cout << "[Уведомление] Лаба #" << labId << " уже сдана или проверяется.\n";
            }
            return;
        }
    }
    labSubmissions.push_back({labId, student.getId(), "На проверке", 0});
    std::cout << "[Студент " << student.getName() << "] Отправил лабу #" << labId << " на проверку\n";
}

void GradeSystem::printStudentGrades(const Student& student) const {
    std::cout << "\n=== Успеваемость студента: " << student.getName() << " ===\n";
    for (const auto& subj : subjects) {
        if (isStudentEnrolled(student.getId(), subj.id)) {
            std::cout << "Предмет: " << subj.name << "\n";
            for (const auto& rep : reports) {
                if (rep.subjectId == subj.id && rep.studentId == student.getId()) {
                    std::cout << "  * Доклад \"" << rep.topic << "\": " << rep.grade << "\n";
                }
            }
            for (const auto& lab : labs) {
                if (lab.subjectId == subj.id) {
                    std::string status = "Не сдана";
                    int gr = 0;
                    for (const auto& sub : labSubmissions) {
                        if (sub.labId == lab.id && sub.studentId == student.getId()) {
                            status = sub.status;
                            gr = sub.grade;
                        }
                    }
                    std::cout << "  * Лаба \"" << lab.title << "\": " << status;
                    if (status == "Сдана") std::cout << " (" << gr << "/10)";
                    std::cout << "\n";
                }
            }
        }
    }
}

// приложение выгрузки итогов

void GradeSystem::exportResultsToFile(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out.is_open()) return;

    out << "====================================================\n";
    out << "       ИТОГОВАЯ ВЕДОМОСТЬ УСПЕВАЕМОСТИ ПО ПРЕДМЕТАМ   \n";
    out << "====================================================\n\n";

    for (const auto& subj : subjects) {
        Teacher* t = getTeacher(subj.teacherId);
        out << "ПРЕДМЕТ: " << subj.name << " (Преподаватель: " << (t ? t->getName() : "Не назначен") << ")\n";
        out << "----------------------------------------------------\n";
        for (int stId : subj.studentIds) {
            Student* st = getStudent(stId);
            out << "Студент: " << (st ? st->getName() : "ID " + std::to_string(stId)) << "\n";
            for (const auto& rep : reports) {
                if (rep.subjectId == subj.id && rep.studentId == stId) {
                    out << "  [Доклад] " << rep.topic << " -> " << rep.grade << "\n";
                }
            }
            for (const auto& lab : labs) {
                if (lab.subjectId == subj.id) {
                    std::string status = "Не сдана";
                    int gr = 0;
                    for (const auto& sub : labSubmissions) {
                        if (sub.labId == lab.id && sub.studentId == stId) {
                            status = sub.status;
                            gr = sub.grade;
                        }
                    }
                    out << "  [Лаб. работа] " << lab.title << " -> " << status;
                    if (status == "Сдана") out << " (Оценка: " << gr << "/10)";
                    out << "\n";
                }
            }
        }
        out << "\n";
    }
    out.close();
    std::cout << "\n[Система] Итоговая ведомость успешно выгружена в файл: " << filename << "\n";
}

