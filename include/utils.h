#ifndef UTILS_H
#define UTILS_H

#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>

// ANSI Code Colors
namespace Color {
    const std::string RESET = "\033[0m";
    const std::string RED = "\033[31m";
    const std::string GREEN = "\033[32m";
    const std::string YELLOW = "\033[33m";
    const std::string BLUE = "\033[34m";
    const std::string MAGENTA = "\033[35m";
    const std::string CYAN = "\033[36m";
    const std::string BOLD = "\033[1m";
}

// UI Utilities
inline void limpiarPantalla() {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

inline void separador() {
    std::cout << Color::BLUE << "\n----------------------------------------\n" << Color::RESET;
}

inline void titulo(const std::string& nombre) {
    limpiarPantalla();
    separador();
    std::cout << Color::BOLD << Color::CYAN << " " << nombre << Color::RESET << "\n";
    separador();
}

inline void subtitulo(const std::string& nombre) {
    std::cout << Color::BOLD << "\n>> " << nombre << Color::RESET << "\n";
}

inline void mensajeExito(const std::string& msg) {
    std::cout << Color::GREEN << "[✔] " << msg << Color::RESET << "\n";
}

inline void mensajeInfo(const std::string& msg) {
    std::cout << Color::YELLOW << "[i] " << msg << Color::RESET << "\n";
}

inline void pausa() {
    std::cout << "\nPresioná " << Color::BOLD << "ENTER" << Color::RESET << " para volver al menú...";
    // Consumir cualquier cosa que haya quedado en el buffer
    // Pero si el buffer estaba limpio, esto bloquearía. 
    // Truco: leerEntero() ahora limpiará el '\n' sobrante.
    // Entonces aquí solo esperamos un enter nuevo.
    std::cin.get(); 
}

inline void mostrarAlgoritmo(const std::string& codigo) {
    std::cout << Color::CYAN << ">>> CÓDIGO (algoritmo):" << Color::RESET << "\n";
    std::cout << Color::BOLD << codigo << Color::RESET << "\n\n";
}

inline void teoria(const std::string& titulo, const std::string& texto) {
    std::cout << Color::YELLOW << ">>> TEORÍA: " << titulo << Color::RESET << "\n";
    std::cout << "    " << texto << "\n\n";
}

inline void explicacion(std::initializer_list<const char*> pasos) {
    std::cout << Color::MAGENTA << ">>> PASOS:" << Color::RESET << "\n";
    int i = 1;
    for (const char* p : pasos) {
        std::cout << "  " << i++ << ". " << p << "\n";
    }
    std::cout << "\n";
}

// Deprecada
inline void logica(std::initializer_list<const char*> pasos) {
    explicacion(pasos);
}

// Input Utilities
inline void limpiarEntrada() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

inline int leerEntero(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        int x;
        if (std::cin >> x) {
            // CRITICAL FIX: Consumir el '\n' que deja el operador >>
            // Esto evita que 'pausa()' se saltee inmediatamente.
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return x;
        }
        if (std::cin.eof()) {
            std::cout << "\nEntrada finalizada. Saliendo...\n";
            std::exit(0);
        }
        std::cout << Color::RED << "Entrada inválida. Ingresá un número entero." << Color::RESET << "\n";
        limpiarEntrada();
    }
}

inline std::string leerString(const std::string& prompt) {
    std::cout << prompt;
    std::string s;
    std::getline(std::cin, s);
    return s;
}

#endif // UTILS_H
