#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <windows.h>

#include "radio.hpp"

std::ofstream out;

void Print(const std::string& s) {
    std::cout << s << "\n";
    out << s << "\n";
}

void LoadStations(Radio& r, const char* file) {
    std::ifstream in(file);
    std::string name;
    double f;
    while (in >> name >> f) r.AddStation(name, f);
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    out.open("output_radio.txt");

    Print("=== Завдання 1. Конструктори класу Radio ===");
    Radio A;
    Print("A (за замовчуванням):   " + A.State());

    std::ifstream in("radio_input.txt");
    double freq;
    int vol;
    in >> freq >> vol;
    Radio B(freq, vol);
    Print("B (ініціалізації):       " + B.State());

    LoadStations(B, "stations.txt");
    B.SelectStation("Radio_ROKS");
    Print("B після вибору станції:  " + B.State());

    Radio C(B);
    Print("C (копія B):             " + C.State());

    C.SelectStation("Hit_FM");
    C.VolumeUp();
    Print("C після змін:            " + C.State());
    Print("B не змінився:           " + B.State());

    {
        Radio Temp(100.0, 3);
        Print("Temp у вкладеному блоці: " + Temp.State());
    }
    Print("Temp знищено деструктором при виході з блоку");
    Print("Результати записано у файл output_radio.txt");
    return 0;
}
