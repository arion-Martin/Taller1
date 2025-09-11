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


}