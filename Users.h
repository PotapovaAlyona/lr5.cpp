#ifndef USERS_H
#define USERS_H

#include <string>

// Базовый абстрактный класс пользователя
class User {
protected:
    int id;
    std::string name;

public:
    User(int id, const std::string& name) : id(id), name(name) {}
    virtual ~User() = default;

    int getId() const { return id; }
    std::string getName() const { return name; }
    virtual std::string getRole() const = 0; // виртуальный метод (полиморфизм)
};

// Суперпользователь (Паттерн Singleton — единственный экземпляр)
class Superuser : public User {
private:
    Superuser() : User(0, "Главный Администратор") {}
    Superuser(const Superuser&) = delete;
    Superuser& operator=(const Superuser&) = delete;

public:
    static Superuser& getInstance() {
        static Superuser instance;
        return instance;
    }

    std::string getRole() const override { return "Superuser"; }
};

// Преподаватель
class Teacher : public User {
public:
    Teacher(int id, const std::string& name) : User(id, name) {}
    std::string getRole() const override { return "Teacher"; }
};

// Студент
class Student : public User {
public:
    Student(int id, const std::string& name) : User(id, name) {}
    std::string getRole() const override { return "Student"; }
};

#endif
