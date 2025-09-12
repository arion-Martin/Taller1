#include "storage.hpp"
#include <cctype>

// --- Helpers locales ---
static bool iequals(const std::string& a, const std::string& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0;i < a.size();++i)
        if (std::tolower((unsigned char)a[i]) != std::tolower((unsigned char)b[i])) return false;
    return true;
}

static bool contains_ci(const std::string& hay, const std::string& needle) {
    if (needle.empty()) return true;
    size_t n = needle.size(), h = hay.size();
    for (size_t i = 0;i + n <= h;++i) {
        bool ok = true;
        for (size_t j = 0;j < n;++j) {
            if (std::tolower((unsigned char)hay[i + j]) != std::tolower((unsigned char)needle[j])) { ok = false; break; }
        }
        if (ok) return true;
    }
    return false;
}

// --- Alumnos ---
bool Storage::addStudent(const Student& s) {
    if (findStudentById(s.id)) return false;
    students.push_back(s);
    return true;
}

Student* Storage::findStudentById(int id) {
    return students.find_if([&](const Student& x) { return x.id == id; });
}

Student* Storage::findStudentByName(const std::string& name) {
    return students.find_if([&](const Student& x) { return contains_ci(x.nombre, name) || contains_ci(x.apellido, name); });
}

bool Storage::removeStudentById(int id) {
    // borra inscripciones del alumno
    enrollments.remove_all([&](const Enrollment& e) { return e.key.studentId == id; });
    return students.remove_if([&](const Student& s) { return s.id == id; });
}

// --- Cursos ---
bool Storage::addCourse(const Course& c) {
    if (findCourseByCode(c.code)) return false;
    courses.push_back(c);
    return true;
}

Course* Storage::findCourseByCode(const std::string& code) {
    return courses.find_if([&](const Course& c) { return iequals(c.code, code); });
}

Course* Storage::findCourseByName(const std::string& name) {
    return courses.find_if([&](const Course& c) { return contains_ci(c.name, name); });
}

bool Storage::removeCourseByCode(const std::string& code) {
    // borra inscripciones del curso
    enrollments.remove_all([&](const Enrollment& e) { return iequals(e.key.courseCode, code); });
    return courses.remove_if([&](const Course& c) { return iequals(c.code, code); });
}

// --- Inscripciones ---
Enrollment* Storage::findEnrollment(int studentId, const std::string& courseCode) {
    return enrollments.find_if([&](const Enrollment& e) {
        return e.key.studentId == studentId && iequals(e.key.courseCode, courseCode);
        });
}

int Storage::countEnrolledInCourse(const std::string& courseCode) const {
    int cnt = 0;
    for (auto nd = enrollments.begin(); nd; nd = nd->next)
        if (iequals(nd->data.key.courseCode, courseCode)) ++cnt;
    return cnt;
}

bool Storage::enroll(int studentId, const std::string& courseCode) {
    // Validaciones: alumno/cursos existen
    if (!findStudentById(studentId)) return false;
    Course* c = findCourseByCode(courseCode);
    if (!c) return false;
    // Ya inscrito?
    if (findEnrollment(studentId, courseCode)) return false;
    // Cupo
    if (c->maxStudents > 0 && countEnrolledInCourse(courseCode) >= c->maxStudents) return false;

    Enrollment e;
    e.key.studentId = studentId;
    e.key.courseCode = courseCode;
    enrollments.push_back(e);
    return true;
}

bool Storage::unenroll(int studentId, const std::string& courseCode) {
    return enrollments.remove_if([&](const Enrollment& e) {
        return e.key.studentId == studentId && iequals(e.key.courseCode, courseCode);
        });
}
