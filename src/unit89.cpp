#include "unit89.h"
#include "utils.h"
#include "progress.h"
#include <chrono>
#include <vector>
#include <iomanip>
#include <map>

// ═══════════════════════════════════════════════════════════════════════════
// RECURSIVIDAD - FIBONACCI
// ═══════════════════════════════════════════════════════════════════════════

static int llamadasFib = 0;

static long long fib(int n, bool conTraza = false, int nivel = 0) {
    llamadasFib++;
    std::string indent(nivel * 2, ' ');
    
    if (conTraza) {
        std::cout << indent << "fib(" << n << ") llamado\n";
    }
    
    if(n <= 0) {
        if (conTraza) std::cout << indent << "└─ Caso base: fib(0) = 0\n";
        return 0;
    }
    if(n == 1) {
        if (conTraza) std::cout << indent << "└─ Caso base: fib(1) = 1\n";
        return 1;
    }
    
    if (conTraza) {
        std::cout << indent << "├─ Necesito fib(" << n-1 << ") + fib(" << n-2 << ")\n";
    }
    
    long long r1 = fib(n-1, conTraza, nivel + 1);
    long long r2 = fib(n-2, conTraza, nivel + 1);
    
    if (conTraza) {
        std::cout << indent << "└─ fib(" << n << ") = " << r1 << " + " << r2 << " = " << (r1+r2) << "\n";
    }
    
    return r1 + r2;
}

// Versión optimizada con memoización
static std::map<int, long long> memo;
static long long fibMemo(int n) {
    if(n <= 0) return 0;
    if(n == 1) return 1;
    
    if (memo.find(n) != memo.end()) {
        return memo[n];  // Ya lo calculé antes
    }
    
    memo[n] = fibMemo(n-1) + fibMemo(n-2);
    return memo[n];
}

void ejercicio17_recursividad_fibonacci() {
    titulo("Ejercicio 18 (Unidad 8): Recursividad (Fibonacci)");
    
    // ═══════════════════════════════════════════════════════════════════════
    // TEORÍA EXTENDIDA
    // ═══════════════════════════════════════════════════════════════════════
    teoria("Funciones Recursivas", 
        "Una función que SE LLAMA A SÍ MISMA para resolver un problema.\n"
        "    Divide el problema en subproblemas más pequeños del mismo tipo.\n"
        "    DEBE tener un CASO BASE para detenerse (sino: bucle infinito).");
    
    std::cout << Color::YELLOW << ">>> ANALOGÍA:" << Color::RESET << "\n";
    std::cout << "    Pensá en las muñecas rusas (matrioskas):\n";
    std::cout << "    • Abrís una muñeca → encontrás otra más chica adentro\n";
    std::cout << "    • Abrís esa → otra más chica\n";
    std::cout << "    • Eventualmente llegás a la muñeca más pequeña (caso base)\n";
    std::cout << "    • Ahí dejás de abrir\n\n";

    std::cout << Color::CYAN << ">>> ESTRUCTURA DE UNA FUNCIÓN RECURSIVA:" << Color::RESET << "\n";
    std::cout << "    1. CASO BASE: Condición que detiene la recursión\n";
    std::cout << "    2. CASO RECURSIVO: La función se llama a sí misma\n";
    std::cout << "       con un problema 'más pequeño'\n\n";

    std::cout << Color::CYAN << ">>> SECUENCIA DE FIBONACCI:" << Color::RESET << "\n";
    std::cout << "    0, 1, 1, 2, 3, 5, 8, 13, 21, 34, ...\n";
    std::cout << "    Cada número es la SUMA de los dos anteriores:\n";
    std::cout << "    F(0) = 0\n";
    std::cout << "    F(1) = 1\n";
    std::cout << "    F(n) = F(n-1) + F(n-2)   para n >= 2\n\n";

    std::cout << Color::CYAN << ">>> EJEMPLO: F(5)" << Color::RESET << "\n";
    std::cout << "                    F(5)\n";
    std::cout << "                   /    \\\n";
    std::cout << "                F(4)    F(3)\n";
    std::cout << "               /   \\    /   \\\n";
    std::cout << "            F(3)  F(2) F(2) F(1)\n";
    std::cout << "           /  \\   / \\\n";
    std::cout << "        F(2) F(1)...\n";
    std::cout << "    ¡Muchas llamadas repetidas! (ineficiente)\n\n";

    mostrarAlgoritmo(
        "// ═══════════════════════════════════════════════════════════\n"
        "// FIBONACCI RECURSIVO\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "long long fibonacci(int n) {\n"
        "    // ═══════════════════════════════════════════════════════\n"
        "    // CASO BASE: Los valores conocidos (sin recursión)\n"
        "    // ═══════════════════════════════════════════════════════\n"
        "    if (n <= 0) return 0;   // F(0) = 0\n"
        "    if (n == 1) return 1;   // F(1) = 1\n"
        "\n"
        "    // ═══════════════════════════════════════════════════════\n"
        "    // CASO RECURSIVO: La definición matemática\n"
        "    // ═══════════════════════════════════════════════════════\n"
        "    return fibonacci(n-1) + fibonacci(n-2);\n"
        "    //            │              │\n"
        "    //            │              └─ Problema 'más pequeño' (n-2)\n"
        "    //            └─ Problema 'más pequeño' (n-1)\n"
        "    //\n"
        "    // La recursión eventualmente llega a n=0 o n=1 (casos base)\n"
        "}"
    );

    explicacion({
        "Caso base (n <= 1): Valores conocidos, no necesitan más cálculo.",
        "Caso recursivo (n >= 2): F(n) se define en términos de F(n-1) y F(n-2).",
        "Cada llamada genera DOS llamadas más, formando un árbol de llamadas.",
        "El problema: ¡Calculamos F(3) muchas veces! (subproblemas repetidos).",
        "Complejidad: O(2^n) - ¡exponencial! Muy lento para n grandes.",
        "Solución (memoización): Guardar resultados ya calculados."
    });

    std::cout << Color::CYAN << ">>> ERRORES COMUNES EN RECURSIÓN:" << Color::RESET << "\n";
    std::cout << "  • Olvidar el caso base → ¡Stack Overflow!\n";
    std::cout << "  • Caso recursivo que no reduce el problema → bucle infinito\n";
    std::cout << "  • No retornar el valor de la llamada recursiva\n\n";

    subtitulo("DEMOSTRACIÓN: Fibonacci con traza");
    std::cout << Color::YELLOW << "  (Vamos a ver cómo se ejecuta la recursión)\n" << Color::RESET;
    std::cout << "  Nota: Para n > 6, no mostramos traza (sería muy larga)\n\n";
    
    int n = leerEntero("n (recomendado 0-40, con traza hasta 6): ");
    
    bool mostrarTraza = (n <= 6);
    
    llamadasFib = 0;
    
    if (mostrarTraza) {
        std::cout << "\n" << Color::CYAN << ">>> ÁRBOL DE LLAMADAS RECURSIVAS:" << Color::RESET << "\n";
    }
    
    auto t0 = std::chrono::high_resolution_clock::now();
    long long f = fib(n, mostrarTraza);
    auto t1 = std::chrono::high_resolution_clock::now();
    auto dt = std::chrono::duration_cast<std::chrono::microseconds>(t1-t0).count();
    
    std::cout << "\n" << Color::CYAN << ">>> RESULTADO:" << Color::RESET << "\n";
    std::cout << "  F(" << n << ") = " << Color::BOLD << Color::GREEN << f << Color::RESET << "\n";
    std::cout << "  Llamadas recursivas totales: " << Color::YELLOW << llamadasFib << Color::RESET << "\n";
    std::cout << "  Tiempo de ejecución: " << dt << " microsegundos\n";
    
    // Mostrar comparación con versión optimizada
    if (n >= 10) {
        memo.clear();
        auto t2 = std::chrono::high_resolution_clock::now();
        long long fOptim = fibMemo(n);
        auto t3 = std::chrono::high_resolution_clock::now();
        auto dtOptim = std::chrono::duration_cast<std::chrono::microseconds>(t3-t2).count();
        
        std::cout << "\n" << Color::YELLOW << ">>> COMPARACIÓN CON MEMOIZACIÓN:" << Color::RESET << "\n";
        std::cout << "  Versión recursiva simple:  " << dt << " us, " << llamadasFib << " llamadas\n";
        std::cout << "  Versión con memoización:   " << dtOptim << " us, " << memo.size() << " cálculos únicos\n";
        
        if (dt > 0 && dtOptim > 0) {
            std::cout << "  Mejora: ~" << (dt / std::max(dtOptim, 1L)) << "x más rápido\n";
        }
    }
    
    // Tabla de primeros valores
    std::cout << "\n" << Color::CYAN << ">>> PRIMEROS VALORES DE FIBONACCI:" << Color::RESET << "\n";
    std::cout << "  ┌─────┬─────────┐\n";
    std::cout << "  │  n  │  F(n)   │\n";
    std::cout << "  ├─────┼─────────┤\n";
    for (int i = 0; i <= std::min(10, n); i++) {
        std::cout << "  │ " << std::setw(3) << i << " │ " << std::setw(7) << fibMemo(i) << " │\n";
    }
    std::cout << "  └─────┴─────────┘\n";
    
    ProgressManager pm; pm.marcarCompletado(18);
}

// ═══════════════════════════════════════════════════════════════════════════
// EFICIENCIA Y COMPLEJIDAD ALGORÍTMICA
// ═══════════════════════════════════════════════════════════════════════════

struct Stats { long long cmp=0, mov=0; };

static Stats bubble(std::vector<int>& v, bool conTraza = false) {
    Stats s;
    int n = v.size();
    
    for(int i = 0; i < n; i++) {
        if (conTraza && n <= 10) {
            std::cout << "  Pasada " << i+1 << ": ";
            for (int x : v) std::cout << x << " ";
            std::cout << "\n";
        }
        
        for(int j = 0; j < n-1-i; j++) {
            s.cmp++;
            if(v[j] > v[j+1]) {
                int t = v[j]; 
                v[j] = v[j+1]; 
                v[j+1] = t;
                s.mov++;
            }
        }
    }
    return s;
}

// Insertion Sort para comparar
static Stats insertion(std::vector<int>& v) {
    Stats s;
    int n = v.size();
    
    for(int i = 1; i < n; i++) {
        int key = v[i];
        int j = i - 1;
        
        while(j >= 0 && v[j] > key) {
            s.cmp++;
            v[j+1] = v[j];
            s.mov++;
            j--;
        }
        if (j >= 0) s.cmp++;  // Última comparación que falló
        
        v[j+1] = key;
        s.mov++;
    }
    return s;
}

// Selection Sort para comparar
static Stats selection(std::vector<int>& v) {
    Stats s;
    int n = v.size();
    
    for(int i = 0; i < n-1; i++) {
        int minIdx = i;
        
        for(int j = i+1; j < n; j++) {
            s.cmp++;
            if(v[j] < v[minIdx]) {
                minIdx = j;
            }
        }
        
        if(minIdx != i) {
            int t = v[i];
            v[i] = v[minIdx];
            v[minIdx] = t;
            s.mov++;
        }
    }
    return s;
}

void ejercicio23_eficiencia_comparar_ordenamientos() {
    titulo("Ejercicio 24 (Unidad 9): Eficiencia y Notación Big O");
    
    // ═══════════════════════════════════════════════════════════════════════
    // TEORÍA EXTENDIDA
    // ═══════════════════════════════════════════════════════════════════════
    teoria("Complejidad Algorítmica - Big O", 
        "Mide qué tan rápido CRECE el trabajo al aumentar el tamaño de entrada (N).\n"
        "    No medimos segundos (varían por hardware), sino OPERACIONES.\n"
        "    Nos interesa el PEOR CASO y cómo escala.");
    
    std::cout << Color::YELLOW << ">>> ANALOGÍA:" << Color::RESET << "\n";
    std::cout << "    Pensá en buscar una palabra en un diccionario:\n";
    std::cout << "    • O(N): Leer página por página desde el inicio (lento)\n";
    std::cout << "    • O(log N): Abrir a la mitad, ir a la mitad correcta... (rápido)\n";
    std::cout << "    Si el diccionario duplica su tamaño:\n";
    std::cout << "    • O(N): El trabajo se DUPLICA\n";
    std::cout << "    • O(log N): Solo UN paso más\n\n";

    std::cout << Color::CYAN << ">>> COMPLEJIDADES COMUNES:" << Color::RESET << "\n";
    std::cout << "    ┌───────────┬──────────────────┬────────────────────────────────┐\n";
    std::cout << "    │  Big O    │  Nombre          │  Ejemplo                       │\n";
    std::cout << "    ├───────────┼──────────────────┼────────────────────────────────┤\n";
    std::cout << "    │  O(1)     │  Constante       │  Acceder a array[i]            │\n";
    std::cout << "    │  O(log n) │  Logarítmica     │  Búsqueda binaria              │\n";
    std::cout << "    │  O(n)     │  Lineal          │  Recorrer un array             │\n";
    std::cout << "    │  O(n log n)│ Lineal-logarítm │  Merge Sort, Quick Sort        │\n";
    std::cout << "    │  O(n²)    │  Cuadrática      │  Bubble Sort, dos for anidados │\n";
    std::cout << "    │  O(2ⁿ)    │  Exponencial     │  Fibonacci recursivo           │\n";
    std::cout << "    └───────────┴──────────────────┴────────────────────────────────┘\n\n";

    std::cout << Color::CYAN << ">>> ¿QUÉ SIGNIFICA PARA N=1000?" << Color::RESET << "\n";
    std::cout << "    O(1):      1 operación\n";
    std::cout << "    O(log n):  ~10 operaciones\n";
    std::cout << "    O(n):      1,000 operaciones\n";
    std::cout << "    O(n log n): ~10,000 operaciones\n";
    std::cout << "    O(n²):     1,000,000 operaciones  ← ¡Un millón!\n";
    std::cout << "    O(2ⁿ):     IMPOSIBLE de calcular\n\n";

    std::cout << Color::CYAN << ">>> ALGORITMOS DE ORDENAMIENTO:" << Color::RESET << "\n";
    std::cout << "    Bubble Sort:    O(n²) - Simple pero lento\n";
    std::cout << "    Selection Sort: O(n²) - Menos intercambios\n";
    std::cout << "    Insertion Sort: O(n²) - Bueno para casi ordenados\n";
    std::cout << "    Merge Sort:     O(n log n) - Eficiente, usa memoria extra\n";
    std::cout << "    Quick Sort:     O(n log n) promedio - Muy usado en la práctica\n\n";

    mostrarAlgoritmo(
        "// ═══════════════════════════════════════════════════════════\n"
        "// ANÁLISIS DE BUBBLE SORT\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "void bubbleSort(vector<int>& v) {\n"
        "    int n = v.size();\n"
        "\n"
        "    // Bucle externo: N iteraciones\n"
        "    for (int i = 0; i < n; i++) {\n"
        "\n"
        "        // Bucle interno: N-1, N-2, ... , 1 iteraciones\n"
        "        for (int j = 0; j < n-1-i; j++) {\n"
        "\n"
        "            comparaciones++;    // Siempre comparamos\n"
        "\n"
        "            if (v[j] > v[j+1]) {\n"
        "                swap(v[j], v[j+1]);\n"
        "                movimientos++;  // Solo si intercambiamos\n"
        "            }\n"
        "        }\n"
        "    }\n"
        "}\n"
        "\n"
        "// Comparaciones: (n-1) + (n-2) + ... + 1 = n(n-1)/2 ≈ n²/2\n"
        "// Por eso decimos que es O(n²)"
    );

    explicacion({
        "Comparaciones: Cuántas veces preguntamos 'v[j] > v[j+1]?'",
        "Movimientos: Cuántas veces intercambiamos elementos.",
        "En el peor caso (array ordenado al revés), hacemos N²/2 comparaciones.",
        "Ignoramos constantes y términos menores → O(n²).",
        "Si N se duplica, el trabajo se CUADRUPLICA.",
        "Para N grande, la diferencia entre O(n²) y O(n log n) es ENORME."
    });

    std::cout << Color::CYAN << ">>> ¿POR QUÉ IMPORTA?" << Color::RESET << "\n";
    std::cout << "  Para 10 elementos: Cualquier algoritmo sirve\n";
    std::cout << "  Para 10,000 elementos: O(n²) empieza a ser lento\n";
    std::cout << "  Para 1,000,000 elementos: O(n²) puede tardar HORAS\n";
    std::cout << "  ¡La eficiencia importa cuando los datos crecen!\n\n";

    subtitulo("DEMOSTRACIÓN: Comparación de algoritmos");
    std::cout << Color::YELLOW << "  (Vamos a ordenar el mismo vector con 3 algoritmos y comparar)\n" << Color::RESET;
    
    int n = leerEntero("Tamaño del vector (recomendado 10-10000): ");
    if (n < 1) n = 1;
    if (n > 50000) {
        std::cout << Color::YELLOW << "  (Reduciendo a 50000 para no tardar mucho)\n" << Color::RESET;
        n = 50000;
    }
    
    // Generar vector aleatorio
    std::vector<int> original(n);
    for(int i = 0; i < n; i++) {
        original[i] = rand() % 10000;
    }
    
    if (n <= 20) {
        std::cout << "\n" << Color::CYAN << ">>> VECTOR ORIGINAL:" << Color::RESET << "\n  ";
        for (int x : original) std::cout << x << " ";
        std::cout << "\n";
    }
    
    // Probar Bubble Sort
    std::vector<int> v1 = original;
    auto t0 = std::chrono::high_resolution_clock::now();
    Stats sBubble = bubble(v1, n <= 10);
    auto t1 = std::chrono::high_resolution_clock::now();
    auto dtBubble = std::chrono::duration_cast<std::chrono::microseconds>(t1-t0).count();
    
    // Probar Insertion Sort
    std::vector<int> v2 = original;
    t0 = std::chrono::high_resolution_clock::now();
    Stats sInsertion = insertion(v2);
    t1 = std::chrono::high_resolution_clock::now();
    auto dtInsertion = std::chrono::duration_cast<std::chrono::microseconds>(t1-t0).count();
    
    // Probar Selection Sort
    std::vector<int> v3 = original;
    t0 = std::chrono::high_resolution_clock::now();
    Stats sSelection = selection(v3);
    t1 = std::chrono::high_resolution_clock::now();
    auto dtSelection = std::chrono::duration_cast<std::chrono::microseconds>(t1-t0).count();
    
    // Mostrar resultados
    std::cout << "\n" << Color::CYAN << ">>> RESULTADOS PARA N = " << n << ":" << Color::RESET << "\n";
    std::cout << "  ┌─────────────────┬──────────────────┬──────────────────┬──────────────┐\n";
    std::cout << "  │   Algoritmo     │  Comparaciones   │   Movimientos    │   Tiempo     │\n";
    std::cout << "  ├─────────────────┼──────────────────┼──────────────────┼──────────────┤\n";
    std::cout << "  │ Bubble Sort     │ " << std::setw(16) << sBubble.cmp << " │ " 
              << std::setw(16) << sBubble.mov << " │ " << std::setw(9) << dtBubble << " us │\n";
    std::cout << "  │ Insertion Sort  │ " << std::setw(16) << sInsertion.cmp << " │ " 
              << std::setw(16) << sInsertion.mov << " │ " << std::setw(9) << dtInsertion << " us │\n";
    std::cout << "  │ Selection Sort  │ " << std::setw(16) << sSelection.cmp << " │ " 
              << std::setw(16) << sSelection.mov << " │ " << std::setw(9) << dtSelection << " us │\n";
    std::cout << "  └─────────────────┴──────────────────┴──────────────────┴──────────────┘\n";
    
    // Análisis teórico
    long long teoricoCmp = (long long)n * (n-1) / 2;
    std::cout << "\n" << Color::YELLOW << ">>> ANÁLISIS:" << Color::RESET << "\n";
    std::cout << "  Comparaciones teóricas O(n²): n(n-1)/2 = " << teoricoCmp << "\n";
    std::cout << "  \n";
    std::cout << "  • Bubble Sort: Siempre hace n²/2 comparaciones.\n";
    std::cout << "  • Selection Sort: Siempre hace n²/2 comparaciones, pero menos movimientos.\n";
    std::cout << "  • Insertion Sort: Menos comparaciones si el array está 'casi ordenado'.\n";
    
    if (n <= 20) {
        std::cout << "\n" << Color::CYAN << ">>> VECTOR ORDENADO:" << Color::RESET << "\n  ";
        for (int x : v1) std::cout << x << " ";
        std::cout << "\n";
    }
    
    // Sugerencia para probar
    std::cout << "\n" << Color::GREEN << ">>> PROBÁ CON DIFERENTES VALORES DE N:" << Color::RESET << "\n";
    std::cout << "  N=100   → Comparaciones ≈ 5,000\n";
    std::cout << "  N=1000  → Comparaciones ≈ 500,000\n";
    std::cout << "  N=10000 → Comparaciones ≈ 50,000,000\n";
    std::cout << "  ¡Observá cómo el tiempo crece mucho más rápido que N!\n";
    
    ProgressManager pm; pm.marcarCompletado(24);
}
