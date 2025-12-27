#include "unit2.h"
#include "utils.h"
#include "progress.h"
#include <iomanip>
#include <cmath>

// ═══════════════════════════════════════════════════════════════════════════
// FUNCIONES AUXILIARES (definidas antes de usarlas)
// ═══════════════════════════════════════════════════════════════════════════

static long long factorial(int n) {
    long long r = 1;
    for (int i = 2; i <= n; i++) r *= i;
    return r;
}

static bool esPrimo(int n) {
    if (n <= 1) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;
    for (int d = 3; 1LL * d * d <= n; d += 2) {
        if (n % d == 0) return false;
    }
    return true;
}

void ejercicio06_factorial() {
    titulo("Ejercicio 09 (Unidad 2): Factorial con Función");
    
    // ═══════════════════════════════════════════════════════════════════════
    // TEORÍA EXTENDIDA
    // ═══════════════════════════════════════════════════════════════════════
    teoria("Funciones: Modularización del Código", 
        "Una FUNCIÓN es un bloque de código con nombre que realiza una tarea específica.\n"
        "    Permite REUTILIZAR código sin repetirlo.\n"
        "    Puede recibir PARÁMETROS (datos de entrada) y RETORNAR un resultado.");
    
    std::cout << Color::YELLOW << ">>> ANALOGÍA:" << Color::RESET << "\n";
    std::cout << "    Una función es como una máquina expendedora:\n";
    std::cout << "    1. Le das algo (parámetros): una moneda\n";
    std::cout << "    2. Hace algo internamente: procesa la selección\n";
    std::cout << "    3. Te devuelve algo (return): una bebida\n\n";

    std::cout << Color::CYAN << ">>> ¿QUÉ ES EL FACTORIAL?" << Color::RESET << "\n";
    std::cout << "    n! = n × (n-1) × (n-2) × ... × 2 × 1\n";
    std::cout << "    Ejemplos:\n";
    std::cout << "    • 5! = 5 × 4 × 3 × 2 × 1 = 120\n";
    std::cout << "    • 3! = 3 × 2 × 1 = 6\n";
    std::cout << "    • 1! = 1\n";
    std::cout << "    • 0! = 1 (por convención matemática)\n\n";

    mostrarAlgoritmo(
        "// ═══════════════════════════════════════════════════════════\n"
        "// DECLARACIÓN DE LA FUNCIÓN\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "long long factorial(int n) {\n"
        "//   │        │         │\n"
        "//   │        │         └─ PARÁMETRO: dato que recibe\n"
        "//   │        └─ NOMBRE de la función\n"
        "//   └─ TIPO DE RETORNO: qué tipo de dato devuelve\n"
        "\n"
        "    long long resultado = 1;  // Empezamos con 1 (elemento neutro)\n"
        "\n"
        "    for (int i = 2; i <= n; i++) {\n"
        "        resultado = resultado * i;  // Multiplicamos acumulando\n"
        "    //  resultado *= i;  (forma abreviada)\n"
        "    }\n"
        "\n"
        "    return resultado;  // DEVOLVEMOS el valor calculado\n"
        "}\n"
        "\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "// USO DE LA FUNCIÓN (en main o donde sea)\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "int numero = 5;\n"
        "long long result = factorial(numero);  // LLAMADA a la función\n"
        "//                 │          │\n"
        "//                 │          └─ ARGUMENTO: el valor que pasamos\n"
        "//                 └─ El programa 'salta' a la función\n"
        "\n"
        "cout << result;  // Imprime 120"
    );

    explicacion({
        "long long: Tipo de dato para enteros MUY grandes (hasta ~9 trillones). Factorial crece rápido.",
        "factorial(int n): La función se llama 'factorial' y recibe un entero 'n'.",
        "Parámetro vs Argumento: El parámetro es 'n' (en la definición). El argumento es el valor real (ej: 5).",
        "resultado = 1: El factorial de 0 es 1, y 1 es el neutro de la multiplicación.",
        "i = 2: Empezamos en 2 porque multiplicar por 1 no cambia nada.",
        "resultado *= i: Atajo para resultado = resultado * i.",
        "return resultado: TERMINA la función y devuelve el valor a quien la llamó."
    });
    
    std::cout << Color::CYAN << ">>> FLUJO DE EJECUCIÓN:" << Color::RESET << "\n";
    std::cout << "  main()                    factorial(5)\n";
    std::cout << "    │                            │\n";
    std::cout << "    │  factorial(5)              │ resultado=1\n";
    std::cout << "    │ ─────────────────────────► │ i=2: resultado=2\n";
    std::cout << "    │                            │ i=3: resultado=6\n";
    std::cout << "    │                            │ i=4: resultado=24\n";
    std::cout << "    │       return 120           │ i=5: resultado=120\n";
    std::cout << "    │ ◄───────────────────────── │ return 120\n";
    std::cout << "    │                            \n";
    std::cout << "    │ result = 120               \n\n";

    std::cout << Color::RED << ">>> ¡CUIDADO!" << Color::RESET << "\n";
    std::cout << "  • 20! = 2,432,902,008,176,640,000 (cabe en long long)\n";
    std::cout << "  • 21! = desborda long long (overflow)\n";
    std::cout << "  • Para n > 20, necesitarías bibliotecas de precisión arbitraria.\n\n";

    subtitulo("AHORA VOS PROBÁ:");
    std::cout << Color::YELLOW << "  (Tip: probá 0, 1, 5, 10, 20)\n" << Color::RESET;
    
    int n;
    while (true) {
        n = leerEntero("Ingresá n (0..20): ");
        if (0 <= n && n <= 20) break;
        std::cout << Color::RED << "  n debe estar entre 0 y 20 (para evitar overflow)\n" << Color::RESET;
    }

    // TRAZA PASO A PASO
    std::cout << "\n" << Color::YELLOW << ">>> TRAZA DE factorial(" << n << "):" << Color::RESET << "\n";
    std::cout << "  ╔════════╦═══════════════════════════╦══════════════════════════╗\n";
    std::cout << "  ║ Paso   ║ Operación                 ║ Valor de resultado       ║\n";
    std::cout << "  ╠════════╬═══════════════════════════╬══════════════════════════╣\n";
    std::cout << "  ║ inicio ║ resultado = 1             ║ 1                        ║\n";
    
    long long r = 1;
    for (int i = 2; i <= n; i++) {
        long long rAnterior = r;
        r *= i;
        std::cout << "  ║  i=" << std::setw(2) << i << "  ║ " << std::setw(10) << rAnterior << " × " << std::setw(2) << i 
                  << " =          ║ " << std::setw(24) << r << " ║\n";
    }
    std::cout << "  ╠════════╬═══════════════════════════╬══════════════════════════╣\n";
    std::cout << "  ║ return ║ devolver resultado        ║ " << std::setw(24) << r << " ║\n";
    std::cout << "  ╚════════╩═══════════════════════════╩══════════════════════════╝\n";

    long long resultado = factorial(n);
    
    std::cout << "\n" << Color::CYAN << ">>> RESULTADO:" << Color::RESET << "\n";
    std::cout << "  " << n << "! = " << Color::GREEN << Color::BOLD << resultado << Color::RESET << "\n";
    
    // Mostrar la multiplicación completa
    if (n > 0 && n <= 10) {
        std::cout << "\n  Verificación: " << n << "! = ";
        for (int i = n; i >= 1; i--) {
            std::cout << i;
            if (i > 1) std::cout << " × ";
        }
        std::cout << " = " << resultado << "\n";
    }
    
    ProgressManager pm; pm.marcarCompletado(9);
}

void ejercicio08_esPrimo_y_contar() {
    titulo("Ejercicio 08 (Unidad 2): Función Booleana - Números Primos");
    
    // ═══════════════════════════════════════════════════════════════════════
    // TEORÍA EXTENDIDA
    // ═══════════════════════════════════════════════════════════════════════
    teoria("Funciones Booleanas (bool)", 
        "Una función BOOLEANA devuelve solo dos valores posibles: true (verdadero) o false (falso).\n"
        "    Son perfectas para responder PREGUNTAS del tipo SÍ/NO.");
    
    std::cout << Color::YELLOW << ">>> ¿QUÉ ES UN NÚMERO PRIMO?" << Color::RESET << "\n";
    std::cout << "    Un número primo solo es divisible por 1 y por sí mismo.\n";
    std::cout << "    • 2 es primo (solo divisible por 1 y 2)\n";
    std::cout << "    • 4 NO es primo (divisible por 1, 2 y 4)\n";
    std::cout << "    • 7 es primo (solo divisible por 1 y 7)\n";
    std::cout << "    • 9 NO es primo (divisible por 1, 3 y 9)\n\n";

    std::cout << Color::CYAN << ">>> OPTIMIZACIÓN CLAVE:" << Color::RESET << "\n";
    std::cout << "    No necesitamos probar TODOS los divisores hasta n.\n";
    std::cout << "    Solo hasta √n (raíz cuadrada de n).\n";
    std::cout << "    ¿Por qué? Si n = a × b, entonces uno de ellos es ≤ √n.\n";
    std::cout << "    Ejemplo: 36 = 6×6 = 4×9 = 3×12 = 2×18\n";
    std::cout << "    Solo necesitamos probar 2, 3, 4, 5, 6 (hasta √36 = 6)\n\n";

    mostrarAlgoritmo(
        "bool esPrimo(int n) {\n"
        "//│\n"
        "//└─ Tipo bool: devuelve true o false\n"
        "\n"
        "    // Casos especiales\n"
        "    if (n <= 1) return false;  // 0 y 1 NO son primos\n"
        "    if (n == 2) return true;   // 2 es el único primo par\n"
        "    if (n % 2 == 0) return false;  // Otros pares no son primos\n"
        "\n"
        "    // Probar divisores impares desde 3 hasta √n\n"
        "    for (int d = 3; d * d <= n; d += 2) {\n"
        "    //              │         │\n"
        "    //              │         └─ d += 2: saltar de 2 en 2 (solo impares)\n"
        "    //              └─ d*d <= n: equivale a d <= √n (evita calcular raíz)\n"
        "\n"
        "        if (n % d == 0) return false;  // Encontramos divisor → NO primo\n"
        "    }\n"
        "\n"
        "    return true;  // Ningún divisor encontrado → ES primo\n"
        "}"
    );

    explicacion({
        "bool: Tipo de dato booleano. Solo puede ser true (1) o false (0).",
        "return false (temprano): Si encontramos que NO es primo, salimos inmediatamente.",
        "n == 2: El 2 es especial porque es el ÚNICO número primo par.",
        "n % 2 == 0: Si n es par (y no es 2), tiene divisor 2 → no es primo.",
        "d = 3; d += 2: Empezamos en 3 y saltamos de 2 en 2 (3, 5, 7, 9...) para solo probar impares.",
        "d * d <= n: Truco para evitar calcular √n. Es equivalente a d <= √n.",
        "Si el bucle termina sin encontrar divisor, entonces n ES primo."
    });
    
    std::cout << Color::CYAN << ">>> ¿CÓMO SE USA UNA FUNCIÓN BOOL?" << Color::RESET << "\n";
    std::cout << "    if (esPrimo(7)) {\n";
    std::cout << "        cout << \"7 es primo\";\n";
    std::cout << "    }\n";
    std::cout << "    // La función devuelve true, entonces entramos al if\n\n";

    subtitulo("AHORA VOS PROBÁ:");
    std::cout << Color::YELLOW << "  (Tip: probá 2, 7, 9, 17, 100)\n" << Color::RESET;
    
    int n;
    while (true) {
        n = leerEntero("Ingresá n (>= 1): ");
        if (n >= 1) break;
        std::cout << Color::RED << "  n debe ser >= 1\n" << Color::RESET;
    }

    // TRAZA DE LA FUNCIÓN esPrimo
    std::cout << "\n" << Color::YELLOW << ">>> TRAZA DE esPrimo(" << n << "):" << Color::RESET << "\n";
    
    if (n <= 1) {
        std::cout << "  Paso 1: ¿n <= 1? → ¿" << n << " <= 1? → SÍ\n";
        std::cout << "  → return false (0 y 1 no son primos)\n";
    } else if (n == 2) {
        std::cout << "  Paso 1: ¿n <= 1? → NO\n";
        std::cout << "  Paso 2: ¿n == 2? → SÍ\n";
        std::cout << "  → return true (2 es primo)\n";
    } else if (n % 2 == 0) {
        std::cout << "  Paso 1: ¿n <= 1? → NO\n";
        std::cout << "  Paso 2: ¿n == 2? → NO\n";
        std::cout << "  Paso 3: ¿n % 2 == 0? → ¿" << n << " es par? → SÍ\n";
        std::cout << "  → return false (los pares mayores a 2 no son primos)\n";
    } else {
        std::cout << "  Paso 1: ¿n <= 1? → NO\n";
        std::cout << "  Paso 2: ¿n == 2? → NO\n";
        std::cout << "  Paso 3: ¿n % 2 == 0? → NO (es impar)\n";
        std::cout << "  Paso 4: Probar divisores impares desde 3 hasta √" << n << " ≈ " << std::fixed << std::setprecision(1) << sqrt(n) << "\n\n";
        
        std::cout << "  ┌────────┬─────────────┬──────────────┬─────────────────────┐\n";
        std::cout << "  │  d     │ d × d       │ d×d <= " << std::setw(4) << n << "?  │ n % d = 0?          │\n";
        std::cout << "  ├────────┼─────────────┼──────────────┼─────────────────────┤\n";
        
        bool encontrado = false;
        for (int d = 3; d * d <= n; d += 2) {
            bool esDivisor = (n % d == 0);
            std::cout << "  │  d=" << std::setw(2) << d << "  │  " << std::setw(2) << d << " × " << std::setw(2) << d << " = " << std::setw(3) << (d*d) 
                      << "  │     " << ((d*d <= n) ? "SÍ" : "NO") << "       │ " << n << " % " << d << " = " << (n % d);
            if (esDivisor) {
                std::cout << " → ¡DIVISOR! │\n";
                encontrado = true;
                break;
            } else {
                std::cout << " (no)       │\n";
            }
        }
        std::cout << "  └────────┴─────────────┴──────────────┴─────────────────────┘\n";
        
        if (encontrado) {
            std::cout << "  → return false (encontramos un divisor)\n";
        } else {
            std::cout << "  → return true (no encontramos ningún divisor)\n";
        }
    }

    bool primo = esPrimo(n);
    std::cout << "\n" << Color::CYAN << ">>> RESULTADO:" << Color::RESET << "\n";
    std::cout << "  " << n << (primo ? " ES " : " NO es ") << Color::BOLD << (primo ? Color::GREEN + "PRIMO" : Color::RED + "primo") << Color::RESET << "\n";

    // CONTAR PRIMOS EN UN RANGO
    std::cout << "\n" << Color::YELLOW << ">>> BONUS: Contar primos en [1.." << n << "]:" << Color::RESET << "\n";
    
    int cant = 0;
    std::string listaprimos = "";
    for (int i = 1; i <= n; i++) {
        if (esPrimo(i)) {
            cant++;
            if (!listaprimos.empty()) listaprimos += ", ";
            listaprimos += std::to_string(i);
        }
    }
    
    if (n <= 50) {
        std::cout << "  Primos encontrados: " << listaprimos << "\n";
    }
    std::cout << "  Cantidad de primos en [1.." << n << "] = " << Color::GREEN << Color::BOLD << cant << Color::RESET << "\n";
    
    ProgressManager pm; pm.marcarCompletado(8);
}
