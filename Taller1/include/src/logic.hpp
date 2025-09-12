#pragma once
#include "storage.hpp"

namespace Logic {
    // Notas
    bool addGrade(Storage& st, int studentId, const std::string& courseCode, float grade);

    // Reportes
    void listStudentsByCareer(Storage& st, const std::string& career);
    void listCoursesOfStudent(Storage& st, int studentId);
    bool averageOfStudentInCourse(Storage& st, int studentId, const std::string& courseCode, float& out);
    bool overallAverageOfStudent(Storage& st, int studentId, float& out); // promedio de promedios
}