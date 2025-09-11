#include "io.hpp"
#include "logic.hpp"
#include <iostream>
#include <limits>
#include <iomanip>
namespace UI{
    static void pause(){
        std::cout << "\nPresione ENTER para continuar...";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    int readInt(const char* prompt, int minV, int maxV){
        while(true){
            std::cout << prompt;
            int v;
            if(std::cin >> v){
                if(v >= minV && v <= maxV){
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    return v;
                }
                std::cout << "Valor fuera de rango [" << minV << ".." << maxV << "].\n";
            }
            else{
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Entrada invalida.\n";
            }
        }
    }

    float readFloat(const char* prompt, float minV, float maxV){
        while(true){
            std::cout << prompt;
            float v;
            if(std::cin >> v){
                if(v >= minV && v <= maxV){
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    return v;
                }
                std::cout << "Valor fuera de rango [" << minV << ".." << maxV << "].\n";
            }
            else{
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Entrada invalida.\n";
            }
        }
    }

    std::string readLine(const char* prompt){
        std::cout << prompt;
        std::string s;
        std::getline(std::cin, s);
        return s;
    }

    static void alumnosMenu(Storage& st){
        while(true){
            std::cout << "\n=== Manejo de Alumnos ===\n"
                << "1) Agregar alumno\n"
                << "2) Buscar alumno por ID\n"
                << "3) Eliminar alumno por ID\n"
                << "4) Listar todos los alumnos\n"
                << "0) Volver\n";
            int op = readInt("Opcion: ", 0, 4);
            if(op == 0) return;

            if(op == 1){
                Student s;
                s.id = readInt("ID (entero positivo): ", 1, 1'000'000'000);
                s.nombre = readLine("Nombre: ");
                s.apellido = readLine("Apellido: ");
                s.carrera = readLine("Carrera: ");
                s.fechaIngreso = readLine("Fecha de ingreso (DD/MM/AAAA): ");
                if(st.addStudent(s)) std::cout << "Alumno agregado.\n";
                else std::cout << "No se pudo agregar (ID ya existe).\n";
            }
          else if (op == 2) {
                int id = readInt("ID: ", 1, 1'000'000'000);
                if (auto* s = st.findStudentById(id)) {
                    std::cout << "[" << s->id << "] " << s->nombre << " " << s->apellido
                        << " | " << s->carrera << " | Ingreso: " << s->fechaIngreso << "\n";
                }
                else std::cout << "No encontrado.\n";
            }
           else if (op == 3) {
                std::string q = readLine("Texto a buscar: ");
                bool any = false;
                for (auto nd = st.students.begin(); nd; nd = nd->next) {
                    auto& s = nd->data;
                    if (s.nombre.find(q) != std::string::npos || s.apellido.find(q) != std::string::npos) {
                        any = true;
                        std::cout << "[" << s.id << "] " << s.nombre << " " << s.apellido
                            << " | " << s.carrera << " | Ingreso: " << s.fechaIngreso << "\n";
                    }
                }
                if (!any) std::cout << "Sin coincidencias.\n";
            }
             else if (op == 4) {
                int id = readInt("ID a eliminar: ", 1, 1'000'000'000);
                if (st.removeStudentById(id)) std::cout << "Eliminado.\n";
                else std::cout << "No existe.\n";
            }
            pause();
        }
    }
    static void cursosMenu(Storage& st) {
        while (true) {
            std::cout << "\n=== Manejo de Cursos ===\n"
                << "1) Agregar curso\n"
                << "2) Buscar curso por codigo\n"
                << "3) Buscar cursos por nombre (lista todo lo que coincida)\n"
                << "4) Eliminar curso por codigo\n"
                << "0) Volver\n";
            int op = readInt("Opcion: ", 0, 4);
            if (op == 0) return;
            if (op == 1) {
                Course c;
                c.code = readLine("Codigo (string unico): ");
                c.name = readLine("Nombre: ");
                c.professor = readLine("Profesor: ");
                c.maxStudents = readInt("Cupo maximo (entero positivo): ", 1, 1'000'000'000);
                c.credits = readInt("Creditos (entero positivo): ", 1, 1'000'000'000);
                if (st.addCourse(c)) std::cout << "Curso agregado.\n";
                else std::cout << "No se pudo agregar (codigo ya existe).\n";
            }
            else if (op == 2) {
                auto code = readLine("Codigo: ");
                if (auto* c = st.findCourseByCode(code)) {
                    std::cout << c->code << " | " << c->name << " | Prof: " << c->professor
                        << " | Cupo: " << c->maxStudents << " | Cred: " << c->credits << "\n";
                }
                else std::cout << "No encontrado.\n";
            }
            else if (op == 3) {
                auto q = readLine("Texto de nombre: ");
                bool any = false;
                for (auto nd = st.courses.begin(); nd; nd = nd->next) {
                    auto& c = nd->data;
                    if (c.name.find(q) != std::string::npos) {
                        any = true;
                        std::cout << c.code << " | " << c.name << " | Prof: " << c.professor << "\n";
                    }
                }
                if (!any) std::cout << "Sin coincidencias.\n";
            }
            else if (op == 4) {
                auto code = readLine("Codigo a eliminar: ");
                if (st.removeCourseByCode(code)) std::cout << "Eliminado.\n";
                else std::cout << "No existe.\n";
            }
            pause();
        }
    }
    static void inscripcionesMenu(Storage& st) {
        while (true) {
            std::cout << "\n=== Manejo de Inscripciones ===\n"
                << "1) Inscribir alumno en curso\n"
                << "2) Eliminar alumno de curso\n"
                << "0) Volver\n";
            int op = readInt("Opcion: ", 0, 2);
            if (op == 0) return;
            int id = readInt("ID alumno: ", 1, 1'000'000'000);
            std::string code = readLine("Codigo de curso: ");
            if (op == 1) {
                if (st.enroll(id, code)) std::cout << "Inscrito.\n";
                else std::cout << "No se pudo inscribir (no existe, ya inscrito o sin cupo).\n";
            }
            else if (op == 2) {
                if (st.unenroll(id, code)) std::cout << "Inscripcion eliminada.\n";
                else std::cout << "No existia inscripcion.\n";
            }
            pause();
        }
    }  
    static void notasMenu(Storage& st) {
        while (true) {
            std::cout << "\n=== Manejo de Notas ===\n"
                << "1) Registrar nota de alumno en curso\n"
                << "0) Volver\n";
            int op = readInt("Opcion: ", 0, 1);
            if (op == 0) return;
            int id = readInt("ID alumno: ", 1, 1'000'000'000);
            std::string code = readLine("Codigo de curso: ");
            float grade = readFloat("Nota (0.0 - 100.0): ", 0.f, 100.f);
            if (op == 1) {
                if (st.recordGrade(id, code, grade)) std::cout << "Nota registrada.\n";
                else std::cout << "No se pudo registrar (inscripcion inexistente o nota invalida).\n";
            }
            pause();
        }
    }
    static void reportesMenu(Storage& st) {
        while (true) {
            std::cout << "\n=== Consultas y Reportes ===\n"
                << "1) Listar alumnos por carrera\n"
                << "2) Listar cursos de un alumno\n"
                << "3) Promedio de un alumno en un curso\n"
                << "4) Promedio general de un alumno\n"
                << "0) Volver\n";
            int op = readInt("Opcion: ", 0, 4);
            if (op == 0) return;

            if (op == 1) {
                auto car = readLine("Carrera: ");
                Logic::listStudentsByCareer(st, car);
            }
            else if (op == 2) {
                int id = readInt("ID alumno: ", 1, 1'000'000'000);
                Logic::listCoursesOfStudent(st, id);
            }
            else if (op == 3) {
                int id = readInt("ID alumno: ", 1, 1'000'000'000);
                auto code = readLine("Codigo de curso: ");
                float avg;
                if (Logic::averageOfStudentInCourse(st, id, code, avg))
                    std::cout << "Promedio: " << std::fixed << std::setprecision(2) << avg << "\n";
                else std::cout << "No hay notas o no existe la inscripcion.\n";
            }
            else if (op == 4) {
                int id = readInt("ID alumno: ", 1, 1'000'000'000);
                float avg;
                if (Logic::overallAverageOfStudent(st, id, avg))
                    std::cout << "Promedio general: " << std::fixed << std::setprecision(2) << avg << "\n";
                else std::cout << "No hay notas registradas.\n";
            }
            pause();
        }
    }
    void  Menu(Storage& st){
        while(true){
            std::cout << "\n=== Menu Principal ===\n"
                << "1) Manejo de Alumnos\n"
                << "2) Manejo de Cursos\n"
                << "3) Manejo de Inscripciones\n"
                << "4) Manejo de Notas\n"
                << "5) Consultas y Reportes\n"
                << "0) Salir\n";
            int op = readInt("Opcion: ", 0, 5);
            if(op == 0) break;
            else if(op == 1) alumnosMenu(st);
            else if(op == 2) cursosMenu(st);
            else if(op == 3) inscripcionesMenu(st);
            else if(op == 4) notasMenu(st);
            else if(op == 5) reportesMenu(st);
        }
    }


}//namespace UI