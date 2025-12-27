#include "unit4.h"
#include "unit3.h"
#include "utils.h"
#include "progress.h"
#include <fstream>
#include <vector>
#include <iomanip>

static std::vector<int> leerVectorN_local() {
    int n;
    while (true) {
        n = leerEntero("Ingresá N (>= 1): ");
        if (n >= 1) break;
        mensajeInfo("N debe ser >= 1.");
    }
    std::vector<int> v;
    v.reserve(n);
    for (int i = 0; i < n; i++) {
        v.push_back(leerEntero("Valor #" + std::to_string(i + 1) + ": "));
    }
    return v;
}

static void bubbleSort_local(std::vector<int>& v) {
    int n = v.size();
    for (int i = 0; i < n; i++) {
        for (int j = 0; j + 1 < n - i; j++) {
            if (v[j] > v[j+1]) {
                int tmp = v[j];
                v[j] = v[j+1];
                v[j+1] = tmp;
            }
        }
    }
}

static bool escribirVectorArchivo(const std::string& nombre, const std::vector<int>& v) {
    std::ofstream out(nombre);
    if (!out) return false;
    for (int x : v) out << x << "\n";
    return true;
}

void ejercicio12_archivo_guardar_vector() {
    titulo("Ejercicio 13 (Unidad 4): Archivos (Escritura)");
    
    // ═══════════════════════════════════════════════════════════════════════
    // TEORÍA EXTENDIDA
    // ═══════════════════════════════════════════════════════════════════════
    teoria("ofstream (Output File Stream)", 
        "Una clase de C++ para ESCRIBIR en archivos.\n"
        "    'o' = output (salida), 'f' = file (archivo), 'stream' = flujo de datos.\n"
        "    Se usa igual que cout, pero los datos van al disco en vez de la pantalla.");
    
    std::cout << Color::YELLOW << ">>> ANALOGÍA:" << Color::RESET << "\n";
    std::cout << "    Pensá en cout como escribir en una pizarra (pantalla).\n";
    std::cout << "    ofstream es como escribir en un cuaderno (archivo):\n";
    std::cout << "    • Primero abrís el cuaderno (crear el ofstream)\n";
    std::cout << "    • Escribís lo que necesitás (usando <<)\n";
    std::cout << "    • Cerrás el cuaderno (el archivo se cierra solo al terminar)\n\n";

    std::cout << Color::CYAN << ">>> FLUJO DE DATOS:" << Color::RESET << "\n";
    std::cout << "    cout << x;       // Tu programa → PANTALLA\n";
    std::cout << "    archivo << x;    // Tu programa → ARCHIVO EN DISCO\n\n";

    std::cout << Color::CYAN << ">>> MODOS DE APERTURA:" << Color::RESET << "\n";
    std::cout << "    ofstream archivo(\"datos.txt\");           // Crea o SOBREESCRIBE\n";
    std::cout << "    ofstream archivo(\"datos.txt\", ios::app); // AÑADE al final\n\n";

    mostrarAlgoritmo(
        "// ═══════════════════════════════════════════════════════════\n"
        "// PASO 1: Abrir/Crear el archivo\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "#include <fstream>  // Librería necesaria para archivos\n"
        "\n"
        "std::ofstream archivo(\"datos.txt\");\n"
        "//            │         │\n"
        "//            │         └─ Nombre del archivo (ruta relativa o absoluta)\n"
        "//            └─ Variable que representa el archivo abierto\n"
        "\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "// PASO 2: Verificar que se abrió correctamente\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "if (!archivo) {\n"
        "    // El archivo NO se pudo abrir (permisos, disco lleno, etc.)\n"
        "    std::cout << \"Error al abrir el archivo\" << std::endl;\n"
        "    return;\n"
        "}\n"
        "\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "// PASO 3: Escribir datos (igual que con cout)\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "for (int x : vector) {\n"
        "    archivo << x << \"\\n\";   // Cada número en una línea nueva\n"
        "    //      │   │\n"
        "    //      │   └─ Salto de línea para separar los datos\n"
        "    //      └─ Operador de inserción (como con cout)\n"
        "}\n"
        "\n"
        "// PASO 4: El archivo se cierra automáticamente al salir del scope\n"
        "// (También podés usar archivo.close() explícitamente)"
    );

    explicacion({
        "#include <fstream>: Necesario para usar ofstream e ifstream.",
        "ofstream archivo(...): Crea un objeto que representa el archivo abierto para escritura.",
        "if (!archivo): Verifica si hubo un error al abrir (permisos, ruta inválida, etc.).",
        "archivo << x: Escribe el valor de x en el archivo, igual que cout << x en pantalla.",
        "\"\\n\": Salto de línea. Importante para separar los datos y poder leerlos después.",
        "El archivo se cierra automáticamente cuando la variable 'archivo' sale de scope."
    });

    std::cout << Color::CYAN << ">>> ERRORES COMUNES:" << Color::RESET << "\n";
    std::cout << "  • Olvidar verificar si el archivo se abrió correctamente\n";
    std::cout << "  • No incluir <fstream>\n";
    std::cout << "  • Escribir sin separadores: \"1020\" vs \"10\\n20\"\n";
    std::cout << "  • Usar una ruta que no existe (la carpeta debe existir)\n\n";

    subtitulo("DEMOSTRACIÓN: Guardar un vector en archivo");
    std::cout << Color::YELLOW << "  (Ingresá los valores que querés guardar)\n" << Color::RESET;
    
    std::vector<int> v = leerVectorN_local();
    std::string nombreArchivo = "data/datos.txt";
    
    std::cout << "\n" << Color::CYAN << ">>> PROCESO DE ESCRITURA:" << Color::RESET << "\n";
    std::cout << "  1. Abriendo archivo '" << nombreArchivo << "'...\n";
    
    std::ofstream archivoDemo(nombreArchivo);
    if (!archivoDemo) {
        std::cout << Color::RED << "  ERROR: No se pudo abrir el archivo.\n" << Color::RESET;
        std::cout << "  Posibles causas:\n";
        std::cout << "    • La carpeta 'data/' no existe\n";
        std::cout << "    • No hay permisos de escritura\n";
        return;
    }
    
    std::cout << Color::GREEN << "  2. Archivo abierto correctamente ✓\n" << Color::RESET;
    std::cout << "  3. Escribiendo datos:\n";
    
    for (size_t i = 0; i < v.size(); i++) {
        archivoDemo << v[i] << "\n";
        std::cout << "     archivo << " << v[i] << " << \"\\n\";  // Escrito en disco\n";
    }
    
    archivoDemo.close();
    std::cout << Color::GREEN << "  4. Archivo cerrado ✓\n" << Color::RESET;
    
    std::cout << "\n" << Color::CYAN << ">>> CONTENIDO DEL ARCHIVO:" << Color::RESET << "\n";
    std::cout << "  Archivo: " << nombreArchivo << "\n";
    std::cout << "  ┌─────────────┐\n";
    for (int x : v) {
        std::cout << "  │ " << std::setw(10) << x << " │\n";
    }
    std::cout << "  └─────────────┘\n";
    
    mensajeExito("Guardado OK en '" + nombreArchivo + "'.");
    std::cout << "  Podés verificarlo con: cat " << nombreArchivo << "\n";
    
    ProgressManager pm; pm.marcarCompletado(13);
}

void ejercicio13_archivo_leer_promedio() {
    titulo("Ejercicio 14 (Unidad 4): Archivos (Lectura)");
    
    // ═══════════════════════════════════════════════════════════════════════
    // TEORÍA EXTENDIDA
    // ═══════════════════════════════════════════════════════════════════════
    teoria("ifstream (Input File Stream)", 
        "Una clase de C++ para LEER desde archivos.\n"
        "    'i' = input (entrada), 'f' = file (archivo), 'stream' = flujo de datos.\n"
        "    Se usa parecido a cin, pero los datos vienen del disco en vez del teclado.");
    
    std::cout << Color::YELLOW << ">>> ANALOGÍA:" << Color::RESET << "\n";
    std::cout << "    Pensá en cin como escuchar a alguien dictando (teclado).\n";
    std::cout << "    ifstream es como leer de un cuaderno (archivo):\n";
    std::cout << "    • Primero abrís el cuaderno (crear el ifstream)\n";
    std::cout << "    • Leés dato por dato (usando >>)\n";
    std::cout << "    • Eventualmente llegás al final (EOF = End Of File)\n\n";

    std::cout << Color::CYAN << ">>> FLUJO DE DATOS:" << Color::RESET << "\n";
    std::cout << "    cin >> x;        // TECLADO → Tu programa\n";
    std::cout << "    archivo >> x;    // ARCHIVO EN DISCO → Tu programa\n\n";

    std::cout << Color::CYAN << ">>> ¿QUÉ ES EOF?" << Color::RESET << "\n";
    std::cout << "    EOF = End Of File (Fin del Archivo).\n";
    std::cout << "    Es una marca invisible al final de cada archivo.\n";
    std::cout << "    Cuando intentás leer y encontrás EOF, la lectura 'falla'.\n\n";

    mostrarAlgoritmo(
        "// ═══════════════════════════════════════════════════════════\n"
        "// PASO 1: Abrir el archivo para lectura\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "#include <fstream>\n"
        "\n"
        "std::ifstream archivo(\"datos.txt\");\n"
        "//            │         │\n"
        "//            │         └─ Archivo que queremos leer (debe existir)\n"
        "//            └─ Variable que representa el archivo abierto\n"
        "\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "// PASO 2: Verificar que existe y se abrió\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "if (!archivo) {\n"
        "    std::cout << \"El archivo no existe o no se puede leer\" << std::endl;\n"
        "    return;\n"
        "}\n"
        "\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "// PASO 3: Leer datos con un bucle while\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "int x;\n"
        "int suma = 0, cantidad = 0;\n"
        "\n"
        "while (archivo >> x) {      // Intentar leer un entero\n"
        "    //      │    │\n"
        "    //      │    └─ Variable donde guardar el dato leído\n"
        "    //      └─ La condición es TRUE si la lectura fue exitosa\n"
        "    //         y FALSE si encontró EOF o un error\n"
        "\n"
        "    suma += x;              // Procesar el dato leído\n"
        "    cantidad++;             // Contar cuántos leímos\n"
        "}\n"
        "// Al salir del while, llegamos a EOF o hubo un error\n"
        "\n"
        "double promedio = (double)suma / cantidad;"
    );

    explicacion({
        "ifstream archivo(...): Intenta abrir el archivo especificado para lectura.",
        "if (!archivo): Verifica si el archivo existe y se pudo abrir.",
        "while (archivo >> x): Bucle que lee mientras haya datos. Clave para procesar archivos.",
        "archivo >> x retorna 'true' si leyó un dato, 'false' si llegó a EOF.",
        "EOF (End Of File): Marca invisible que indica el fin del archivo.",
        "No necesitamos saber cuántos datos hay - el while termina solo al llegar a EOF."
    });

    std::cout << Color::CYAN << ">>> PATRONES COMUNES DE LECTURA:" << Color::RESET << "\n";
    std::cout << "  1. while (archivo >> x) {...}      // Leer hasta EOF\n";
    std::cout << "  2. while (getline(archivo, linea)) // Leer línea por línea\n";
    std::cout << "  3. archivo >> x; if(archivo) {...} // Leer un solo valor\n\n";

    std::cout << Color::CYAN << ">>> ERRORES COMUNES:" << Color::RESET << "\n";
    std::cout << "  • No verificar si el archivo existe antes de leer\n";
    std::cout << "  • Usar un for con cantidad fija en vez de while hasta EOF\n";
    std::cout << "  • Intentar leer un archivo que nunca fue creado\n\n";

    subtitulo("DEMOSTRACIÓN: Leer archivo y calcular promedio");
    
    std::string nombreArchivo = "data/datos.txt";
    std::cout << "  Intentando abrir: " << nombreArchivo << "\n\n";
    
    std::ifstream in(nombreArchivo);
    if (!in) {
        std::cout << Color::RED << "  ERROR: No se pudo abrir '" << nombreArchivo << "'.\n" << Color::RESET;
        std::cout << "\n" << Color::YELLOW << ">>> ¿POR QUÉ FALLÓ?" << Color::RESET << "\n";
        std::cout << "  El archivo no existe porque nunca fue creado.\n";
        std::cout << "  Ejecutá primero el Ejercicio 13 (Escritura) para crear el archivo.\n";
        mensajeInfo("Tip: Los ejercicios de lectura dependen de los de escritura.");
        return;
    }

    std::cout << Color::GREEN << "  Archivo abierto correctamente ✓\n\n" << Color::RESET;
    
    std::cout << Color::CYAN << ">>> PROCESO DE LECTURA:" << Color::RESET << "\n";
    std::cout << "  ┌────────────┬───────────┬───────────┬────────────────────────────┐\n";
    std::cout << "  │ Iteración  │ Dato leído│   Suma    │ Explicación                │\n";
    std::cout << "  ├────────────┼───────────┼───────────┼────────────────────────────┤\n";

    long long suma = 0;
    int cant = 0;
    int x;
    
    std::cout << "  │   inicio   │     -     │     0     │ while (archivo >> x)       │\n";
    
    while (in >> x) {
        suma += x;
        cant++;
        std::cout << "  │     " << std::setw(2) << cant << "     │ " << std::setw(9) << x << " │ " 
                  << std::setw(9) << suma << " │ Lectura exitosa, continuar │\n";
    }
    
    std::cout << "  │    fin     │    EOF    │ " << std::setw(9) << suma 
              << " │ " << Color::YELLOW << "Llegamos al final del archivo" << Color::RESET << " │\n";
    std::cout << "  └────────────┴───────────┴───────────┴────────────────────────────┘\n";

    if (cant == 0) {
        std::cout << "\n" << Color::RED << "  El archivo estaba vacío o no contenía números.\n" << Color::RESET;
        return;
    }

    double prom = static_cast<double>(suma) / cant;
    
    std::cout << "\n" << Color::CYAN << ">>> RESULTADO:" << Color::RESET << "\n";
    std::cout << "  Números leídos: " << cant << "\n";
    std::cout << "  Suma total:     " << suma << "\n";
    std::cout << "  Cálculo:        " << suma << " / " << cant << " = " 
              << std::fixed << std::setprecision(2) << prom << "\n";
    std::cout << "  Promedio:       " << Color::BOLD << Color::GREEN << prom << Color::RESET << "\n";
              
    ProgressManager pm; pm.marcarCompletado(14);
}

struct Venta {
    int cliente = 0;
    int importe = 0;
};

void ejercicio22_corte_de_control() {
    titulo("Ejercicio 23 (Unidad 4): Corte de Control");
    
    // ═══════════════════════════════════════════════════════════════════════
    // TEORÍA EXTENDIDA
    // ═══════════════════════════════════════════════════════════════════════
    teoria("Corte de Control", 
        "Una técnica fundamental para procesar datos AGRUPADOS por alguna clave.\n"
        "    Se usa cuando los datos vienen ORDENADOS por una clave (ej: cliente, fecha).\n"
        "    Permite calcular subtotales por grupo y un total general.");
    
    std::cout << Color::YELLOW << ">>> ANALOGÍA:" << Color::RESET << "\n";
    std::cout << "    Pensá en un resumen de ventas por vendedor:\n";
    std::cout << "    • Los datos vienen ordenados por vendedor\n";
    std::cout << "    • Sumás las ventas de Juan, Juan, Juan...\n";
    std::cout << "    • Cuando aparece María, imprimís el subtotal de Juan\n";
    std::cout << "    • Empezás a sumar las de María...\n";
    std::cout << "    • El 'corte' ocurre cuando CAMBIA el vendedor\n\n";

    std::cout << Color::CYAN << ">>> REQUISITO FUNDAMENTAL:" << Color::RESET << "\n";
    std::cout << "    Los datos DEBEN estar ORDENADOS por la clave de corte.\n";
    std::cout << "    Si no están ordenados, el algoritmo NO funciona correctamente.\n\n";

    std::cout << Color::CYAN << ">>> EJEMPLO VISUAL:" << Color::RESET << "\n";
    std::cout << "    Datos ordenados por cliente:\n";
    std::cout << "    ┌──────────┬─────────┐\n";
    std::cout << "    │ Cliente  │ Importe │\n";
    std::cout << "    ├──────────┼─────────┤\n";
    std::cout << "    │    1     │   100   │ ─┐\n";
    std::cout << "    │    1     │   200   │  ├─ Grupo cliente 1 → Subtotal: 300\n";
    std::cout << "    ├──────────┼─────────┤ ─┘ ← CORTE (cambió de 1 a 2)\n";
    std::cout << "    │    2     │   150   │ ─┐\n";
    std::cout << "    │    2     │    50   │  ├─ Grupo cliente 2 → Subtotal: 200\n";
    std::cout << "    │    2     │   100   │ ─┘\n";
    std::cout << "    └──────────┴─────────┘\n";
    std::cout << "                           Total General: 500\n\n";

    mostrarAlgoritmo(
        "// ═══════════════════════════════════════════════════════════\n"
        "// ESTRUCTURA DEL CORTE DE CONTROL\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "int i = 0;                      // Índice para recorrer el vector\n"
        "long long totalGeneral = 0;      // Acumulador global\n"
        "\n"
        "while (i < n) {                 // BUCLE EXTERNO: Por cada grupo\n"
        "    //\n"
        "    // ══════════════════════════════════════════════════════\n"
        "    // Al inicio de cada grupo, guardamos la clave actual\n"
        "    // ══════════════════════════════════════════════════════\n"
        "    int claveActual = v[i].cliente;  // ¿Quién es el cliente de este grupo?\n"
        "    long long subtotal = 0;          // Acumulador para este grupo\n"
        "\n"
        "    // ══════════════════════════════════════════════════════\n"
        "    // BUCLE INTERNO: Procesar mientras sea el MISMO cliente\n"
        "    // ══════════════════════════════════════════════════════\n"
        "    while (i < n && v[i].cliente == claveActual) {\n"
        "        //                │                    │\n"
        "        //                │                    └─ ¿Sigue siendo el mismo?\n"
        "        //                └─ ¿Quedan datos?\n"
        "\n"
        "        subtotal += v[i].importe;  // Acumular el importe\n"
        "        i++;                        // Avanzar al siguiente registro\n"
        "    }\n"
        "    // Al salir: o se acabaron los datos, o CAMBIÓ el cliente (¡CORTE!)\n"
        "\n"
        "    // ══════════════════════════════════════════════════════\n"
        "    // Imprimir el subtotal del grupo que acaba de terminar\n"
        "    // ══════════════════════════════════════════════════════\n"
        "    std::cout << \"Cliente \" << claveActual << \": \" << subtotal << std::endl;\n"
        "    totalGeneral += subtotal;\n"
        "}\n"
        "\n"
        "std::cout << \"TOTAL GENERAL: \" << totalGeneral << std::endl;"
    );

    explicacion({
        "El bucle EXTERNO procesa grupo por grupo (un grupo = todos los registros con la misma clave).",
        "claveActual = v[i].cliente: Al inicio de cada grupo, memorizo quién es el cliente actual.",
        "El bucle INTERNO suma MIENTRAS el cliente sea el mismo (v[i].cliente == claveActual).",
        "Cuando el cliente cambia, salimos del bucle interno = CORTE DE CONTROL.",
        "Al salir del bucle interno, imprimimos el subtotal y volvemos al bucle externo.",
        "El bucle externo continuará con el siguiente grupo (el nuevo cliente).",
        "i NO se reinicia - sigue avanzando continuamente por todos los datos."
    });

    std::cout << Color::CYAN << ">>> ERRORES COMUNES:" << Color::RESET << "\n";
    std::cout << "  • Olvidar que los datos DEBEN estar ordenados por la clave\n";
    std::cout << "  • Reiniciar 'i' al inicio del bucle externo (MAL)\n";
    std::cout << "  • No inicializar subtotal a 0 al inicio de cada grupo\n";
    std::cout << "  • Olvidar la condición i < n en el bucle interno\n\n";

    std::cout << Color::CYAN << ">>> APLICACIONES:" << Color::RESET << "\n";
    std::cout << "  • Resumen de ventas por vendedor/cliente/sucursal\n";
    std::cout << "  • Totales por fecha/mes/año\n";
    std::cout << "  • Cualquier reporte con subtotales agrupados\n\n";

    subtitulo("DEMOSTRACIÓN: Sistema de ventas con corte de control");
    std::cout << Color::YELLOW << "  (Ingresá las ventas ORDENADAS por número de cliente)\n" << Color::RESET;
    std::cout << "  Ejemplo: cliente 1, 1, 1, 2, 2, 3, 3, 3...\n\n";

    int n;
    while (true) {
        n = leerEntero("Cantidad de ventas N (>= 1): ");
        if (n >= 1) break;
    }

    std::vector<Venta> v(n);
    mensajeInfo("Ingresá las ventas en orden por cliente.");
    
    for (int i = 0; i < n; i++) {
        v[i].cliente = leerEntero("Venta #" + std::to_string(i + 1) + " cliente: ");
        v[i].importe = leerEntero("Venta #" + std::to_string(i + 1) + " importe: ");
    }

    // Mostrar datos ingresados
    std::cout << "\n" << Color::CYAN << ">>> DATOS INGRESADOS:" << Color::RESET << "\n";
    std::cout << "  ┌───────┬──────────┬─────────┐\n";
    std::cout << "  │   #   │ Cliente  │ Importe │\n";
    std::cout << "  ├───────┼──────────┼─────────┤\n";
    for (int i = 0; i < n; i++) {
        std::cout << "  │ " << std::setw(5) << i+1 << " │ " << std::setw(8) << v[i].cliente 
                  << " │ " << std::setw(7) << v[i].importe << " │\n";
    }
    std::cout << "  └───────┴──────────┴─────────┘\n";

    // Ejecutar corte de control con traza
    std::cout << "\n" << Color::YELLOW << ">>> EJECUCIÓN DEL ALGORITMO:" << Color::RESET << "\n";
    std::cout << "  ┌────────────────────────────────────────────────────────────────┐\n";
    std::cout << "  │ Procesando con Corte de Control...                            │\n";
    std::cout << "  └────────────────────────────────────────────────────────────────┘\n\n";

    long long totalGeneral = 0;
    int i = 0;
    int numGrupo = 1;
    
    while (i < n) {
        int clienteActual = v[i].cliente;
        long long subtotal = 0;
        int registrosEnGrupo = 0;
        int inicioGrupo = i;

        std::cout << "  " << Color::CYAN << "GRUPO " << numGrupo << " (Cliente " << clienteActual << "):" << Color::RESET << "\n";

        while (i < n && v[i].cliente == clienteActual) {
            std::cout << "    i=" << i << ": cliente=" << v[i].cliente 
                      << ", importe=" << v[i].importe 
                      << " → subtotal += " << v[i].importe 
                      << " = " << (subtotal + v[i].importe) << "\n";
            subtotal += v[i].importe;
            registrosEnGrupo++;
            i++;
        }

        std::cout << "    " << Color::YELLOW << ">>> CORTE: ";
        if (i < n) {
            std::cout << "Cliente cambió de " << clienteActual << " a " << v[i].cliente;
        } else {
            std::cout << "Fin de datos (i=" << i << " >= n=" << n << ")";
        }
        std::cout << Color::RESET << "\n";
        
        std::cout << "    " << Color::GREEN << "Subtotal Cliente " << clienteActual << ": " 
                  << subtotal << " (" << registrosEnGrupo << " ventas)" << Color::RESET << "\n\n";
        
        totalGeneral += subtotal;
        numGrupo++;
    }

    std::cout << "  ┌────────────────────────────────────────────────────────────────┐\n";
    std::cout << "  │ " << Color::BOLD << "TOTAL GENERAL = " << totalGeneral << Color::RESET 
              << std::setw(46 - std::to_string(totalGeneral).length()) << "" << "│\n";
    std::cout << "  └────────────────────────────────────────────────────────────────┘\n";
    
    ProgressManager pm; pm.marcarCompletado(23);
}

static bool mergeArchivosStreaming_impl(const std::string& aFile, const std::string& bFile, const std::string& outFile) {
    std::ifstream a(aFile);
    std::ifstream b(bFile);
    std::ofstream out(outFile);
    if (!a || !b || !out) return false;

    int x, y;
    bool okA = static_cast<bool>(a >> x);
    bool okB = static_cast<bool>(b >> y);

    while (okA && okB) {
        if (x <= y) {
            out << x << "\n";
            okA = static_cast<bool>(a >> x);
        } else {
            out << y << "\n";
            okB = static_cast<bool>(b >> y);
        }
    }
    while (okA) {
        out << x << "\n";
        okA = static_cast<bool>(a >> x);
    }
    while (okB) {
        out << y << "\n";
        okB = static_cast<bool>(b >> y);
    }
    return true;
}

void ejercicio27_merge_archivos_streaming() {
    titulo("Ejercicio 28 (Unidad 4/5): Merge de Archivos (Streaming)");
    
    // ═══════════════════════════════════════════════════════════════════════
    // TEORÍA EXTENDIDA
    // ═══════════════════════════════════════════════════════════════════════
    teoria("Apareamiento/Merge de Archivos (Streaming)", 
        "Técnica para unir dos archivos ORDENADOS en uno tercero también ORDENADO.\n"
        "    Se lee de a UN elemento de cada archivo (sin cargar todo a memoria).\n"
        "    Muy eficiente para archivos grandes que no caben en RAM.");
    
    std::cout << Color::YELLOW << ">>> ANALOGÍA:" << Color::RESET << "\n";
    std::cout << "    Tenés dos pilas de cartas ordenadas (menor arriba):\n";
    std::cout << "    • Mirás la carta de arriba de cada pila\n";
    std::cout << "    • La menor va a la pila de resultado\n";
    std::cout << "    • Repetís hasta que una pila se vacíe\n";
    std::cout << "    • Las cartas restantes van directo al resultado\n\n";

    std::cout << Color::CYAN << ">>> REQUISITOS:" << Color::RESET << "\n";
    std::cout << "    1. Ambos archivos DEBEN estar ordenados\n";
    std::cout << "    2. Se necesitan DOS punteros: uno por archivo\n";
    std::cout << "    3. El resultado queda automáticamente ordenado\n\n";

    std::cout << Color::CYAN << ">>> EJEMPLO VISUAL:" << Color::RESET << "\n";
    std::cout << "    Archivo A: [2, 5, 8]    Archivo B: [1, 4, 6, 9]\n";
    std::cout << "    \n";
    std::cout << "    Paso 1: Comparar 2 vs 1 → Escribir 1 (de B)\n";
    std::cout << "    Paso 2: Comparar 2 vs 4 → Escribir 2 (de A)\n";
    std::cout << "    Paso 3: Comparar 5 vs 4 → Escribir 4 (de B)\n";
    std::cout << "    Paso 4: Comparar 5 vs 6 → Escribir 5 (de A)\n";
    std::cout << "    Paso 5: Comparar 8 vs 6 → Escribir 6 (de B)\n";
    std::cout << "    Paso 6: Comparar 8 vs 9 → Escribir 8 (de A)\n";
    std::cout << "    Paso 7: A vacío, copiar 9 de B\n";
    std::cout << "    \n";
    std::cout << "    Resultado: [1, 2, 4, 5, 6, 8, 9] ✓ Ordenado\n\n";

    std::cout << Color::CYAN << ">>> ¿POR QUÉ 'STREAMING'?" << Color::RESET << "\n";
    std::cout << "    'Streaming' significa procesar de a poco, sin cargar todo.\n";
    std::cout << "    Podés hacer merge de archivos de 10GB con solo unos bytes de RAM.\n";
    std::cout << "    Solo necesitás tener en memoria UN elemento de cada archivo.\n\n";

    mostrarAlgoritmo(
        "// ═══════════════════════════════════════════════════════════\n"
        "// ALGORITMO DE MERGE DE ARCHIVOS\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "\n"
        "std::ifstream archivoA(\"a.txt\");\n"
        "std::ifstream archivoB(\"b.txt\");\n"
        "std::ofstream salida(\"resultado.txt\");\n"
        "\n"
        "int x, y;                          // Las 'cabezas' de cada archivo\n"
        "bool hayA = (archivoA >> x);       // Leer primer elemento de A\n"
        "bool hayB = (archivoB >> y);       // Leer primer elemento de B\n"
        "\n"
        "// ══════════════════════════════════════════════════════════════\n"
        "// FASE 1: Mientras AMBOS archivos tengan datos\n"
        "// ══════════════════════════════════════════════════════════════\n"
        "while (hayA && hayB) {\n"
        "    if (x <= y) {\n"
        "        // x es menor o igual, escribirlo y avanzar SOLO A\n"
        "        salida << x << \"\\n\";\n"
        "        hayA = (archivoA >> x);    // Leer siguiente de A\n"
        "    } else {\n"
        "        // y es menor, escribirlo y avanzar SOLO B\n"
        "        salida << y << \"\\n\";\n"
        "        hayB = (archivoB >> y);    // Leer siguiente de B\n"
        "    }\n"
        "}\n"
        "\n"
        "// ══════════════════════════════════════════════════════════════\n"
        "// FASE 2: Copiar lo que queda de A (si quedó algo)\n"
        "// ══════════════════════════════════════════════════════════════\n"
        "while (hayA) {\n"
        "    salida << x << \"\\n\";\n"
        "    hayA = (archivoA >> x);\n"
        "}\n"
        "\n"
        "// ══════════════════════════════════════════════════════════════\n"
        "// FASE 3: Copiar lo que queda de B (si quedó algo)\n"
        "// ══════════════════════════════════════════════════════════════\n"
        "while (hayB) {\n"
        "    salida << y << \"\\n\";\n"
        "    hayB = (archivoB >> y);\n"
        "}"
    );

    explicacion({
        "hayA/hayB: Booleanos que indican si hay más datos en cada archivo.",
        "x, y: Las 'cabezas' actuales - el próximo elemento de cada archivo.",
        "Fase 1: Comparar las cabezas, escribir la menor, avanzar SOLO ese archivo.",
        "Cuando uno se vacía, salimos del primer while.",
        "Fases 2 y 3: Copiar lo que quede del archivo que no se vació.",
        "Resultado: Archivo ordenado sin haber cargado todo a memoria."
    });

    std::cout << Color::CYAN << ">>> COMPLEJIDAD:" << Color::RESET << "\n";
    std::cout << "  • Tiempo: O(n + m) donde n y m son las longitudes de los archivos\n";
    std::cout << "  • Espacio: O(1) - solo dos variables para las 'cabezas'\n";
    std::cout << "  • Mucho más eficiente que cargar todo, concatenar y ordenar\n\n";

    subtitulo("DEMOSTRACIÓN: Merge de dos vectores → archivos");
    std::cout << Color::YELLOW << "  (Vamos a crear dos vectores, ordenarlos, guardarlos en archivos,\n";
    std::cout << "   y luego hacer el merge leyendo de los archivos)\n" << Color::RESET;
    
    std::cout << "\n" << Color::CYAN << ">>> VECTOR A:" << Color::RESET << "\n";
    std::vector<int> a = leerVectorN_local();
    
    std::cout << "\n" << Color::CYAN << ">>> VECTOR B:" << Color::RESET << "\n";
    std::vector<int> b = leerVectorN_local();
    
    // Ordenar ambos vectores
    bubbleSort_local(a);
    bubbleSort_local(b);
    
    std::cout << "\n" << Color::CYAN << ">>> VECTORES ORDENADOS:" << Color::RESET << "\n";
    std::cout << "  A ordenado: [";
    for (size_t i = 0; i < a.size(); i++) {
        if (i > 0) std::cout << ", ";
        std::cout << a[i];
    }
    std::cout << "]\n";
    
    std::cout << "  B ordenado: [";
    for (size_t i = 0; i < b.size(); i++) {
        if (i > 0) std::cout << ", ";
        std::cout << b[i];
    }
    std::cout << "]\n";
    
    std::string fA = "data/a.txt";
    std::string fB = "data/b.txt";
    std::string fM = "data/merge_stream.txt";
    
    if (!escribirVectorArchivo(fA, a) || !escribirVectorArchivo(fB, b)) {
        std::cout << Color::RED << "Error escribiendo archivos aux.\n" << Color::RESET;
        return;
    }
    
    std::cout << "\n  Archivos creados: " << fA << " y " << fB << "\n";

    // Hacer el merge con traza
    std::cout << "\n" << Color::YELLOW << ">>> EJECUCIÓN DEL MERGE:" << Color::RESET << "\n";
    std::cout << "  ┌────────┬────────┬──────────────────────────────────────┐\n";
    std::cout << "  │   x    │   y    │ Acción                               │\n";
    std::cout << "  ├────────┼────────┼──────────────────────────────────────┤\n";
    
    std::ifstream inA(fA);
    std::ifstream inB(fB);
    std::ofstream out(fM);
    
    int x, y;
    bool okA = static_cast<bool>(inA >> x);
    bool okB = static_cast<bool>(inB >> y);
    
    std::vector<int> resultado;
    
    while (okA && okB) {
        if (x <= y) {
            std::cout << "  │ " << std::setw(6) << x << " │ " << std::setw(6) << y 
                      << " │ " << x << " <= " << y << " → Escribir " << Color::GREEN << x << Color::RESET 
                      << " (de A)" << std::setw(10) << "" << "│\n";
            out << x << "\n";
            resultado.push_back(x);
            okA = static_cast<bool>(inA >> x);
        } else {
            std::cout << "  │ " << std::setw(6) << x << " │ " << std::setw(6) << y 
                      << " │ " << x << " > " << y << " → Escribir " << Color::GREEN << y << Color::RESET 
                      << " (de B)" << std::setw(11) << "" << "│\n";
            out << y << "\n";
            resultado.push_back(y);
            okB = static_cast<bool>(inB >> y);
        }
    }
    
    // Copiar resto de A
    while (okA) {
        std::cout << "  │ " << std::setw(6) << x << " │   EOF  │ B vacío → Copiar " 
                  << Color::GREEN << x << Color::RESET << " de A" << std::setw(14) << "" << "│\n";
        out << x << "\n";
        resultado.push_back(x);
        okA = static_cast<bool>(inA >> x);
    }
    
    // Copiar resto de B
    while (okB) {
        std::cout << "  │   EOF  │ " << std::setw(6) << y << " │ A vacío → Copiar " 
                  << Color::GREEN << y << Color::RESET << " de B" << std::setw(14) << "" << "│\n";
        out << y << "\n";
        resultado.push_back(y);
        okB = static_cast<bool>(inB >> y);
    }
    
    std::cout << "  └────────┴────────┴──────────────────────────────────────┘\n";
    
    std::cout << "\n" << Color::CYAN << ">>> RESULTADO FINAL:" << Color::RESET << "\n";
    std::cout << "  Archivo '" << fM << "': [";
    for (size_t i = 0; i < resultado.size(); i++) {
        if (i > 0) std::cout << ", ";
        std::cout << resultado[i];
    }
    std::cout << "]\n";
    
    // Verificar que está ordenado
    bool ordenado = true;
    for (size_t i = 1; i < resultado.size(); i++) {
        if (resultado[i] < resultado[i-1]) {
            ordenado = false;
            break;
        }
    }
    
    std::cout << "  Verificación: " << (ordenado ? Color::GREEN + "✓ Ordenado correctamente" : Color::RED + "✗ Error en ordenamiento") 
              << Color::RESET << "\n";
    
    mensajeExito("Archivos generados: " + fA + ", " + fB + ", " + fM);
    
    ProgressManager pm; pm.marcarCompletado(28);
}
