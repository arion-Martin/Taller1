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
static bool contains_ci(const std::string& )