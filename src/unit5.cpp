#include "unit5.h"
#include "utils.h"
#include "progress.h"
#include <vector>
#include <algorithm>
#include <iomanip>
#include <fstream>

// ═══════════════════════════════════════════════════════════════════════════
// FUNCIONES AUXILIARES
// ═══════════════════════════════════════════════════════════════════════════

static std::vector<int> leerVectorN_local() {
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

static void imprimirVectorConMarca(const std::vector<int>& v, int pos1, int pos2 = -1, const std::string& color = Color::RED) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); i++) {
        if (i) std::cout << ", ";
        if ((int)i == pos1 || (int)i == pos2) {
            std::cout << color << v[i] << Color::RESET;
        } else {
            std::cout << v[i];
        }
    }
    std::cout << "]";
}

static void bubbleSort(std::vector<int>& v, bool conTraza = false) {
    int n = v.size();
    int pasada = 0;
    for (int i = 0; i < n; i++) {
        bool huboIntercambio = false;
        pasada++;
        
        if (conTraza && pasada <= 10) {  // Mostrar máximo 10 pasadas
            std::cout << "\n  " << Color::YELLOW << "═══ Pasada " << pasada << " ═══" << Color::RESET << "\n";
        }
        
        for (int j = 0; j + 1 < n - i; j++) {
            if (conTraza && pasada <= 10) {
                std::cout << "    Comparando v[" << j << "]=" << v[j] << " con v[" << (j+1) << "]=" << v[j+1];
            }
            
            if (v[j] > v[j+1]) {
                int tmp = v[j];
                v[j] = v[j+1];
                v[j+1] = tmp;
                huboIntercambio = true;
                
                if (conTraza && pasada <= 10) {
                    std::cout << " → " << Color::GREEN << "INTERCAMBIO" << Color::RESET << " → ";
                    imprimirVectorConMarca(v, j, j+1, Color::GREEN);
                }
            } else {
                if (conTraza && pasada <= 10) {
                    std::cout << " → OK (ya están ordenados)";
                }
            }
            if (conTraza && pasada <= 10) std::cout << "\n";
        }
        
        if (conTraza && pasada <= 10) {
            std::cout << "    Resultado pasada " << pasada << ": ";
            imprimirVector(v);
            std::cout << " (elemento " << v[n-1-i] << " en su lugar final)\n";
        }
        
        if (!huboIntercambio) {
            if (conTraza) std::cout << "\n    ¡Sin intercambios! El vector ya está ordenado.\n";
            break;
        }
    }
}

static int busquedaBinaria(const std::vector<int>& v, int objetivo, bool conTraza = false) {
    int l = 0;
    int r = (int)v.size() - 1;
    int iteracion = 0;
    
    while (l <= r) {
        iteracion++;
        int m = l + (r - l) / 2;
        
        if (conTraza) {
            std::cout << "  Iter " << iteracion << ": Buscando en [" << l << ".." << r << "], medio = " << m << " (v[" << m << "] = " << v[m] << ")\n";
            std::cout << "          ";
            for (size_t i = 0; i < v.size(); i++) {
                if ((int)i < l || (int)i > r) std::cout << Color::RED << " . " << Color::RESET;
                else if ((int)i == m) std::cout << Color::GREEN << "[" << v[i] << "]" << Color::RESET;
                else std::cout << " " << v[i] << " ";
            }
            std::cout << "\n";
        }
        
        if (v[m] == objetivo) {
            if (conTraza) std::cout << "          ¡ENCONTRADO! v[" << m << "] = " << objetivo << "\n";
            return m;
        }
        if (v[m] < objetivo) {
            if (conTraza) std::cout << "          " << v[m] << " < " << objetivo << " → Buscar en la DERECHA [" << (m+1) << ".." << r << "]\n";
            l = m + 1;
        } else {
            if (conTraza) std::cout << "          " << v[m] << " > " << objetivo << " → Buscar en la IZQUIERDA [" << l << ".." << (m-1) << "]\n";
            r = m - 1;
        }
    }
    
    if (conTraza) std::cout << "          Rango vacío (l > r). NO encontrado.\n";
    return -1;
}

void ejercicio14_ordenar_burbuja() {
    titulo("Ejercicio 15 (Unidad 5): Ordenamiento Burbuja (Bubble Sort)");
    
    // ═══════════════════════════════════════════════════════════════════════
    // TEORÍA EXTENDIDA
    // ═══════════════════════════════════════════════════════════════════════
    teoria("Algoritmo de Ordenamiento Burbuja", 
        "El ordenamiento burbuja compara elementos ADYACENTES (vecinos) y los intercambia\n"
        "    si están en orden incorrecto. Los elementos más grandes 'burbujean' hacia el final.");
    
    std::cout << Color::YELLOW << ">>> ANALOGÍA:" << Color::RESET << "\n";
    std::cout << "    Imaginá burbujas subiendo en una gaseosa:\n";
    std::cout << "    • Las burbujas más grandes suben más rápido\n";
    std::cout << "    • En cada 'pasada' por el vector, el más grande llega al final\n";
    std::cout << "    • Repetimos hasta que todo esté ordenado\n\n";

    std::cout << Color::CYAN << ">>> ¿CÓMO FUNCIONA?" << Color::RESET << "\n";
    std::cout << "    Vector: [5, 2, 8, 1, 9]\n";
    std::cout << "    \n";
    std::cout << "    Pasada 1: Comparamos vecinos de izquierda a derecha\n";
    std::cout << "      [5,2]→ 5>2? Sí → intercambiar → [2,5,8,1,9]\n";
    std::cout << "      [5,8]→ 5>8? No → dejar       → [2,5,8,1,9]\n";
    std::cout << "      [8,1]→ 8>1? Sí → intercambiar → [2,5,1,8,9]\n";
    std::cout << "      [8,9]→ 8>9? No → dejar       → [2,5,1,8,9]\n";
    std::cout << "      El 9 llegó al final (su posición correcta)\n\n";

    mostrarAlgoritmo(
        "void bubbleSort(vector<int>& v) {\n"
        "    int n = v.size();\n"
        "\n"
        "    for (int i = 0; i < n; i++) {          // N pasadas\n"
        "    //              │\n"
        "    //              └─ Cada pasada coloca UN elemento en su lugar\n"
        "\n"
        "        for (int j = 0; j < n-1-i; j++) {  // Comparar vecinos\n"
        "        //                    │\n"
        "        //                    └─ n-1-i: no revisar los ya ordenados al final\n"
        "\n"
        "            if (v[j] > v[j+1]) {           // ¿Están desordenados?\n"
        "            //     │      │\n"
        "            //     │      └─ Vecino derecho\n"
        "            //     └─ Vecino izquierdo\n"
        "\n"
        "                // INTERCAMBIO (swap)\n"
        "                int temp = v[j];           // Guardar en temporal\n"
        "                v[j] = v[j+1];             // Mover derecho a izquierdo\n"
        "                v[j+1] = temp;             // Poner temporal en derecho\n"
        "            }\n"
        "        }\n"
        "    }\n"
        "}"
    );

    explicacion({
        "Bucle externo (i): Controla las PASADAS. En cada pasada, un elemento queda en su lugar.",
        "Bucle interno (j): Recorre el vector comparando VECINOS.",
        "j < n-1-i: El '-1' es porque comparamos j con j+1. El '-i' es para no revisar los ya ordenados.",
        "if (v[j] > v[j+1]): Si el izquierdo es MAYOR que el derecho, están desordenados.",
        "INTERCAMBIO: Usamos una variable temporal para no perder ningún valor.",
        "Después de i pasadas, los i elementos más grandes están en su posición final."
    });
    
    std::cout << Color::CYAN << ">>> COMPLEJIDAD:" << Color::RESET << "\n";
    std::cout << "  • Tiempo: O(n²) en el peor y promedio caso\n";
    std::cout << "  • Por eso es LENTO para vectores grandes\n";
    std::cout << "  • Ventaja: es simple de entender y programar\n\n";

    std::cout << Color::CYAN << ">>> EL INTERCAMBIO (SWAP) EXPLICADO:" << Color::RESET << "\n";
    std::cout << "    ¿Por qué necesitamos una variable temporal?\n";
    std::cout << "    Si hacemos v[j] = v[j+1] directamente, ¡perdemos el valor de v[j]!\n";
    std::cout << "    \n";
    std::cout << "    Ejemplo: intercambiar v[0]=5 con v[1]=2\n";
    std::cout << "    temp = v[0]     → temp = 5, v = [5, 2]\n";
    std::cout << "    v[0] = v[1]     → v = [2, 2] (el 5 está en temp)\n";
    std::cout << "    v[1] = temp     → v = [2, 5] ✓\n\n";

    subtitulo("AHORA VOS PROBÁ:");
    std::cout << Color::YELLOW << "  (Tip: probá [5, 2, 8, 1, 9] para ver las pasadas)\n" << Color::RESET;
    
    std::vector<int> v = leerVectorN_local();
    
    std::cout << "\n" << Color::CYAN << ">>> VECTOR ORIGINAL:" << Color::RESET << " ";
    imprimirVector(v);
    std::cout << "\n";
    
    std::cout << "\n" << Color::YELLOW << ">>> TRAZA DEL ALGORITMO:" << Color::RESET << "\n";
    
    bubbleSort(v, true);  // Con traza
    
    std::cout << "\n" << Color::CYAN << ">>> RESULTADO FINAL:" << Color::RESET << "\n";
    std::cout << "  Vector ordenado = " << Color::GREEN;
    imprimirVector(v);
    std::cout << Color::RESET << "\n";
    
    ProgressManager pm; pm.marcarCompletado(15);
}

void ejercicio15_busqueda_binaria() {
    titulo("Ejercicio 16 (Unidad 5): Búsqueda Binaria");
    
    // ═══════════════════════════════════════════════════════════════════════
    // TEORÍA EXTENDIDA
    // ═══════════════════════════════════════════════════════════════════════
    teoria("Búsqueda Binaria - Divide y Vencerás", 
        "La búsqueda binaria encuentra un elemento en un vector ORDENADO\n"
        "    descartando la MITAD de los elementos en cada paso.\n"
        "    Es MUCHO más rápida que buscar uno por uno.");
    
    std::cout << Color::YELLOW << ">>> ANALOGÍA:" << Color::RESET << "\n";
    std::cout << "    Pensá en buscar una palabra en el diccionario:\n";
    std::cout << "    • Abrís por la mitad\n";
    std::cout << "    • Si tu palabra va ANTES, buscás en la mitad izquierda\n";
    std::cout << "    • Si tu palabra va DESPUÉS, buscás en la mitad derecha\n";
    std::cout << "    • Repetís hasta encontrarla\n\n";

    std::cout << Color::CYAN << ">>> REQUISITO FUNDAMENTAL:" << Color::RESET << "\n";
    std::cout << "  ⚠️  El vector DEBE estar ORDENADO. Si no, no funciona.\n\n";

    std::cout << Color::CYAN << ">>> EJEMPLO:" << Color::RESET << "\n";
    std::cout << "    Vector ordenado: [2, 5, 8, 12, 16, 23, 38, 56, 72, 91]\n";
    std::cout << "    Buscar: 23\n\n";
    std::cout << "    Iter 1: Rango [0..9], medio = 4, v[4] = 16\n";
    std::cout << "            16 < 23 → Buscar a la DERECHA [5..9]\n\n";
    std::cout << "    Iter 2: Rango [5..9], medio = 7, v[7] = 56\n";
    std::cout << "            56 > 23 → Buscar a la IZQUIERDA [5..6]\n\n";
    std::cout << "    Iter 3: Rango [5..6], medio = 5, v[5] = 23\n";
    std::cout << "            ¡ENCONTRADO en posición 5!\n\n";
    std::cout << "    Solo 3 pasos para encontrarlo entre 10 elementos.\n";
    std::cout << "    Búsqueda lineal hubiera necesitado 6 pasos.\n\n";

    mostrarAlgoritmo(
        "int busquedaBinaria(vector<int>& v, int objetivo) {\n"
        "    int izq = 0;                    // Límite izquierdo\n"
        "    int der = v.size() - 1;         // Límite derecho\n"
        "\n"
        "    while (izq <= der) {            // Mientras haya rango válido\n"
        "    //          │\n"
        "    //          └─ Si izq > der, el rango está vacío → no encontrado\n"
        "\n"
        "        int medio = izq + (der - izq) / 2;  // Calcular punto medio\n"
        "        //                 │\n"
        "        //                 └─ Evita overflow (mejor que (izq+der)/2)\n"
        "\n"
        "        if (v[medio] == objetivo) {\n"
        "            return medio;           // ¡ENCONTRADO!\n"
        "        }\n"
        "\n"
        "        if (v[medio] < objetivo) {\n"
        "            izq = medio + 1;        // Descartar mitad izquierda\n"
        "        } else {\n"
        "            der = medio - 1;        // Descartar mitad derecha\n"
        "        }\n"
        "    }\n"
        "\n"
        "    return -1;  // No encontrado\n"
        "}"
    );

    explicacion({
        "izq y der: Definen el RANGO de búsqueda actual [izq..der].",
        "while (izq <= der): Seguimos mientras el rango tenga al menos 1 elemento.",
        "medio = izq + (der-izq)/2: Punto medio del rango. Esta fórmula evita overflow.",
        "Si v[medio] == objetivo: ¡Lo encontramos! Devolvemos la posición.",
        "Si v[medio] < objetivo: El valor buscado está a la DERECHA → izq = medio + 1.",
        "Si v[medio] > objetivo: El valor buscado está a la IZQUIERDA → der = medio - 1.",
        "return -1: Convención para indicar 'no encontrado'."
    });
    
    std::cout << Color::CYAN << ">>> COMPLEJIDAD:" << Color::RESET << "\n";
    std::cout << "  • Tiempo: O(log n)\n";
    std::cout << "  • ¿Qué significa? En un vector de 1,000,000 elementos:\n";
    std::cout << "    - Búsqueda lineal: hasta 1,000,000 comparaciones\n";
    std::cout << "    - Búsqueda binaria: máximo 20 comparaciones (log₂ 1,000,000 ≈ 20)\n\n";

    std::cout << Color::CYAN << ">>> ¿CUÁNDO USAR CADA UNA?" << Color::RESET << "\n";
    std::cout << "  • Lineal: Vector desordenado, o muy pequeño\n";
    std::cout << "  • Binaria: Vector ordenado y grande\n\n";

    subtitulo("AHORA VOS PROBÁ:");
    std::cout << Color::YELLOW << "  (Tip: ingresá valores desordenados, se ordenarán automáticamente)\n" << Color::RESET;
    
    std::vector<int> v = leerVectorN_local();
    
    std::cout << "\n  Ordenando el vector con Bubble Sort...\n";
    bubbleSort(v);
    std::cout << "  Vector ordenado = ";
    imprimirVector(v);
    std::cout << "\n\n";

    int obj = leerEntero("Valor a buscar: ");
    
    std::cout << "\n" << Color::YELLOW << ">>> TRAZA DE BÚSQUEDA BINARIA:" << Color::RESET << "\n";
    int pos = busquedaBinaria(v, obj, true);  // Con traza
    
    std::cout << "\n" << Color::CYAN << ">>> RESULTADO:" << Color::RESET << "\n";
    if (pos == -1) {
        std::cout << "  " << Color::RED << "NO encontrado" << Color::RESET << ". El valor " << obj << " no está en el vector.\n";
    } else {
        std::cout << "  " << Color::GREEN << "ENCONTRADO" << Color::RESET << " en posición " << Color::BOLD << pos << Color::RESET << " (v[" << pos << "] = " << v[pos] << ")\n";
    }
    
    ProgressManager pm; pm.marcarCompletado(16);
}

static std::vector<int> mergeOrdenado(const std::vector<int>& a, const std::vector<int>& b, bool conTraza = false) {
    std::vector<int> c;
    c.reserve(a.size() + b.size());
    size_t i = 0, j = 0;
    int paso = 0;
    
    while (i < a.size() && j < b.size()) {
        paso++;
        if (conTraza && paso <= 15) {
            std::cout << "    Paso " << paso << ": A[" << i << "]=" << a[i] << " vs B[" << j << "]=" << b[j];
        }
        
        if (a[i] <= b[j]) {
            if (conTraza && paso <= 15) std::cout << " → " << a[i] << " es menor, agregamos A[" << i << "]\n";
            c.push_back(a[i++]);
        } else {
            if (conTraza && paso <= 15) std::cout << " → " << b[j] << " es menor, agregamos B[" << j << "]\n";
            c.push_back(b[j++]);
        }
    }
    
    if (conTraza && (i < a.size() || j < b.size())) {
        std::cout << "    Agregando elementos restantes...\n";
    }
    
    while (i < a.size()) c.push_back(a[i++]);
    while (j < b.size()) c.push_back(b[j++]);
    return c;
}

void ejercicio20_intercalacion_vectores() {
    titulo("Ejercicio 21 (Unidad 5): Intercalación (Merge) de Vectores Ordenados");
    
    // ═══════════════════════════════════════════════════════════════════════
    // TEORÍA EXTENDIDA
    // ═══════════════════════════════════════════════════════════════════════
    teoria("Algoritmo Merge - Intercalación", 
        "El MERGE combina dos vectores YA ORDENADOS en uno solo, también ordenado.\n"
        "    Es la base de algoritmos importantes como MergeSort.\n"
        "    Funciona comparando los elementos del 'frente' de ambos vectores.");
    
    std::cout << Color::YELLOW << ">>> ANALOGÍA:" << Color::RESET << "\n";
    std::cout << "    Imaginá dos filas de estudiantes ordenados por altura:\n";
    std::cout << "    • Mirás el primero de cada fila\n";
    std::cout << "    • El más bajo pasa a la fila combinada\n";
    std::cout << "    • Repetís hasta vaciar ambas filas\n\n";

    std::cout << Color::CYAN << ">>> EJEMPLO:" << Color::RESET << "\n";
    std::cout << "    A = [2, 5, 8]      B = [1, 6, 9]\n";
    std::cout << "    \n";
    std::cout << "    Paso 1: 2 vs 1 → 1 es menor → C = [1]\n";
    std::cout << "    Paso 2: 2 vs 6 → 2 es menor → C = [1, 2]\n";
    std::cout << "    Paso 3: 5 vs 6 → 5 es menor → C = [1, 2, 5]\n";
    std::cout << "    Paso 4: 8 vs 6 → 6 es menor → C = [1, 2, 5, 6]\n";
    std::cout << "    Paso 5: 8 vs 9 → 8 es menor → C = [1, 2, 5, 6, 8]\n";
    std::cout << "    B se acabó, agregamos el resto de A → C = [1, 2, 5, 6, 8, 9]\n\n";

    mostrarAlgoritmo(
        "vector<int> merge(vector<int>& A, vector<int>& B) {\n"
        "    vector<int> C;\n"
        "    int i = 0, j = 0;  // Índices para A y B\n"
        "\n"
        "    // Mientras AMBOS vectores tengan elementos\n"
        "    while (i < A.size() && j < B.size()) {\n"
        "\n"
        "        if (A[i] <= B[j]) {    // ¿El de A es menor o igual?\n"
        "            C.push_back(A[i]); // Agregamos de A\n"
        "            i++;               // Avanzamos en A\n"
        "        } else {\n"
        "            C.push_back(B[j]); // Agregamos de B\n"
        "            j++;               // Avanzamos en B\n"
        "        }\n"
        "    }\n"
        "\n"
        "    // Agregar los elementos restantes (uno de los dos ya se vació)\n"
        "    while (i < A.size()) C.push_back(A[i++]);\n"
        "    while (j < B.size()) C.push_back(B[j++]);\n"
        "\n"
        "    return C;\n"
        "}"
    );

    explicacion({
        "i y j: Son 'punteros' (índices) que indican por dónde vamos en cada vector.",
        "while (i < A.size() && j < B.size()): Mientras AMBOS tengan elementos por procesar.",
        "Comparamos A[i] con B[j]: Elegimos el MENOR de los dos.",
        "Agregamos el menor a C y avanzamos su índice.",
        "Los while finales: Cuando uno se vacía, el otro puede tener elementos restantes.",
        "Complejidad: O(n + m) donde n y m son los tamaños de A y B."
    });
    
    std::cout << Color::CYAN << ">>> APLICACIONES DEL MERGE:" << Color::RESET << "\n";
    std::cout << "  • MergeSort: Algoritmo de ordenamiento O(n log n)\n";
    std::cout << "  • Unir archivos ordenados (muy común en bases de datos)\n";
    std::cout << "  • Combinar resultados de búsquedas paralelas\n\n";

    subtitulo("AHORA VOS PROBÁ:");
    std::cout << Color::YELLOW << "  (Tip: ingresá valores desordenados, se ordenarán automáticamente)\n" << Color::RESET;
    
    std::cout << "\n" << Color::CYAN << "Vector A:" << Color::RESET << "\n";
    std::vector<int> a = leerVectorN_local();
    bubbleSort(a);
    std::cout << "  A ordenado = "; imprimirVector(a); std::cout << "\n";
    
    std::cout << "\n" << Color::CYAN << "Vector B:" << Color::RESET << "\n";
    std::vector<int> b = leerVectorN_local();
    bubbleSort(b);
    std::cout << "  B ordenado = "; imprimirVector(b); std::cout << "\n";
    
    std::cout << "\n" << Color::YELLOW << ">>> TRAZA DEL MERGE:" << Color::RESET << "\n";
    std::vector<int> c = mergeOrdenado(a, b, true);  // Con traza
    
    std::cout << "\n" << Color::CYAN << ">>> RESULTADO:" << Color::RESET << "\n";
    std::cout << "  A = "; imprimirVector(a); std::cout << " (tamaño " << a.size() << ")\n";
    std::cout << "  B = "; imprimirVector(b); std::cout << " (tamaño " << b.size() << ")\n";
    std::cout << "  Merge = " << Color::GREEN; imprimirVector(c); std::cout << Color::RESET << " (tamaño " << c.size() << ")\n";
    
    ProgressManager pm; pm.marcarCompletado(21);
}

void ejercicio21_apareamiento_archivos_merge() {
    titulo("Ejercicio 22 (Unidad 4/5): Apareamiento (Merge) de Archivos");
    
    teoria("Merge de Archivos", 
        "Aplicamos la misma lógica de intercalación pero leyendo desde ARCHIVOS.\n"
        "    Esto es útil cuando los datos no caben en memoria.");
    
    std::cout << Color::CYAN << ">>> ¿POR QUÉ MERGE DE ARCHIVOS?" << Color::RESET << "\n";
    std::cout << "    Cuando los datos son muy grandes para cargar en memoria,\n";
    std::cout << "    leemos de a poco de cada archivo y vamos escribiendo el resultado.\n\n";
    
    explicacion({
        "Creamos dos archivos con vectores ordenados.",
        "Leemos ambos archivos.",
        "Aplicamos el algoritmo merge.",
        "Guardamos el resultado en un tercer archivo."
    });
    
    std::cout << Color::CYAN << "Ingresá datos para el archivo A:" << Color::RESET << "\n";
    std::vector<int> a = leerVectorN_local();
    
    std::cout << "\n" << Color::CYAN << "Ingresá datos para el archivo B:" << Color::RESET << "\n";
    std::vector<int> b = leerVectorN_local();
    
    // Ordenar
    bubbleSort(a);
    bubbleSort(b);
    
    // Guardar en archivos
    std::ofstream outA("data/a.txt"), outB("data/b.txt");
    for(int x:a) outA << x << "\n";
    for(int x:b) outB << x << "\n";
    outA.close(); outB.close();
    
    std::cout << "\n" << Color::GREEN << "  ✓ Archivo data/a.txt creado con: "; imprimirVector(a); std::cout << Color::RESET << "\n";
    std::cout << Color::GREEN << "  ✓ Archivo data/b.txt creado con: "; imprimirVector(b); std::cout << Color::RESET << "\n";
    
    // Leer y mergear
    std::ifstream inA("data/a.txt"), inB("data/b.txt");
    std::vector<int> va, vb;
    int x;
    while(inA >> x) va.push_back(x);
    while(inB >> x) vb.push_back(x);
    
    std::cout << "\n" << Color::YELLOW << ">>> REALIZANDO MERGE..." << Color::RESET << "\n";
    std::vector<int> m = mergeOrdenado(va, vb, true);  // Con traza
    
    std::ofstream outM("data/merge.txt");
    for(int val : m) outM << val << "\n";
    
    std::cout << "\n" << Color::GREEN << "  ✓ Archivo data/merge.txt creado con: "; imprimirVector(m); std::cout << Color::RESET << "\n";
    
    ProgressManager pm; pm.marcarCompletado(22);
}
