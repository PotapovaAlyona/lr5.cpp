#ifndef USERS_H
#define USERS_H

#include <string>

// Базовый абстрактный класс пользователя системы (демонстрирует наследование и полиморфизм)
class User {
protected:
    int id;
    std::string name;

public:
    // Конструктор для инициализации ID и имени пользователя
    User(int id, const std::string& name) : id(id), name(name) {}
    
    // Виртуальный деструктор по умолчанию для корректного удаления объектов наследников через базовый указатель
    virtual ~User() = default;

    // Константные геттеры для получения ID и имени
    int getId() const { return id; }
    std::string getName() const { return name; }
    
    // Чисто виртуальный метод получения роли пользователя (делает класс абстрактным)
    virtual std::string getRole() const = 0; 
};

// Суперпользователь (Паттерн Singleton — гарантирует существование единственного экземпляра администратора)
class Superuser : public User {
private:
    // Приватный конструктор и запрет копирования/присваивания
    Superuser() : User(0, "Главный Администратор") {}
    Superuser(const Superuser&) = delete;
    Superuser& operator=(const Superuser&) = delete;

public:
    // Статический метод для получения ссылки на единственный экземпляр (реализация Майерса)
    static Superuser& getInstance() {
        static Superuser instance;
        return instance;
    }

    // Переопределение виртуального метода получения роли
    std::string getRole() const override { return "Superuser"; }
};

// Класс Преподавателя (наследуется от базового класса User)
class Teacher : public User {
public:
    Teacher(int id, const std::string& name) : User(id, name) {}
    std::string getRole() const override { return "Teacher"; }
};

// Класс Студента (наследуется от базового класса User)
class Student : public User {
public:
    Student(int id, const std::string& name) : User(id, name) {}
    std::string getRole() const override { return "Student"; }
};

#endif
