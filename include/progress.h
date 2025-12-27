#ifndef PROGRESS_H
#define PROGRESS_H

#include <iostream>
#include <fstream>
#include <set>
#include <string>
#include "utils.h"

class ProgressManager {
private:
    std::set<int> completedExercises;
    const std::string filename = "data/progreso.txt";

public:
    ProgressManager() {
        cargar();
    }

    void marcarCompletado(int id) {
        if (completedExercises.find(id) == completedExercises.end()) {
            completedExercises.insert(id);
            guardar();
            mensajeExito("¡Ejercicio " + std::to_string(id) + " completado y guardado!");
            pausa(); 
        }
    }

    bool estaCompletado(int id) const {
        return completedExercises.find(id) != completedExercises.end();
    }

    void resetear() {
        completedExercises.clear();
        guardar();
        mensajeInfo("Progreso reseteado.");
    }

private:
    void guardar() {
        std::ofstream out(filename);
        if (!out) return; // Silent error
        for (int id : completedExercises) {
            out << id << "\n";
        }
    }

    void cargar() {
        std::ifstream in(filename);
        if (!in) return; // Silent error, maybe file doesn't exist yet
        int id;
        while (in >> id) {
            completedExercises.insert(id);
        }
    }
};

#endif // PROGRESS_H
