#pragma once
#include "storage.hpp"

namespace UI {
    void menu(Storage& st);

    // utilidades de entrada segura
    int readInt(const char* prompt, int minV, int maxV);
    float readFloat(const char* prompt, float minV, float maxV);
    std::string readLine(const char* prompt);
}