#pragma once
#include "list.hpp"
#include "models.hpp"

class Storage {
public:
    // Listas maestras:
    SimpleList<Student> students;
    SimpleList<Course> courses;
    SimpleList<Enrollment> enrollments;

    // --- Alumnos ---
    bool addStudent(const Student& s);                 // false si id duplicado
    Student* findStudentById(int id);
    // Busca por nombre (coincidencia parcial, retorna el primero; listados se hacen en IO)
    Student* findStudentByName(const std::string& name);
    bool removeStudentById(int id);                    // elimina en cascada inscripciones

    // --- Cursos ---
    bool addCourse(const Course& c);                   // false si code duplicado
    Course* findCourseByCode(const std::string& code);
    Course* findCourseByName(const std::string& name);
    bool removeCourseByCode(const std::string& code);  // elimina inscripciones asociadas

    // --- Inscripciones ---
    bool enroll(int studentId, const std::string& courseCode); // evita duplicado y respeta cupo
    bool unenroll(int studentId, const std::string& courseCode);
    Enrollment* findEnrollment(int studentId, const std::string& courseCode);

    // Consultas de conteo inscritos por curso
    int countEnrolledInCourse(const std::string& courseCode) const;
};