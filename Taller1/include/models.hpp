#pragma once
#include <string>

// NOTA: Se permite <string>; la restricción es contra contenedores como vector/list/map.

struct Grade {
    float value; // 1.0 a 7.0
};

struct EnrollmentKey {
    int studentId;
    std::string courseCode;
};

struct Enrollment {
    EnrollmentKey key;
    // Lista de notas manual (lista de Grade):
    struct GradeNode {
        Grade g;
        GradeNode* next;
        explicit GradeNode(Grade gg) : g(gg), next(nullptr) {}
    } *gradesHead = nullptr;

    ~Enrollment() {
        GradeNode* cur = gradesHead;
        while (cur) { auto nx = cur->next; delete cur; cur = nx; }
        gradesHead = nullptr;
    }

    bool addGrade(float v) {
        if (v < 1.0f || v > 7.0f) return false;
        GradeNode* nd = new GradeNode(Grade{ v });
        if (!gradesHead) gradesHead = nd;
        else {
            GradeNode* c = gradesHead;
            while (c->next) c = c->next;
            c->next = nd;
        }
        return true;
    }

    // Promedio simple de todas las notas
    bool average(float& out) const {
        int cnt = 0; float sum = 0.f;
        for (auto c = gradesHead; c; c = c->next) { sum += c->g.value; ++cnt; }
        if (cnt == 0) return false;
        out = sum / cnt;
        return true;
    }
};

struct Student {
    int id;                 // único
    std::string nombre;
    std::string apellido;
    std::string carrera;
    std::string fechaIngreso; // formato libre
};

struct Course {
    std::string code;     // único
    std::string name;
    std::string professor;
    int maxStudents;      // capacidad
    int credits;          // opcional
};