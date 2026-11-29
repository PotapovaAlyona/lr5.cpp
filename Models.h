#ifndef MODELS_H
#define MODELS_H

#include <string>
#include <vector>

struct Subject {
    int id;
    std::string name;
    int teacherId;
    std::vector<int> studentIds;
};

struct Report {
    int id;
    int subjectId;
    std::string topic;
    int studentId = -1;       // -1, если место свободно
    bool isApproved = false;  // Утверждена ли запись преподавателем
    bool isSubmitted = false; // Сдан ли доклад студентом
    std::string grade = "Не проверено"; // "Сдано" / "Не сдано"
};

struct LabWork {
    int id;
    int subjectId;
    std::string title;
};

struct LabSubmission {
    int labId;
    int studentId;
    std::string status = "Не сдана"; // "На проверке", "Сдана", "Отвергнута"
    int grade = 0; // Оценка от 1 до 10
};

#endif
