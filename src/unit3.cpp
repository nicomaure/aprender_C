#include "unit3.h"
#include "utils.h"
#include "progress.h"
#include <vector>
#include <iomanip>

// ═══════════════════════════════════════════════════════════════════════════
// FUNCIONES AUXILIARES
// ═══════════════════════════════════════════════════════════════════════════

static std::vector<int> leerVectorN() {
    int n;
    while (true) {
        n = leerEntero("Ingresá N (cantidad de elementos, >= 1): ");
        if (n >= 1) break;
        std::cout << Color::RED << "  N debe ser >= 1\n" << Color::RESET;
    }

    std::vector<int> v;
    v.reserve(n);
    for (int i = 0; i < n; i++) {
        v.push_back(leerEntero("Elemento [" + std::to_string(i) + "]: "));
    }
    return v;
}

static void imprimirVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); i++) {
        if (i) std::cout << ", ";
        std::cout << v[i];
    }
    std::cout << "]";
}

void ejercicio09_vector_minmax_promedio() {
    titulo("Ejercicio 10 (Unidad 3): Vectores - Mínimo, Máximo y Promedio");
    
    // ═══════════════════════════════════════════════════════════════════════
    // TEORÍA EXTENDIDA
    // ═══════════════════════════════════════════════════════════════════════
    teoria("Vectores (Arreglos Dinámicos)", 
        "Un VECTOR es una colección ORDENADA de elementos del mismo tipo.\n"
        "    A diferencia de un arreglo tradicional (array), puede cambiar de tamaño.\n"
        "    Cada elemento tiene un ÍNDICE que empieza en 0.");
    
    std::cout << Color::YELLOW << ">>> ANALOGÍA:" << Color::RESET << "\n";
    std::cout << "    Pensá en un vector como un tren con vagones numerados:\n";
    std::cout << "    • Cada vagón guarda UN dato (del mismo tipo)\n";
    std::cout << "    • Los vagones están numerados desde 0: [0][1][2][3]...\n";
    std::cout << "    • Podés agregar o quitar vagones al final\n\n";

    std::cout << Color::CYAN << ">>> CREAR Y USAR UN VECTOR:" << Color::RESET << "\n";
    std::cout << "    vector<int> v;          // Vector vacío de enteros\n";
    std::cout << "    v.push_back(10);        // Agregar 10 al final → [10]\n";
    std::cout << "    v.push_back(20);        // Agregar 20 al final → [10, 20]\n";
    std::cout << "    v[0] = 5;               // Cambiar posición 0  → [5, 20]\n";
    std::cout << "    cout << v[1];           // Imprimir posición 1 → 20\n";
    std::cout << "    cout << v.size();       // Tamaño actual → 2\n\n";

    mostrarAlgoritmo(
        "// ═══════════════════════════════════════════════════════════\n"
        "// CREAR Y LLENAR UN VECTOR\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "vector<int> v;              // Vector vacío\n"
        "int n;\n"
        "cin >> n;                   // Leer cantidad de elementos\n"
        "\n"
        "for (int i = 0; i < n; i++) {\n"
        "    int x;\n"
        "    cin >> x;\n"
        "    v.push_back(x);         // Agregar al final del vector\n"
        "}\n"
        "\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "// ENCONTRAR MÍNIMO, MÁXIMO Y CALCULAR PROMEDIO\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "int minimo = v[0];          // Asumimos que el primero es el mínimo\n"
        "int maximo = v[0];          // Asumimos que el primero es el máximo\n"
        "long long suma = 0;\n"
        "\n"
        "for (int x : v) {           // Recorrer cada elemento del vector\n"
        "    if (x < minimo) minimo = x;  // ¿Encontramos uno más chico?\n"
        "    if (x > maximo) maximo = x;  // ¿Encontramos uno más grande?\n"
        "    suma += x;              // Acumulamos para el promedio\n"
        "}\n"
        "\n"
        "double promedio = (double)suma / v.size();"
    );

    explicacion({
        "vector<int> v: Crea un vector de enteros llamado 'v'. <int> indica el tipo de dato.",
        "v.push_back(x): Método que agrega 'x' al FINAL del vector. El tamaño aumenta en 1.",
        "v[0]: Accede al PRIMER elemento (índice 0). v[1] es el segundo, etc.",
        "v.size(): Método que devuelve la cantidad de elementos actuales.",
        "int minimo = v[0]: Empezamos asumiendo que el primer elemento es el mínimo.",
        "for (int x : v): For-each. 'x' toma el valor de cada elemento, uno por uno.",
        "if (x < minimo): Si encontramos un número más chico, actualizamos el mínimo."
    });
    
    std::cout << Color::RED << ">>> ¡CUIDADO CON LOS ÍNDICES!" << Color::RESET << "\n";
    std::cout << "  Si el vector tiene 5 elementos, los índices válidos son 0, 1, 2, 3, 4.\n";
    std::cout << "  Acceder a v[5] es un ERROR (índice fuera de rango).\n\n";

    std::cout << Color::CYAN << ">>> FORMAS DE RECORRER UN VECTOR:" << Color::RESET << "\n";
    std::cout << "  1) for (int i = 0; i < v.size(); i++) { ... v[i] ... }\n";
    std::cout << "  2) for (int x : v) { ... x ... }  (for-each, más simple)\n";
    std::cout << "  3) for (auto it = v.begin(); it != v.end(); it++) { ... *it ... }\n\n";

    subtitulo("AHORA VOS PROBÁ:");
    std::cout << Color::YELLOW << "  (Tip: probá con 5 elementos: 10, 3, 25, 7, 15)\n" << Color::RESET;
    
    std::vector<int> v = leerVectorN();

    // MOSTRAR EL VECTOR CON ÍNDICES
    std::cout << "\n" << Color::CYAN << ">>> VECTOR CREADO:" << Color::RESET << "\n";
    std::cout << "  Índices:  ";
    for (size_t i = 0; i < v.size(); i++) {
        std::cout << "[" << std::setw(2) << i << "] ";
    }
    std::cout << "\n  Valores:  ";
    for (size_t i = 0; i < v.size(); i++) {
        std::cout << " " << std::setw(2) << v[i] << "  ";
    }
    std::cout << "\n\n";

    // TRAZA PASO A PASO
    std::cout << Color::YELLOW << ">>> TRAZA - Buscando mínimo, máximo y suma:" << Color::RESET << "\n";
    std::cout << "  ┌───────┬─────────┬─────────┬─────────┬──────────────────────────────────┐\n";
    std::cout << "  │ Elem  │ Mínimo  │ Máximo  │  Suma   │ Explicación                      │\n";
    std::cout << "  ├───────┼─────────┼─────────┼─────────┼──────────────────────────────────┤\n";
    std::cout << "  │ v[0]=" << std::setw(2) << v[0] << " │ " << std::setw(6) << v[0] << "  │ " << std::setw(6) << v[0] << "  │ " << std::setw(6) << v[0] << "  │ Valores iniciales                │\n";

    int mn = v[0];
    int mx = v[0];
    long long suma = v[0];
    
    for (size_t i = 1; i < v.size(); i++) {
        int x = v[i];
        std::string explicacion = "";
        
        if (x < mn) {
            explicacion = std::to_string(x) + " < " + std::to_string(mn) + " -> nuevo min";
            mn = x;
        } else if (x > mx) {
            explicacion = std::to_string(x) + " > " + std::to_string(mx) + " -> nuevo max";
            mx = x;
        } else {
            explicacion = "sin cambios";
        }
        
        suma += x;
        
        std::cout << "  │ v[" << i << "]=" << std::setw(2) << x << " │ " << std::setw(6) << mn << "  │ " << std::setw(6) << mx << "  │ " << std::setw(6) << suma << "  │ " << std::setw(32) << std::left << explicacion << std::right << " │\n";
    }
    std::cout << "  └───────┴─────────┴─────────┴─────────┴──────────────────────────────────┘\n";

    double prom = static_cast<double>(suma) / v.size();
    
    std::cout << "\n" << Color::CYAN << ">>> RESULTADOS:" << Color::RESET << "\n";
    std::cout << "  Vector = "; imprimirVector(v); std::cout << "\n";
    std::cout << "  Tamaño = " << v.size() << " elementos\n";
    std::cout << "  Mínimo = " << Color::CYAN << mn << Color::RESET << "\n";
    std::cout << "  Máximo = " << Color::MAGENTA << mx << Color::RESET << "\n";
    std::cout << "  Suma   = " << suma << "\n";
    std::cout << "  Promedio = " << suma << " / " << v.size() << " = " << Color::GREEN << Color::BOLD << std::fixed << std::setprecision(2) << prom << Color::RESET << "\n";
    
    ProgressManager pm; pm.marcarCompletado(10);
}

void ejercicio10_matriz_suma_filas() {
    titulo("Ejercicio 11 (Unidad 3): Matrices - Suma por Filas");
    
    // ═══════════════════════════════════════════════════════════════════════
    // TEORÍA EXTENDIDA
    // ═══════════════════════════════════════════════════════════════════════
    teoria("Matrices (Vector de Vectores)", 
        "Una MATRIZ es como una tabla de filas × columnas.\n"
        "    En C++ la representamos como un vector de vectores.\n"
        "    Para acceder necesitamos DOS índices: fila y columna.");
    
    std::cout << Color::YELLOW << ">>> ANALOGÍA:" << Color::RESET << "\n";
    std::cout << "    Pensá en una matriz como una planilla de Excel:\n";
    std::cout << "    • Tiene FILAS (renglones horizontales)\n";
    std::cout << "    • Tiene COLUMNAS (verticales)\n";
    std::cout << "    • Cada celda se identifica por [fila][columna]\n\n";

    std::cout << Color::CYAN << ">>> EJEMPLO DE MATRIZ 3×4:" << Color::RESET << "\n";
    std::cout << "              col0  col1  col2  col3\n";
    std::cout << "    fila 0  [  1     2     3     4  ]\n";
    std::cout << "    fila 1  [  5     6     7     8  ]\n";
    std::cout << "    fila 2  [  9    10    11    12  ]\n\n";
    std::cout << "    matriz[1][2] = 7 (fila 1, columna 2)\n\n";

    mostrarAlgoritmo(
        "// ═══════════════════════════════════════════════════════════\n"
        "// CREAR UNA MATRIZ\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "int filas = 3, columnas = 4;\n"
        "\n"
        "// Vector de vectores: cada elemento del vector exterior es una fila\n"
        "vector<vector<int>> matriz(filas, vector<int>(columnas));\n"
        "//                    │              │\n"
        "//                    │              └─ Cada fila es un vector de 'columnas' enteros\n"
        "//                    └─ Crear 'filas' filas\n"
        "\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "// LLENAR LA MATRIZ (doble bucle)\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "for (int i = 0; i < filas; i++) {         // Bucle EXTERNO: filas\n"
        "    for (int j = 0; j < columnas; j++) {  // Bucle INTERNO: columnas\n"
        "        cin >> matriz[i][j];              // Leer cada celda\n"
        "    //        │     │  │\n"
        "    //        │     │  └─ Índice de COLUMNA (j)\n"
        "    //        │     └─ Índice de FILA (i)\n"
        "    //        └─ La matriz\n"
        "    }\n"
        "}\n"
        "\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "// SUMAR CADA FILA\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "for (int i = 0; i < filas; i++) {\n"
        "    int sumaFila = 0;\n"
        "    for (int j = 0; j < columnas; j++) {\n"
        "        sumaFila += matriz[i][j];  // Acumular elementos de la fila i\n"
        "    }\n"
        "    cout << \"Fila \" << i << \" suma = \" << sumaFila;\n"
        "}"
    );

    explicacion({
        "vector<vector<int>>: Es un vector donde cada elemento es OTRO vector de enteros.",
        "matriz(filas, vector<int>(columnas)): Crea 'filas' vectores, cada uno con 'columnas' elementos.",
        "Bucle externo (i): Controla en qué FILA estamos.",
        "Bucle interno (j): Controla en qué COLUMNA estamos dentro de esa fila.",
        "matriz[i][j]: Primero seleccionamos la fila [i], luego la columna [j].",
        "Para sumar una fila: fijamos 'i' y recorremos todas las 'j' de esa fila."
    });
    
    std::cout << Color::CYAN << ">>> ORDEN DE LLENADO:" << Color::RESET << "\n";
    std::cout << "  El doble bucle recorre así (para matriz 2×3):\n";
    std::cout << "  i=0, j=0 → i=0, j=1 → i=0, j=2 → (fila 0 completa)\n";
    std::cout << "  i=1, j=0 → i=1, j=1 → i=1, j=2 → (fila 1 completa)\n\n";

    subtitulo("AHORA VOS PROBÁ:");
    std::cout << Color::YELLOW << "  (Tip: probá una matriz 2×3 con valores 1,2,3,4,5,6)\n" << Color::RESET;
    
    int r;
    while (true) {
        r = leerEntero("Cantidad de FILAS: ");
        if (r >= 1) break;
        std::cout << Color::RED << "  Debe haber al menos 1 fila\n" << Color::RESET;
    }
    int c;
    while (true) {
        c = leerEntero("Cantidad de COLUMNAS: ");
        if (c >= 1) break;
        std::cout << Color::RED << "  Debe haber al menos 1 columna\n" << Color::RESET;
    }

    std::cout << "\n" << Color::CYAN << ">>> INGRESANDO VALORES:" << Color::RESET << "\n";
    std::cout << "  (Llenaremos fila por fila, de izquierda a derecha)\n\n";
    
    std::vector<std::vector<int>> m(r, std::vector<int>(c));
    for (int i = 0; i < r; i++) {
        std::cout << Color::YELLOW << "  --- Fila " << i << " ---\n" << Color::RESET;
        for (int j = 0; j < c; j++) {
            m[i][j] = leerEntero("  m[" + std::to_string(i) + "][" + std::to_string(j) + "] = ");
        }
    }

    // MOSTRAR LA MATRIZ VISUALMENTE
    std::cout << "\n" << Color::CYAN << ">>> MATRIZ CREADA:" << Color::RESET << "\n";
    std::cout << "         ";
    for (int j = 0; j < c; j++) {
        std::cout << "col" << j << "  ";
    }
    std::cout << "\n";
    
    for (int i = 0; i < r; i++) {
        std::cout << "  fila" << i << " [";
        for (int j = 0; j < c; j++) {
            std::cout << " " << std::setw(3) << m[i][j] << " ";
        }
        std::cout << "]\n";
    }

    // TRAZA DE SUMA POR FILAS
    std::cout << "\n" << Color::YELLOW << ">>> TRAZA - Calculando suma de cada fila:" << Color::RESET << "\n";
    
    long long sumaTotal = 0;
    for (int i = 0; i < r; i++) {
        std::cout << "  Fila " << i << ": ";
        long long sumaFila = 0;
        for (int j = 0; j < c; j++) {
            std::cout << m[i][j];
            sumaFila += m[i][j];
            if (j < c - 1) std::cout << " + ";
        }
        std::cout << " = " << Color::GREEN << sumaFila << Color::RESET << "\n";
        sumaTotal += sumaFila;
    }
    
    std::cout << "\n" << Color::CYAN << ">>> RESULTADOS:" << Color::RESET << "\n";
    std::cout << "  Dimensiones: " << r << " filas × " << c << " columnas\n";
    std::cout << "  Total de elementos: " << (r * c) << "\n";
    std::cout << "  Suma de TODOS los elementos: " << Color::BOLD << sumaTotal << Color::RESET << "\n";
    
    ProgressManager pm; pm.marcarCompletado(11);
}

struct Alumno {
    std::string nombre;
    int nota1 = 0;
    int nota2 = 0;
};

void ejercicio11_registros_alumnos() {
    titulo("Ejercicio 12 (Unidad 3): Estructuras (struct) - Registro de Alumnos");
    
    // ═══════════════════════════════════════════════════════════════════════
    // TEORÍA EXTENDIDA
    // ═══════════════════════════════════════════════════════════════════════
    teoria("Estructuras (struct) - Tipos de Dato Personalizados", 
        "Un STRUCT permite agrupar datos de DISTINTO tipo bajo un mismo nombre.\n"
        "    Es como crear tu propio tipo de dato personalizado.\n"
        "    Muy útil cuando querés representar entidades del mundo real.");
    
    std::cout << Color::YELLOW << ">>> ANALOGÍA:" << Color::RESET << "\n";
    std::cout << "    Pensá en un struct como una FICHA o FORMULARIO:\n";
    std::cout << "    • Una ficha de alumno tiene: nombre, notas, legajo...\n";
    std::cout << "    • Una ficha de producto tiene: nombre, precio, stock...\n";
    std::cout << "    • El struct define QUÉ datos tiene la ficha\n\n";

    std::cout << Color::CYAN << ">>> ¿POR QUÉ USAR STRUCT?" << Color::RESET << "\n";
    std::cout << "    Sin struct (desordenado):\n";
    std::cout << "      string nombre1, nombre2;\n";
    std::cout << "      int nota1_alumno1, nota2_alumno1;\n";
    std::cout << "      int nota1_alumno2, nota2_alumno2;  // ¡Desastre!\n\n";
    std::cout << "    Con struct (organizado):\n";
    std::cout << "      Alumno alumno1, alumno2;  // Cada uno tiene su nombre y notas\n\n";

    mostrarAlgoritmo(
        "// ═══════════════════════════════════════════════════════════\n"
        "// DEFINIR LA ESTRUCTURA (fuera de main, antes de usarla)\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "struct Alumno {\n"
        "    string nombre;    // Campo 1: texto\n"
        "    int nota1;        // Campo 2: número entero\n"
        "    int nota2;        // Campo 3: número entero\n"
        "};\n"
        "// El punto y coma después de } es OBLIGATORIO!\n"
        "\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "// CREAR Y USAR VARIABLES DE TIPO Alumno\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "Alumno a;                   // Crear una variable de tipo Alumno\n"
        "\n"
        "a.nombre = \"Juan\";          // Acceder al campo con el punto (.)\n"
        "a.nota1 = 8;\n"
        "a.nota2 = 9;\n"
        "\n"
        "// También podemos leer del usuario:\n"
        "getline(cin, a.nombre);\n"
        "cin >> a.nota1 >> a.nota2;\n"
        "\n"
        "// Calcular promedio de UN alumno:\n"
        "double prom = (a.nota1 + a.nota2) / 2.0;"
    );

    explicacion({
        "struct Alumno { ... };: Define un NUEVO tipo de dato llamado 'Alumno'.",
        "Los campos (nombre, nota1, nota2) son las 'propiedades' que tiene cada alumno.",
        "Alumno a;: Crea una variable 'a' de tipo Alumno. 'a' tiene todos los campos definidos.",
        "a.nombre: El punto (.) permite acceder a un campo específico de la estructura.",
        "vector<Alumno>: Podemos crear un vector donde cada elemento es un Alumno completo.",
        "/ 2.0: Dividimos por 2.0 (decimal) para que el resultado tenga decimales."
    });
    
    std::cout << Color::CYAN << ">>> VECTOR DE ESTRUCTURAS:" << Color::RESET << "\n";
    std::cout << "    vector<Alumno> curso;          // Vector vacío de alumnos\n";
    std::cout << "    curso.push_back(a);            // Agregar un alumno al vector\n";
    std::cout << "    curso[0].nombre;               // Nombre del primer alumno\n";
    std::cout << "    curso[i].nota1;                // Nota1 del alumno en posición i\n\n";

    std::cout << Color::RED << ">>> ¡CUIDADO AL MEZCLAR cin >> Y getline!" << Color::RESET << "\n";
    std::cout << "    Después de 'cin >> numero', queda un '\\n' en el buffer.\n";
    std::cout << "    getline lo lee y parece que 'se saltea'.\n";
    std::cout << "    Solución: limpiar el buffer con cin.ignore() entre ellos.\n\n";

    subtitulo("AHORA VOS PROBÁ:");
    std::cout << Color::YELLOW << "  (Tip: probá con 2 alumnos y notas variadas)\n" << Color::RESET;
    
    int n;
    while (true) {
        n = leerEntero("Cantidad de alumnos: ");
        if (n >= 1) break;
        std::cout << Color::RED << "  Debe haber al menos 1 alumno\n" << Color::RESET;
    }

    limpiarEntrada();  // Limpiar buffer antes de getline
    std::vector<Alumno> alumnos(n);
    
    for (int i = 0; i < n; i++) {
        std::cout << "\n" << Color::YELLOW << ">>> Alumno #" << (i+1) << " <<<" << Color::RESET << "\n";
        alumnos[i].nombre = leerString("  Nombre: ");
        alumnos[i].nota1 = leerEntero("  Nota 1 (0-10): ");
        alumnos[i].nota2 = leerEntero("  Nota 2 (0-10): ");
        limpiarEntrada(); 
    }

    // MOSTRAR LA TABLA DE ALUMNOS
    std::cout << "\n" << Color::CYAN << ">>> TABLA DE ALUMNOS:" << Color::RESET << "\n";
    std::cout << "  ┌─────┬────────────────────┬────────┬────────┬──────────┐\n";
    std::cout << "  │  #  │ Nombre             │ Nota 1 │ Nota 2 │ Promedio │\n";
    std::cout << "  ├─────┼────────────────────┼────────┼────────┼──────────┤\n";

    int idxMejor = 0;
    double mejor = -1.0;
    
    for (int i = 0; i < n; i++) {
        double prom = (alumnos[i].nota1 + alumnos[i].nota2) / 2.0;
        
        std::string nombreTrunc = alumnos[i].nombre;
        if (nombreTrunc.length() > 18) nombreTrunc = nombreTrunc.substr(0, 15) + "...";
        
        std::cout << "  │ " << std::setw(2) << (i+1) << "  │ " << std::setw(18) << std::left << nombreTrunc << std::right 
                  << " │   " << std::setw(2) << alumnos[i].nota1 << "   │   " << std::setw(2) << alumnos[i].nota2 
                  << "   │   " << std::fixed << std::setprecision(2) << std::setw(5) << prom << "  │\n";
        
        if (prom > mejor) {
            mejor = prom;
            idxMejor = i;
        }
    }
    std::cout << "  └─────┴────────────────────┴────────┴────────┴──────────┘\n";

    // TRAZA DE BÚSQUEDA DEL MEJOR
    std::cout << "\n" << Color::YELLOW << ">>> TRAZA - Búsqueda del mejor promedio:" << Color::RESET << "\n";
    double mejorTemp = -1.0;
    int mejorIdxTemp = 0;
    for (int i = 0; i < n; i++) {
        double prom = (alumnos[i].nota1 + alumnos[i].nota2) / 2.0;
        if (prom > mejorTemp) {
            std::cout << "  " << alumnos[i].nombre << " (promedio " << std::fixed << std::setprecision(2) << prom << ") ";
            if (i == 0) {
                std::cout << "→ Primer candidato\n";
            } else {
                std::cout << "→ Supera a " << alumnos[mejorIdxTemp].nombre << " (" << mejorTemp << "), nuevo mejor!\n";
            }
            mejorTemp = prom;
            mejorIdxTemp = i;
        } else {
            std::cout << "  " << alumnos[i].nombre << " (promedio " << std::fixed << std::setprecision(2) << prom << ") → No supera al mejor\n";
        }
    }

    std::cout << "\n" << Color::CYAN << ">>> RESULTADO:" << Color::RESET << "\n";
    std::cout << "  🏆 Mejor alumno: " << Color::GREEN << Color::BOLD << alumnos[idxMejor].nombre 
              << Color::RESET << " con promedio " << Color::GREEN << std::fixed << std::setprecision(2) << mejor << Color::RESET << "\n";
              
    ProgressManager pm; pm.marcarCompletado(12);
}
