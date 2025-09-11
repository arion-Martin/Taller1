#include "logic.hpp"
#include <iostream>
#include <iomanip>

namespace Logic{
    bool addGrade(Storage& st, int studentId, const std::string& courseCode, float grade){
        Enrollment* e = st.findEnrollment(studentId, courseCode);
        if(!e)  return false;
        return e->addGrade(grade);
    }
    void listStudentsByCareer(Storage& st, const std::string& career){
        std::cout <<"Alumnos de la carrera: " <<career<< "\n";
        bool any = false;
        for(auto nd = st.students.begin(); nd; nd = nd->next){
            const auto& s = nd->data;
            //compraracion case-insensitive contiene
            auto c = career;
            auto sc = s.carrera;
            //tolower manual
            auto tolow = [](std::string& x) { for (auto& ch : x) ch = (char) std::tolower((unsigned char)ch);};
            tolow(c); tolow(sc);
            if(sc.find(c) != std::string::npos){
                any = true;
                std::cout << " - [" << s.id <<"] " << s.nombre <<  s.apellido
                << " | " << s.carrera << " | Ingreso: " << s.fechaIngreso << "\n";  
            }
        }
        if(!any) std::cout << " (sin resultados) \n";
    }
    void listCoursesOfStudent(Storage& st, int studentId){
        auto* s = st.findStudentById(studentId);
        if(!s) {std::cout<< "Alumno no existe.\n"; return;}
        std::cout << "Cursos de [" << s->id << "] " << s->nombre << " " << s->apellido << ": \n";
        bool any = false;
        for(auto nd = st.enrollments.begin(); nd; nd = nd->next){
            const auto& e = nd->data;
            if(e.key.studentId == studentId){
                Course* c = st.findCourseByCode(e.key.courseCode);
                if(c){
                    any = true;
                    std::cout<<" - " << c->code << " | "<< c->name << " (Prof: " << c->professor <<" )\n";
                }
            }
        }
        if(!any) std::cout<<" (sin cursos)\n";
    }
    bool averageOfStudentInCourse(Storage& st, int studentId, const std::string& courseCode, float& out){
        Enrollment* e = st.findEnrollment(studentId, courseCode);
        if(!e) return false;
        return e->average(out);
    }
    bool overallAverageOfStudent(Storage& st, int studentId, float& out){
        //Promedio de los promedios por cursos en los que tenga notas
        int cursosConNotas = 0;
        float sumaPromedios = 0.f;

        for(auto nd = st.enrollments.begin(); nd; nd = nd-> next){
            auto& e = nd->data;
            if(e.key.studentId == studentId){
                float avg = 0.f;
                if(e.average(avg)){
                    sumaPromedios += avg;
                    ++cursosConNotas;
                }
            }
        }
        if(cursosConNotas == 0) return false;
        out = sumaPromedios / cursosConNotas;
        return true;
    }

}//namespace Logic