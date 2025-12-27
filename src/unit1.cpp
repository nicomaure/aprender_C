#include "unit1.h"
#include "utils.h"
#include "progress.h"
#include <vector>
#include <iomanip>
#include <cctype>

static void marcar(int id) {
    ProgressManager pm;
    pm.marcarCompletado(id);
}

void ejercicio01_holaMundo() {
    titulo("Ejercicio 01 (Unidad 1): Hola Mundo");
    
    // ═══════════════════════════════════════════════════════════════════════
    // TEORÍA EXTENDIDA
    // ═══════════════════════════════════════════════════════════════════════
    teoria("Salida Estándar (cout)", 
        "En C++ usamos 'std::cout' para imprimir en la consola.\n"
        "    Pensalo como una TUBERÍA que conecta tu programa con la pantalla.\n"
        "    Todo lo que 'mandás' por cout aparece escrito en la terminal.");
    
    std::cout << Color::YELLOW << ">>> ANALOGÍA:" << Color::RESET << "\n";
    std::cout << "    Imaginá que cout es como un megáfono: vos le decís algo\n";
    std::cout << "    y él lo grita para que todos lo vean en pantalla.\n\n";
    
    mostrarAlgoritmo(
        "#include <iostream>  // Línea 1: Incluir librería\n"
        "                     // Sin esto, cout NO existe\n"
        "\n"
        "int main() {         // Línea 2: Función principal\n"
        "                     // Todo programa C++ empieza aquí\n"
        "\n"
        "    std::cout << \"Hola, mundo!\" << \"\\n\";\n"
        "    //  │       │       │            │\n"
        "    //  │       │       │            └─ Salto de línea (Enter)\n"
        "    //  │       │       └─ El texto que queremos mostrar\n"
        "    //  │       └─ Operador \"enviar hacia\" (inserción)\n"
        "    //  └─ Objeto de salida (la pantalla)\n"
        "\n"
        "    return 0;        // Línea final: Indica que todo salió bien\n"
        "}"
    );

    explicacion({
        "#include <iostream>: OBLIGATORIO para usar cout. Es como 'importar' la capacidad de escribir en pantalla.",
        "std::cout: 'std' es el espacio de nombres estándar (standard). 'cout' significa 'character output'.",
        "<<: Operador de INSERCIÓN. La flecha apunta hacia donde van los datos (hacia cout = pantalla).",
        "\"Hola\": Texto entre comillas dobles = cadena de caracteres (string literal).",
        "\"\\n\": Carácter especial de ESCAPE. La barra invertida indica que 'n' no es la letra n, sino 'newline'.",
        ";: PUNTO Y COMA al final de cada instrucción. ¡Si lo olvidás, el compilador te da error!"
    });
    
    std::cout << Color::CYAN << ">>> ERRORES COMUNES:" << Color::RESET << "\n";
    std::cout << "  ❌ Olvidar el ; al final → Error de compilación\n";
    std::cout << "  ❌ Escribir Cout (mayúscula) → C++ distingue mayúsculas/minúsculas\n";
    std::cout << "  ❌ Olvidar #include <iostream> → 'cout' no está definido\n";
    std::cout << "  ❌ Usar comillas simples 'Hola' → Las simples son para UN solo carácter\n\n";
    
    subtitulo("EJECUCIÓN EN VIVO:");
    std::cout << "\n  Ahora el programa ejecuta la línea:\n";
    std::cout << Color::CYAN << "    std::cout << \"Hola, mundo. Estoy practicando C++!\" << \"\\n\";\n" << Color::RESET;
    std::cout << "\n  RESULTADO → ";
    std::cout << Color::GREEN << Color::BOLD << "Hola, mundo. Estoy practicando C++!" << Color::RESET << "\n";
    
    std::cout << "\n" << Color::YELLOW << ">>> ¿QUÉ PASÓ INTERNAMENTE?" << Color::RESET << "\n";
    std::cout << "  1. El operador << tomó el texto \"Hola, mundo...\" \n";
    std::cout << "  2. Lo envió al objeto cout\n";
    std::cout << "  3. cout lo pasó al sistema operativo\n";
    std::cout << "  4. El SO lo dibujó en tu terminal\n";
    std::cout << "  5. El \"\\n\" hizo que el cursor baje a la siguiente línea\n";
    
    marcar(1);
}

void ejercicio02_sumaDosNumeros() {
    titulo("Ejercicio 02 (Unidad 1): Suma de dos números");
    
    // ═══════════════════════════════════════════════════════════════════════
    // TEORÍA EXTENDIDA
    // ═══════════════════════════════════════════════════════════════════════
    teoria("Entrada (cin), Variables y Operaciones", 
        "Las VARIABLES son como cajas etiquetadas donde guardamos datos.\n"
        "    'cin' permite que el USUARIO llene esas cajas escribiendo desde el teclado.\n"
        "    Luego podemos OPERAR con el contenido de las cajas (sumar, restar, etc).");

    std::cout << Color::YELLOW << ">>> ANALOGÍA:" << Color::RESET << "\n";
    std::cout << "    Pensá en variables como cajones con etiqueta:\n";
    std::cout << "    - Cajón 'a' guarda un número\n";
    std::cout << "    - Cajón 'b' guarda otro número\n";
    std::cout << "    - Cajón 'suma' guarda el resultado de a + b\n\n";

    mostrarAlgoritmo(
        "int a;           // Paso 1: Crear cajón 'a' para guardar un entero\n"
        "int b;           // Paso 2: Crear cajón 'b' para guardar un entero\n"
        "\n"
        "cin >> a;        // Paso 3: Usuario escribe → valor va al cajón 'a'\n"
        "//   │    │\n"
        "//   │    └─ Variable destino (donde se guarda)\n"
        "//   └─ Operador de EXTRACCIÓN (saca del teclado)\n"
        "\n"
        "cin >> b;        // Paso 4: Usuario escribe → valor va al cajón 'b'\n"
        "\n"
        "int suma = a + b; // Paso 5: Crear 'suma' y guardar el resultado\n"
        "//          │ │\n"
        "//          │ └─ Operador de suma\n"
        "//          └─ Leer contenido del cajón 'a'\n"
        "\n"
        "cout << suma;    // Paso 6: Mostrar el contenido de 'suma'"
    );

    explicacion({
        "int: Tipo de dato 'entero' (integer). Solo números sin decimales: -5, 0, 42, etc.",
        "int a: Reserva espacio en memoria y le pone la etiqueta 'a'. El valor inicial es BASURA (no definido).",
        "cin >>: El operador >> 'extrae' datos del teclado. La flecha apunta hacia donde va el dato (hacia 'a').",
        "cin >> a: El programa SE DETIENE esperando que escribas. Cuando apretás Enter, el valor va a 'a'.",
        "a + b: Lee el contenido de ambas cajas y calcula la suma. Las cajas NO se modifican.",
        "int suma = a + b: Crea nueva caja 'suma' e INMEDIATAMENTE le asigna el resultado.",
        "cout << suma: Muestra el VALOR guardado en 'suma', no el texto 'suma'."
    });
    
    std::cout << Color::CYAN << ">>> DIFERENCIA IMPORTANTE:" << Color::RESET << "\n";
    std::cout << "  • cout << \"suma\"  → Imprime la palabra 'suma' (texto literal)\n";
    std::cout << "  • cout << suma    → Imprime el VALOR de la variable suma (ej: 15)\n\n";
    
    std::cout << Color::CYAN << ">>> TIPOS DE DATOS BÁSICOS:" << Color::RESET << "\n";
    std::cout << "  • int      → Enteros: -5, 0, 100\n";
    std::cout << "  • double   → Decimales: 3.14, -0.5\n";
    std::cout << "  • char     → Un carácter: 'A', '7', '@'\n";
    std::cout << "  • bool     → Verdadero/Falso: true, false\n";
    std::cout << "  • string   → Texto: \"Hola mundo\"\n\n";

    subtitulo("AHORA VOS PROBÁ:");
    std::cout << Color::YELLOW << "  (Tip: probá con números simples primero, ej: 3 y 5)\n" << Color::RESET;
    
    int a = leerEntero("Ingresá a: ");
    
    std::cout << Color::GREEN << "  [✓] Guardado: a = " << a << Color::RESET << "\n";
    
    int b = leerEntero("Ingresá b: ");
    
    std::cout << Color::GREEN << "  [✓] Guardado: b = " << b << Color::RESET << "\n";
    
    // TRAZA PASO A PASO
    std::cout << "\n" << Color::YELLOW << ">>> TRAZA DE EJECUCIÓN:" << Color::RESET << "\n";
    std::cout << "  ┌─────────────────────────────────────────┐\n";
    std::cout << "  │ Paso 1: int a      → Cajón 'a' creado   │\n";
    std::cout << "  │ Paso 2: int b      → Cajón 'b' creado   │\n";
    std::cout << "  │ Paso 3: cin >> a   → a = " << std::setw(5) << a << "          │\n";
    std::cout << "  │ Paso 4: cin >> b   → b = " << std::setw(5) << b << "          │\n";
    
    int suma = a + b;
    
    std::cout << "  │ Paso 5: a + b      → " << a << " + " << b << " = " << suma << std::setw(10-std::to_string(suma).length()) << "" << "│\n";
    std::cout << "  │ Paso 6: suma = " << suma << std::setw(21-std::to_string(suma).length()) << "" << "│\n";
    std::cout << "  └─────────────────────────────────────────┘\n";
    
    std::cout << "\n" << Color::BOLD << "RESULTADO: a + b = " << Color::GREEN << suma << Color::RESET << "\n";
    
    // Explicación de qué pasó en memoria
    std::cout << "\n" << Color::YELLOW << ">>> ¿QUÉ PASÓ EN LA MEMORIA?" << Color::RESET << "\n";
    std::cout << "  Memoria RAM (simplificada):\n";
    std::cout << "  ┌────────┬────────┬────────┐\n";
    std::cout << "  │   a    │   b    │  suma  │\n";
    std::cout << "  │   " << std::setw(3) << a << "  │   " << std::setw(3) << b << "  │   " << std::setw(3) << suma << "  │\n";
    std::cout << "  └────────┴────────┴────────┘\n";
    
    marcar(2);
}

void ejercicio03_parImpar() {
    titulo("Ejercicio 03 (Unidad 1): Par o impar");
    
    // ═══════════════════════════════════════════════════════════════════════
    // TEORÍA EXTENDIDA
    // ═══════════════════════════════════════════════════════════════════════
    teoria("Condicional (if/else) y Operador Módulo (%)", 
        "El IF permite que el programa tome DECISIONES basándose en condiciones.\n"
        "    El operador % (módulo) calcula el RESTO de una división entera.\n"
        "    Si un número dividido por 2 tiene resto 0, es PAR. Si no, es IMPAR.");
    
    std::cout << Color::YELLOW << ">>> ANALOGÍA:" << Color::RESET << "\n";
    std::cout << "    El IF es como una bifurcación en el camino:\n";
    std::cout << "    - Si la condición es VERDADERA → vas por el camino A\n";
    std::cout << "    - Si la condición es FALSA → vas por el camino B (else)\n\n";
    
    std::cout << Color::CYAN << ">>> EL OPERADOR MÓDULO (%):" << Color::RESET << "\n";
    std::cout << "    % devuelve el RESTO de dividir:\n";
    std::cout << "    • 10 % 3 = 1  (porque 10 = 3*3 + 1, sobra 1)\n";
    std::cout << "    • 8 % 2 = 0   (porque 8 = 2*4 + 0, sobra 0 → PAR)\n";
    std::cout << "    • 7 % 2 = 1   (porque 7 = 2*3 + 1, sobra 1 → IMPAR)\n";
    std::cout << "    • 15 % 5 = 0  (porque 15 = 5*3 + 0, división exacta)\n\n";
    
    mostrarAlgoritmo(
        "int n;\n"
        "cin >> n;              // Leer el número\n"
        "\n"
        "if (n % 2 == 0) {      // ¿El resto de n/2 es cero?\n"
        "//  │    │  │\n"
        "//  │    │  └─ Comparación de IGUALDAD (¿es igual a?)\n"
        "//  │    └─ Operador módulo (resto)\n"
        "//  └─ El número a evaluar\n"
        "\n"
        "    cout << \"Es par\";  // Se ejecuta SI la condición es verdadera\n"
        "}\n"
        "else {                  // Se ejecuta SI la condición es falsa\n"
        "    cout << \"Es impar\";\n"
        "}"
    );

    explicacion({
        "if (condición): Evalúa si lo que está entre paréntesis es VERDADERO o FALSO.",
        "n % 2: Calcula el resto de dividir n por 2.",
        "==: Operador de COMPARACIÓN (¿son iguales?). ¡OJO! No confundir con = (asignación).",
        "n % 2 == 0: Pregunta '¿el resto de n/2 es igual a 0?'. Si sí → par.",
        "{ }: Las llaves agrupan las instrucciones que pertenecen al if o al else.",
        "else: Bloque alternativo. Se ejecuta SOLO si el if fue falso."
    });
    
    std::cout << Color::RED << ">>> ¡CUIDADO! ERROR MUY COMÚN:" << Color::RESET << "\n";
    std::cout << "  ❌ if (n % 2 = 0)   → INCORRECTO (= es asignación)\n";
    std::cout << "  ✓ if (n % 2 == 0)  → CORRECTO (== es comparación)\n\n";
    
    std::cout << Color::CYAN << ">>> OTROS OPERADORES DE COMPARACIÓN:" << Color::RESET << "\n";
    std::cout << "  • ==  ¿es igual a?\n";
    std::cout << "  • !=  ¿es distinto a?\n";
    std::cout << "  • <   ¿es menor que?\n";
    std::cout << "  • >   ¿es mayor que?\n";
    std::cout << "  • <=  ¿es menor o igual?\n";
    std::cout << "  • >=  ¿es mayor o igual?\n\n";

    subtitulo("AHORA VOS PROBÁ:");
    std::cout << Color::YELLOW << "  (Tip: probá 4, 7, 0, -3 para ver distintos casos)\n" << Color::RESET;
    
    int n = leerEntero("Ingresá n: ");
    
    // TRAZA DETALLADA
    std::cout << "\n" << Color::YELLOW << ">>> TRAZA DE EJECUCIÓN:" << Color::RESET << "\n";
    std::cout << "  ┌─────────────────────────────────────────────┐\n";
    std::cout << "  │ Valor ingresado: n = " << std::setw(5) << n << "                 │\n";
    std::cout << "  │                                             │\n";
    std::cout << "  │ Cálculo: n % 2 = " << n << " % 2 = " << (n % 2) << "                  │\n";
    std::cout << "  │                                             │\n";
    std::cout << "  │ Pregunta: ¿" << (n % 2) << " == 0?                           │\n";
    
    if (n % 2 == 0) {
        std::cout << "  │ Respuesta: SÍ (verdadero) → Entrar al IF    │\n";
        std::cout << "  └─────────────────────────────────────────────┘\n";
        std::cout << "\n" << Color::BOLD << "RESULTADO: " << n << " es " << Color::CYAN << "PAR" << Color::RESET << "\n";
        std::cout << "  (porque " << n << " = 2 × " << (n/2) << " + 0, no sobra nada)\n";
    } else {
        std::cout << "  │ Respuesta: NO (falso) → Saltar al ELSE     │\n";
        std::cout << "  └─────────────────────────────────────────────┘\n";
        std::cout << "\n" << Color::BOLD << "RESULTADO: " << n << " es " << Color::MAGENTA << "IMPAR" << Color::RESET << "\n";
        std::cout << "  (porque " << n << " = 2 × " << (n/2) << " + " << (n % 2) << ", sobra " << (n % 2) << ")\n";
    }
    
    // Mostrar flujo visual
    std::cout << "\n" << Color::YELLOW << ">>> FLUJO DEL PROGRAMA:" << Color::RESET << "\n";
    std::cout << "                    ┌─────┐\n";
    std::cout << "                    │  n  │\n";
    std::cout << "                    └──┬──┘\n";
    std::cout << "                       ▼\n";
    std::cout << "                 ┌───────────┐\n";
    std::cout << "                 │ n%2 == 0? │\n";
    std::cout << "                 └─────┬─────┘\n";
    if (n % 2 == 0) {
        std::cout << "            SÍ ←─────┴─────→ NO\n";
        std::cout << "            ▼                 │\n";
        std::cout << "       ┌─────────┐            │\n";
        std::cout << "   ══▶ │  \"PAR\"  │            │\n";
        std::cout << "       └─────────┘            │\n";
    } else {
        std::cout << "            SÍ ←─────┴─────→ NO\n";
        std::cout << "            │                 ▼\n";
        std::cout << "            │            ┌─────────┐\n";
        std::cout << "            │        ══▶ │ \"IMPAR\" │\n";
        std::cout << "            │            └─────────┘\n";
    }
    
    marcar(3);
}

void ejercicio04_maxDeTres() {
    titulo("Ejercicio 04 (Unidad 1): Máximo de tres");
    
    // ═══════════════════════════════════════════════════════════════════════
    // TEORÍA EXTENDIDA
    // ═══════════════════════════════════════════════════════════════════════
    teoria("Algoritmo de Búsqueda de Máximo", 
        "Estrategia del 'Rey de la Colina': Empezamos asumiendo un ganador provisional,\n"
        "    y luego lo desafiamos con cada competidor. Si alguien es mejor, lo reemplazamos.");
    
    std::cout << Color::YELLOW << ">>> ANALOGÍA:" << Color::RESET << "\n";
    std::cout << "    Imaginá un torneo de altura:\n";
    std::cout << "    1. El jugador A sube a la colina (es el campeón inicial)\n";
    std::cout << "    2. B desafía a A. Si B es más alto, B sube y A baja\n";
    std::cout << "    3. C desafía al campeón actual. Si C es más alto, C gana\n";
    std::cout << "    4. El que queda arriba al final es el más alto\n\n";

    mostrarAlgoritmo(
        "int a, b, c;\n"
        "cin >> a >> b >> c;    // Leer los tres números\n"
        "\n"
        "int max = a;           // Paso 1: A es el campeón inicial\n"
        "//       │\n"
        "//       └─ Copiamos el valor de 'a' en 'max'\n"
        "\n"
        "if (b > max) {         // Paso 2: ¿B supera al campeón?\n"
        "    max = b;           // Si sí, B es el nuevo campeón\n"
        "}\n"
        "\n"
        "if (c > max) {         // Paso 3: ¿C supera al campeón actual?\n"
        "    max = c;           // Si sí, C es el nuevo campeón\n"
        "}\n"
        "\n"
        "cout << max;           // Mostrar al ganador final"
    );

    explicacion({
        "int max = a: Elegimos a 'a' como máximo temporal (hipótesis inicial).",
        "if (b > max): ¿Es 'b' ESTRICTAMENTE mayor que nuestro máximo actual?",
        "max = b: ACTUALIZAMOS el máximo. El valor anterior se pierde, ahora max contiene el valor de b.",
        "if (c > max): Repetimos el desafío con 'c'.",
        "Al final, 'max' contiene al ganador que sobrevivió todos los desafíos."
    });
    
    std::cout << Color::CYAN << ">>> ¿POR QUÉ FUNCIONA?" << Color::RESET << "\n";
    std::cout << "  • Si a era el mayor → nunca se actualizó, sigue siendo max\n";
    std::cout << "  • Si b era el mayor → reemplazó a 'a', y c no lo superó\n";
    std::cout << "  • Si c era el mayor → reemplazó a quien estaba antes\n\n";

    std::cout << Color::CYAN << ">>> VARIANTE: USANDO else if" << Color::RESET << "\n";
    std::cout << "  También se puede hacer así (menos eficiente pero más explícito):\n";
    std::cout << "    if (a >= b && a >= c) max = a;\n";
    std::cout << "    else if (b >= a && b >= c) max = b;\n";
    std::cout << "    else max = c;\n\n";

    subtitulo("AHORA VOS PROBÁ:");
    std::cout << Color::YELLOW << "  (Tip: probá casos como 5,3,8 / 10,10,5 / -1,-5,-3)\n" << Color::RESET;
    
    int a = leerEntero("Ingresá a: ");
    int b = leerEntero("Ingresá b: ");
    int c = leerEntero("Ingresá c: ");

    // TRAZA PASO A PASO VISUAL
    std::cout << "\n" << Color::YELLOW << ">>> TRAZA PASO A PASO:" << Color::RESET << "\n";
    std::cout << "  ╔═══════════════════════════════════════════════════════════╗\n";
    std::cout << "  ║  Valores: a=" << std::setw(3) << a << ", b=" << std::setw(3) << b << ", c=" << std::setw(3) << c << "                          ║\n";
    std::cout << "  ╠═══════════════════════════════════════════════════════════╣\n";
    
    int m = a;
    std::cout << "  ║  Paso 1: max = a = " << std::setw(3) << m << "                                  ║\n";
    std::cout << "  ║          🏆 Campeón actual: " << std::setw(3) << m << "                         ║\n";
    std::cout << "  ╠═══════════════════════════════════════════════════════════╣\n";
    
    std::cout << "  ║  Paso 2: ¿b > max?  →  ¿" << b << " > " << m << "?                            ║\n";
    if (b > m) {
        std::cout << "  ║          ✓ SÍ! " << b << " es mayor que " << m << "                         ║\n";
        std::cout << "  ║          → max = " << b << " (B destronó al campeón)               ║\n";
        m = b;
        std::cout << "  ║          🏆 Nuevo campeón: " << std::setw(3) << m << "                          ║\n";
    } else {
        std::cout << "  ║          ✗ NO. " << b << " no supera a " << m << "                          ║\n";
        std::cout << "  ║          → max sigue siendo " << m << "                            ║\n";
    }
    std::cout << "  ╠═══════════════════════════════════════════════════════════╣\n";
    
    std::cout << "  ║  Paso 3: ¿c > max?  →  ¿" << c << " > " << m << "?                            ║\n";
    if (c > m) {
        std::cout << "  ║          ✓ SÍ! " << c << " es mayor que " << m << "                         ║\n";
        std::cout << "  ║          → max = " << c << " (C destronó al campeón)               ║\n";
        m = c;
        std::cout << "  ║          🏆 Nuevo campeón: " << std::setw(3) << m << "                          ║\n";
    } else {
        std::cout << "  ║          ✗ NO. " << c << " no supera a " << m << "                          ║\n";
        std::cout << "  ║          → max sigue siendo " << m << "                            ║\n";
    }
    std::cout << "  ╠═══════════════════════════════════════════════════════════╣\n";
    std::cout << "  ║                                                           ║\n";
    std::cout << "  ║  RESULTADO FINAL: Máximo = " << Color::GREEN << Color::BOLD << std::setw(3) << m << Color::RESET << "                          ║\n";
    std::cout << "  ║                                                           ║\n";
    std::cout << "  ╚═══════════════════════════════════════════════════════════╝\n";
    
    marcar(4);
}

void ejercicio05_promedioVector() {
    titulo("Ejercicio 05 (Unidad 1): Promedio de N números");
    
    // ═══════════════════════════════════════════════════════════════════════
    // TEORÍA EXTENDIDA
    // ═══════════════════════════════════════════════════════════════════════
    teoria("Bucle FOR, Acumuladores y Contadores", 
        "Cuando necesitamos repetir algo N veces, usamos un BUCLE (loop).\n"
        "    Un ACUMULADOR es una variable que va 'juntando' valores (suma += x).\n"
        "    Un CONTADOR es una variable que cuenta cuántas veces pasó algo.");
    
    std::cout << Color::YELLOW << ">>> ANALOGÍA:" << Color::RESET << "\n";
    std::cout << "    Pensá en un cajero contando billetes:\n";
    std::cout << "    - Tiene un contador: 'llevo N billetes'\n";
    std::cout << "    - Tiene un acumulador: 'llevo $X en total'\n";
    std::cout << "    - Repite: tomar billete, sumarlo al total, aumentar contador\n\n";

    std::cout << Color::CYAN << ">>> ANATOMÍA DEL BUCLE FOR:" << Color::RESET << "\n";
    std::cout << "  for (int i = 0; i < n; i++) {\n";
    std::cout << "       ─────────  ─────  ───\n";
    std::cout << "           │        │     │\n";
    std::cout << "           │        │     └─ INCREMENTO: qué pasa al final de cada vuelta\n";
    std::cout << "           │        └─ CONDICIÓN: seguimos MIENTRAS esto sea verdad\n";
    std::cout << "           └─ INICIALIZACIÓN: se ejecuta UNA sola vez al empezar\n\n";

    mostrarAlgoritmo(
        "int n;                    // Cantidad de números\n"
        "cin >> n;\n"
        "\n"
        "long long suma = 0;       // Acumulador (empieza en 0)\n"
        "//                │\n"
        "//                └─ 'long long' permite números MUY grandes\n"
        "\n"
        "for (int i = 0; i < n; i++) {\n"
        "//       │      │       │\n"
        "//       │      │       └─ i++ es lo mismo que i = i + 1\n"
        "//       │      └─ Mientras i sea MENOR que n\n"
        "//       └─ Empezamos con i = 0\n"
        "\n"
        "    int x;\n"
        "    cin >> x;             // Leer un número\n"
        "    suma = suma + x;      // Acumular (también: suma += x)\n"
        "}\n"
        "\n"
        "double promedio = (double)suma / n;  // Dividir para obtener promedio"
    );

    explicacion({
        "long long suma = 0: Creamos el acumulador y lo inicializamos en 0. Si no, tendría BASURA.",
        "for (int i = 0; ...): La variable 'i' se llama 'índice' o 'contador del bucle'.",
        "i < n: El bucle se repite mientras i sea menor que n. Cuando i == n, se detiene.",
        "i++: Al final de cada vuelta, i aumenta en 1. Es un atajo para i = i + 1.",
        "suma = suma + x: Tomamos el valor anterior de suma, le añadimos x, y guardamos el nuevo valor.",
        "(double)suma / n: CASTEO. Convertimos suma a decimal antes de dividir para no perder precisión."
    });
    
    std::cout << Color::RED << ">>> ¡CUIDADO CON LA DIVISIÓN ENTERA!" << Color::RESET << "\n";
    std::cout << "  Si suma = 7 y n = 2:\n";
    std::cout << "    • suma / n = 7 / 2 = 3      (¡Perdimos el 0.5!)\n";
    std::cout << "    • (double)suma / n = 3.5   (Correcto)\n\n";

    std::cout << Color::CYAN << ">>> CICLO DE VIDA DEL FOR:" << Color::RESET << "\n";
    std::cout << "  1. INICIALIZAR i = 0\n";
    std::cout << "  2. ¿i < n? Si NO → terminar\n";
    std::cout << "  3. Ejecutar el cuerpo del bucle\n";
    std::cout << "  4. i++\n";
    std::cout << "  5. Volver al paso 2\n\n";

    subtitulo("AHORA VOS PROBÁ:");
    std::cout << Color::YELLOW << "  (Tip: probá con 3 números simples, ej: 10, 20, 30)\n" << Color::RESET;
    
    int n;
    while (true) {
        n = leerEntero("Ingresá N (cantidad de números): ");
        if (n >= 1) break;
        std::cout << Color::RED << "  N debe ser al menos 1\n" << Color::RESET;
    }

    std::cout << "\n" << Color::YELLOW << ">>> TRAZA DE EJECUCIÓN:" << Color::RESET << "\n";
    std::cout << "  ┌────────┬─────────┬──────────┬─────────────────────────────┐\n";
    std::cout << "  │ Vuelta │ Valor x │   suma   │ Operación                   │\n";
    std::cout << "  ├────────┼─────────┼──────────┼─────────────────────────────┤\n";
    std::cout << "  │ inicio │    -    │    0     │ suma = 0 (inicialización)   │\n";

    long long suma = 0;
    for (int i = 0; i < n; i++) {
        int x = leerEntero("Valor #" + std::to_string(i + 1) + ": ");
        long long sumaAnterior = suma;
        suma += x;
        std::cout << "  │   " << std::setw(2) << (i+1) << "   │  " << std::setw(5) << x << "  │  " 
                  << std::setw(6) << suma << "  │ " << sumaAnterior << " + " << x << " = " << suma << std::setw(16 - std::to_string(suma).length() - std::to_string(sumaAnterior).length() - std::to_string(x).length()) << "" << "│\n";
    }
    std::cout << "  └────────┴─────────┴──────────┴─────────────────────────────┘\n";

    double promedio = static_cast<double>(suma) / n;
    
    std::cout << "\n" << Color::YELLOW << ">>> CÁLCULO DEL PROMEDIO:" << Color::RESET << "\n";
    std::cout << "  promedio = suma / n\n";
    std::cout << "  promedio = " << suma << " / " << n << "\n";
    std::cout << "  promedio = " << Color::GREEN << Color::BOLD << std::fixed << std::setprecision(2) << promedio << Color::RESET << "\n";
    
    std::cout << "\n" << Color::CYAN << ">>> RESUMEN:" << Color::RESET << "\n";
    std::cout << "  • Cantidad de números (n): " << n << "\n";
    std::cout << "  • Suma total: " << suma << "\n";
    std::cout << "  • Promedio: " << std::fixed << std::setprecision(2) << promedio << "\n";
    
    marcar(5);
}

void ejercicio05b_sumatoriaHastaN() {
    titulo("Ejercicio 06 (Unidad 1): Sumatoria 1 + 2 + ... + N");
    
    // ═══════════════════════════════════════════════════════════════════════
    // TEORÍA EXTENDIDA
    // ═══════════════════════════════════════════════════════════════════════
    teoria("Sumatoria Matemática con Bucle", 
        "Queremos calcular: S = 1 + 2 + 3 + ... + n\n"
        "    En vez de pedir los números al usuario, sumamos el propio contador 'i'.\n"
        "    Es la famosa fórmula de Gauss: S = n × (n+1) / 2");
    
    std::cout << Color::YELLOW << ">>> HISTORIA:" << Color::RESET << "\n";
    std::cout << "    Cuenta la leyenda que el matemático Gauss, siendo niño,\n";
    std::cout << "    descubrió que 1+2+...+100 = 100×101/2 = 5050\n";
    std::cout << "    ¡Nosotros lo haremos con un bucle!\n\n";

    std::cout << Color::CYAN << ">>> DIFERENCIA CON EL EJERCICIO ANTERIOR:" << Color::RESET << "\n";
    std::cout << "  Ejercicio 05: suma += x (x viene del usuario)\n";
    std::cout << "  Ejercicio 06: suma += i (i es el propio contador)\n\n";

    mostrarAlgoritmo(
        "int n;\n"
        "cin >> n;                  // Hasta qué número sumar\n"
        "\n"
        "long long s = 0;           // Acumulador\n"
        "\n"
        "for (int i = 1; i <= n; i++) {\n"
        "//           │       │\n"
        "//           │       └─ AHORA es '<=' (incluye al n)\n"
        "//           └─ AHORA empezamos en 1, no en 0\n"
        "\n"
        "    s = s + i;             // Sumamos el propio índice\n"
        "}\n"
        "\n"
        "cout << s;                 // Resultado"
    );

    explicacion({
        "int i = 1: Esta vez empezamos desde 1 porque queremos sumar 1 + 2 + 3...",
        "i <= n: Usamos '<=' (menor O IGUAL) para INCLUIR a n en la suma.",
        "s = s + i: No leemos nada. Sumamos directamente el valor del contador.",
        "Cuando i=1: s = 0+1 = 1",
        "Cuando i=2: s = 1+2 = 3",
        "Cuando i=3: s = 3+3 = 6, y así sucesivamente..."
    });
    
    std::cout << Color::CYAN << ">>> COMPARACIÓN DE LÍMITES:" << Color::RESET << "\n";
    std::cout << "  • i < 5  →  i toma: 0, 1, 2, 3, 4       (5 valores, sin incluir 5)\n";
    std::cout << "  • i <= 5 →  i toma: 0, 1, 2, 3, 4, 5    (6 valores, incluye 5)\n";
    std::cout << "  • i < 5 empezando en 1 → i toma: 1,2,3,4 (4 valores)\n";
    std::cout << "  • i <= 5 empezando en 1 → i toma: 1,2,3,4,5 (5 valores) ✓\n\n";

    subtitulo("AHORA VOS PROBÁ:");
    std::cout << Color::YELLOW << "  (Tip: probá n=5 y verificá que da 15 = 1+2+3+4+5)\n" << Color::RESET;
    
    int n = leerEntero("Ingresá n: ");
    
    // TRAZA VISUAL
    std::cout << "\n" << Color::YELLOW << ">>> TRAZA PASO A PASO:" << Color::RESET << "\n";
    std::cout << "  ╔═══════╦═══════════╦═══════════════════════════════╗\n";
    std::cout << "  ║ Vuelta║  Suma (s) ║ Operación                     ║\n";
    std::cout << "  ╠═══════╬═══════════╬═══════════════════════════════╣\n";
    std::cout << "  ║ inicio║     0     ║ s = 0 (inicialización)        ║\n";
    
    long long s = 0;
    std::string sumandos = "";
    for(int i = 1; i <= n; i++) {
        long long sAnterior = s;
        s += i;
        if (i > 1) sumandos += " + ";
        sumandos += std::to_string(i);
        
        if (i <= 10) {  // Solo mostramos las primeras 10 vueltas
            std::cout << "  ║  i=" << std::setw(2) << i << " ║   " << std::setw(5) << s << "   ║ s = " 
                      << std::setw(5) << sAnterior << " + " << std::setw(2) << i << " = " << std::setw(5) << s << "          ║\n";
        } else if (i == 11) {
            std::cout << "  ║  ...  ║    ...    ║ (continúa...)                 ║\n";
        }
    }
    std::cout << "  ╚═══════╩═══════════╩═══════════════════════════════╝\n";
    
    // Verificación con fórmula de Gauss
    long long formulaGauss = (long long)n * (n + 1) / 2;
    
    std::cout << "\n" << Color::CYAN << ">>> RESULTADO:" << Color::RESET << "\n";
    if (n <= 10) {
        std::cout << "  S = " << sumandos << "\n";
    } else {
        std::cout << "  S = 1 + 2 + 3 + ... + " << n << "\n";
    }
    std::cout << "  S = " << Color::GREEN << Color::BOLD << s << Color::RESET << "\n";
    
    std::cout << "\n" << Color::YELLOW << ">>> VERIFICACIÓN (Fórmula de Gauss):" << Color::RESET << "\n";
    std::cout << "  S = n × (n+1) / 2\n";
    std::cout << "  S = " << n << " × " << (n+1) << " / 2\n";
    std::cout << "  S = " << (n * (n+1)) << " / 2\n";
    std::cout << "  S = " << formulaGauss << " ✓\n";
    
    if (s == formulaGauss) {
        std::cout << Color::GREEN << "\n  ¡El bucle y la fórmula dan el mismo resultado! ✓" << Color::RESET << "\n";
    }
    
    marcar(6);
}

void ejercicio07_contarVocales() {
    titulo("Ejercicio 07 (Unidad 1): Contar Vocales en un Texto");
    
    // ═══════════════════════════════════════════════════════════════════════
    // TEORÍA EXTENDIDA
    // ═══════════════════════════════════════════════════════════════════════
    teoria("Strings, Bucle For-Each y Funciones de Caracteres", 
        "Un STRING es una cadena de caracteres (texto).\n"
        "    Podemos recorrer cada letra con un bucle FOR-EACH.\n"
        "    La función tolower() convierte mayúsculas a minúsculas.");
    
    std::cout << Color::YELLOW << ">>> ¿QUÉ ES UN STRING?" << Color::RESET << "\n";
    std::cout << "    Un string es como un collar de perlas, donde cada perla es una letra.\n";
    std::cout << "    \"Hola\" → 'H' - 'o' - 'l' - 'a' (4 caracteres)\n";
    std::cout << "    Cada posición tiene un índice: H[0], o[1], l[2], a[3]\n\n";

    std::cout << Color::CYAN << ">>> EL BUCLE FOR-EACH (for de rango):" << Color::RESET << "\n";
    std::cout << "    Es una forma moderna y segura de recorrer:\n";
    std::cout << "    for (char c : texto) { ... }\n";
    std::cout << "    //       │     │\n";
    std::cout << "    //       │     └─ La colección a recorrer\n";
    std::cout << "    //       └─ Variable que toma cada elemento\n";
    std::cout << "    Se lee: 'Por cada carácter c dentro de texto, hacer...'\n\n";

    mostrarAlgoritmo(
        "string texto;\n"
        "getline(cin, texto);        // Leer línea completa (con espacios)\n"
        "\n"
        "int contador = 0;\n"
        "\n"
        "for (char c : texto) {       // Por cada carácter en el texto\n"
        "\n"
        "    char minuscula = tolower(c);  // Convertir a minúscula\n"
        "    //                      │\n"
        "    //                      └─ 'A' se convierte en 'a'\n"
        "\n"
        "    if (minuscula == 'a' || minuscula == 'e' || ...) {\n"
        "    //              │                    │\n"
        "    //              │                    └─ OR lógico: si ALGUNA es verdad\n"
        "    //              └─ Comparamos con cada vocal\n"
        "\n"
        "        contador++;          // Es vocal, incrementar\n"
        "    }\n"
        "}"
    );

    explicacion({
        "getline(cin, texto): Lee una línea COMPLETA incluyendo espacios. cin >> solo lee hasta el espacio.",
        "for (char c : texto): 'c' toma automáticamente el valor de cada letra del string.",
        "tolower(c): Función que devuelve la versión minúscula del carácter. Necesita #include <cctype>.",
        "||: Operador OR lógico. La condición es verdadera si AL MENOS UNA comparación es verdadera.",
        "contador++: Incrementamos solo cuando encontramos una vocal.",
        "¿Por qué tolower? Para no tener que comparar 'a' Y 'A', 'e' Y 'E', etc."
    });
    
    std::cout << Color::CYAN << ">>> OPERADORES LÓGICOS:" << Color::RESET << "\n";
    std::cout << "  • &&  AND (Y): Ambas deben ser verdaderas\n";
    std::cout << "  • ||  OR  (O): Al menos una debe ser verdadera\n";
    std::cout << "  • !   NOT (NO): Invierte el valor\n\n";
    
    std::cout << Color::CYAN << ">>> FUNCIONES DE CARACTERES (cctype):" << Color::RESET << "\n";
    std::cout << "  • tolower(c): 'A' → 'a'\n";
    std::cout << "  • toupper(c): 'a' → 'A'\n";
    std::cout << "  • isalpha(c): ¿es letra?\n";
    std::cout << "  • isdigit(c): ¿es dígito (0-9)?\n";
    std::cout << "  • isspace(c): ¿es espacio/tab/enter?\n\n";

    subtitulo("AHORA VOS PROBÁ:");
    std::cout << Color::YELLOW << "  (Tip: probá \"Hola Mundo\" o \"AeIoU\")\n" << Color::RESET;
    
    std::string s = leerString("Ingresá un texto: ");
    
    if (s.empty()) {
        std::cout << Color::RED << "  El texto está vacío.\n" << Color::RESET;
        marcar(7);
        return;
    }
    
    // TRAZA DETALLADA
    std::cout << "\n" << Color::YELLOW << ">>> TRAZA CARÁCTER POR CARÁCTER:" << Color::RESET << "\n";
    std::cout << "  ┌───────┬──────────┬───────────┬──────────┬──────────────┐\n";
    std::cout << "  │ Pos   │ Original │ Minúscula │ ¿Vocal?  │ Contador     │\n";
    std::cout << "  ├───────┼──────────┼───────────┼──────────┼──────────────┤\n";
    
    int cant = 0;
    for(size_t i = 0; i < s.length() && i < 15; i++) {  // Mostrar máximo 15 chars
        char ch = s[i];
        char c = tolower((unsigned char)ch);
        bool esVocal = (c=='a'||c=='e'||c=='i'||c=='o'||c=='u');
        if (esVocal) cant++;
        
        std::string charDisplay = (ch == ' ') ? "' '" : std::string("'") + ch + "'";
        std::string minDisplay = (c == ' ') ? "' '" : std::string("'") + c + "'";
        
        std::cout << "  │  [" << std::setw(2) << i << "] │    " << std::setw(3) << charDisplay << "   │     " 
                  << std::setw(3) << minDisplay << "   │    " << (esVocal ? "SÍ" : "NO") << "    │      " 
                  << std::setw(2) << cant << "      │\n";
    }
    
    if (s.length() > 15) {
        std::cout << "  │  ...  │   ...    │    ...    │   ...    │     ...      │\n";
        // Contar el resto
        for(size_t i = 15; i < s.length(); i++) {
            char c = tolower((unsigned char)s[i]);
            if(c=='a'||c=='e'||c=='i'||c=='o'||c=='u') cant++;
        }
    }
    std::cout << "  └───────┴──────────┴───────────┴──────────┴──────────────┘\n";
    
    std::cout << "\n" << Color::CYAN << ">>> RESULTADO:" << Color::RESET << "\n";
    std::cout << "  Texto analizado: \"" << s << "\"\n";
    std::cout << "  Longitud: " << s.length() << " caracteres\n";
    std::cout << "  Vocales encontradas: " << Color::GREEN << Color::BOLD << cant << Color::RESET << "\n";
    
    // Mostrar cuáles son las vocales encontradas
    std::cout << "\n" << Color::YELLOW << ">>> DESGLOSE DE VOCALES:" << Color::RESET << "\n";
    int cntA=0, cntE=0, cntI=0, cntO=0, cntU=0;
    for(char ch : s) {
        char c = tolower((unsigned char)ch);
        if(c=='a') cntA++;
        else if(c=='e') cntE++;
        else if(c=='i') cntI++;
        else if(c=='o') cntO++;
        else if(c=='u') cntU++;
    }
    std::cout << "  • A/a: " << cntA << "\n";
    std::cout << "  • E/e: " << cntE << "\n";
    std::cout << "  • I/i: " << cntI << "\n";
    std::cout << "  • O/o: " << cntO << "\n";
    std::cout << "  • U/u: " << cntU << "\n";
    std::cout << "  ─────────\n";
    std::cout << "  Total: " << (cntA+cntE+cntI+cntO+cntU) << "\n";
    
    marcar(7);
}
