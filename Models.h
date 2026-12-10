#ifndef MODELS_H
#define MODELS_H

#include <string>
#include <vector>

// Структура учебного предмета: хранит ID, название, ID ведущего преподавателя и список ID зачисленных студентов
struct Subject {
    int id;
    std::string name;
    int teacherId;
    std::vector<int> studentIds;
};

// Структура доклада по предмету: хранит тему, привязку к студенту и статусы утверждения, сдачи и оценки
struct Report {
    int id;
    int subjectId;
    std::string topic;
    int studentId = -1;       
    bool isApproved = false; 
    bool isSubmitted = false; 
    std::string grade = "Не проверено"; 
};

// Структура задания лабораторной работы, привязанной к конкретному предмету
struct LabWork {
    int id;
    int subjectId;
    std::string title;
};

// Структура записи о сдаче лабораторной работы конкретным студентом (статус проверки и итоговый балл)
struct LabSubmission {
    int labId;
    int studentId;
    std::string status = "Не сдана"; 
    int grade = 0; 
};

#endif
