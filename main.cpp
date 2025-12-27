/*
  Proyecto Práctica Programación I (C++) - Versión Mejorada
  
  Estructura:
    - src/: Implementación de ejercicios por unidad.
    - include/: Encabezados.
    - data/: Archivos generados y progreso.
*/

#include <iostream>
#include <string>
#include <vector>
#include "include/utils.h"
#include "include/progress.h"

// Includes de Unidades
#include "include/unit1.h"
#include "include/unit2.h"
#include "include/unit3.h"
#include "include/unit4.h"
#include "include/unit5.h"
#include "include/unit6.h"
#include "include/unit7.h"
#include "include/unit89.h"

void mostrarMenu(const ProgressManager& pm) {
    limpiarPantalla();
    std::cout << Color::BLUE << "========================================\n";
    std::cout << Color::BOLD << "      PRÁCTICA C++ (PROGRAMACIÓN I)      \n";
    std::cout << Color::RESET << Color::BLUE << "========================================\n" << Color::RESET;

    auto check = [&](int id) {
        return pm.estaCompletado(id) ? (Color::GREEN + "[✔] " + Color::RESET) : "[ ] ";
    };

    std::cout << Color::YELLOW << "(Unidad 1) Fundamentos\n" << Color::RESET;
    std::cout << check(1) << " 1) Hola Mundo\n";
    std::cout << check(2) << " 2) Suma de dos números\n";
    std::cout << check(3) << " 3) Par o impar\n";
    std::cout << check(4) << " 4) Máximo de tres\n";
    std::cout << check(5) << " 5) Promedio de N números\n";
    std::cout << check(6) << " 6) Sumatoria 1..n\n";
    std::cout << check(7) << " 7) Contar vocales\n";

    std::cout << Color::YELLOW << "(Unidad 2) Modularización\n" << Color::RESET;
    std::cout << check(8) << " 8) Es primo + contar primos\n";
    std::cout << check(9) << " 9) Factorial (función)\n";

    std::cout << Color::YELLOW << "(Unidad 3) Arreglos y registros\n" << Color::RESET;
    std::cout << check(10) << "10) Vector min/max/promedio\n";
    std::cout << check(11) << "11) Matriz: suma por filas\n";
    std::cout << check(12) << "12) Registros: alumnos y promedios\n";

    std::cout << Color::YELLOW << "(Unidad 4) Archivos\n" << Color::RESET;
    std::cout << check(13) << "13) Guardar vector en data/datos.txt\n";
    std::cout << check(14) << "14) Leer data/datos.txt y promedio\n";
    std::cout << check(23) << "23) Corte de control (ventas)\n";

    std::cout << Color::YELLOW << "(Unidad 5) Búsqueda y ordenación\n" << Color::RESET;
    std::cout << check(15) << "15) Ordenación burbuja\n";
    std::cout << check(16) << "16) Búsqueda binaria\n";
    std::cout << check(21) << "21) Intercalación (merge) vectores\n";
    std::cout << check(22) << "22) Apareamiento archivos (merge)\n";
    std::cout << check(28) << "28) Merge archivos streaming\n";

    std::cout << Color::YELLOW << "(Unidad 6) Estructuras Dinámicas\n" << Color::RESET;
    std::cout << check(17) << "17) Lista enlazada básica\n";
    std::cout << check(25) << "25) Pila: balanceo de paréntesis\n";
    std::cout << check(26) << "26) Cola: simulación turnos\n";

    std::cout << Color::YELLOW << "(Unidad 7) Árboles y Grafos\n" << Color::RESET;
    std::cout << check(19) << "19) Árbol ABB: inserción/recorridos\n";
    std::cout << check(20) << "20) Grafo: BFS\n";
    std::cout << check(27) << "27) Grafo: DFS (Componentes)\n";

    std::cout << Color::YELLOW << "(Unidad 8/9) Recursividad y Eficiencia\n" << Color::RESET;
    std::cout << check(18) << "18) Fibonacci recursivo\n";
    std::cout << check(24) << "24) Comparar ordenamientos\n";
    
    std::cout << "\n";
    std::cout << "99) Resetear todo el progreso\n";
    std::cout << " 0) Salir\n";
    
    // Footer
    std::cout << "\n" << Color::CYAN << "────────────────────────────────────────" << Color::RESET << "\n";
    std::cout << Color::YELLOW << "  Desarrollado por " << Color::BOLD << "nicomaure.com.ar" << Color::RESET << "\n";
    std::cout << Color::CYAN << "  Conceptos básicos y prácticos de C++" << Color::RESET << "\n";
    std::cout << Color::CYAN << "  para Tecnicaturas Universitarias en Informática" << Color::RESET << "\n";
    std::cout << Color::CYAN << "────────────────────────────────────────" << Color::RESET << "\n";
}

int main() {
    ProgressManager pm;

    while (true) {
        mostrarMenu(pm);
        int op = leerEntero("\nElegí una opción: ");

        // Limpiar pantalla antes de ejecutar el ejercicio para que se vea limpio
        if (op != 0) limpiarPantalla();

        switch (op) {
            case 1: ejercicio01_holaMundo(); break;
            case 2: ejercicio02_sumaDosNumeros(); break;
            case 3: ejercicio03_parImpar(); break;
            case 4: ejercicio04_maxDeTres(); break;
            case 5: ejercicio05_promedioVector(); break;
            case 6: ejercicio05b_sumatoriaHastaN(); break;
            case 7: ejercicio07_contarVocales(); break;
            case 8: ejercicio08_esPrimo_y_contar(); break;
            case 9: ejercicio06_factorial(); break;
            case 10: ejercicio09_vector_minmax_promedio(); break;
            case 11: ejercicio10_matriz_suma_filas(); break;
            case 12: ejercicio11_registros_alumnos(); break;
            case 13: ejercicio12_archivo_guardar_vector(); break;
            case 14: ejercicio13_archivo_leer_promedio(); break;
            case 15: ejercicio14_ordenar_burbuja(); break;
            case 16: ejercicio15_busqueda_binaria(); break;
            case 17: ejercicio16_lista_enlazada_basica(); break; // Unit 6
            case 18: ejercicio17_recursividad_fibonacci(); break; // Unit 8
            case 19: ejercicio18_arbol_abb_recorridos(); break; // Unit 7
            case 20: ejercicio19_grafo_representacion_bfs(); break; // Unit 7
            case 21: ejercicio20_intercalacion_vectores(); break; // Unit 5
            case 22: ejercicio21_apareamiento_archivos_merge(); break; // Unit 5
            case 23: ejercicio22_corte_de_control(); break; // Unit 4
            case 24: ejercicio23_eficiencia_comparar_ordenamientos(); break; // Unit 9
            case 25: ejercicio24_pila_balanceo_parentesis(); break; // Unit 6
            case 26: ejercicio25_cola_simulacion_turnos(); break; // Unit 6
            case 27: ejercicio26_grafo_dfs_componentes(); break; // Unit 7
            case 28: ejercicio27_merge_archivos_streaming(); break; // Unit 4/5
            
            case 99: pm.resetear(); break;
            case 0: 
                std::cout << "\n" << Color::GREEN << "════════════════════════════════════════" << Color::RESET << "\n";
                std::cout << Color::BOLD << "  ¡Gracias por practicar!" << Color::RESET << "\n";
                std::cout << "  Seguí estudiando y practicando C++\n";
                std::cout << "\n";
                std::cout << Color::YELLOW << "  Desarrollado por: " << Color::BOLD << "nicomaure.com.ar" << Color::RESET << "\n";
                std::cout << Color::CYAN << "  Para Tecnicaturas Universitarias" << Color::RESET << "\n";
                std::cout << Color::CYAN << "  en Informática" << Color::RESET << "\n";
                std::cout << Color::GREEN << "════════════════════════════════════════" << Color::RESET << "\n\n";
                return 0;
            default: 
                mensajeInfo("Opción inválida."); 
                break;
        }

        if (op != 0) {
            pausa();
        }
    }
}
