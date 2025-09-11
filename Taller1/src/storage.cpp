#include "storage.hpp"
#include <cctype>
// Hepers locales ---
static bool iequals(const std:: string& a, const std::string& b){
    if(a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i){
        if(std::tolower((unsigned char)a[i]) != std::tolower((unsigned char) b[i])) return false;
    }
    return true;
}
static bool contains_ci(const std::string& hay, const std::string& needle ){
    if (needle.empty())return true;
    size_t n = needle.size(), h = hay.size();
    for( size_t i = 0; i+n<h; ++i){
        bool ok = true;
        for( size_t j = 0; j <n; ++j){
            if(std::tolower((unsigned char) hay[i + j]) != std::tolower((unsigned char ) needle[j])) { ok = false; break}
        }
        if(ok) return true;

    }
    return false;
}
//----Alumnos----
bool storage::addStudent(const Studen& s) {
    if(findStudentById(s.id))retur false;
    student.push_back(s);
    return true;
}