#include "unit6.h"
#include "utils.h"
#include "progress.h"
#include <vector>
#include <iomanip>

// ═══════════════════════════════════════════════════════════════════════════
// ESTRUCTURAS DE DATOS - LISTA ENLAZADA
// ═══════════════════════════════════════════════════════════════════════════
struct Nodo {
    int valor;
    Nodo* sig = nullptr;  // Puntero al siguiente nodo
};

static void pushFront(Nodo*& head, int valor) {
    Nodo* nuevo = new Nodo{valor, head};
    head = nuevo;
}

static void liberarLista(Nodo*& head) {
    while (head) {
        Nodo* tmp = head;
        head = head->sig;
        delete tmp;
    }
}

void ejercicio16_lista_enlazada_basica() {
    titulo("Ejercicio 17 (Unidad 6): Lista Enlazada Simple");
    
    // ═══════════════════════════════════════════════════════════════════════
    // TEORÍA EXTENDIDA
    // ═══════════════════════════════════════════════════════════════════════
    teoria("Listas Enlazadas - Memoria Dinámica", 
        "Una LISTA ENLAZADA es una secuencia de NODOS conectados por PUNTEROS.\n"
        "    A diferencia de un vector, los nodos NO están contiguos en memoria.\n"
        "    Cada nodo 'sabe' dónde está el siguiente gracias a un puntero.");
    
    std::cout << Color::YELLOW << ">>> ANALOGÍA:" << Color::RESET << "\n";
    std::cout << "    Pensá en un tren de vagones:\n";
    std::cout << "    • Cada vagón (nodo) tiene pasajeros (datos) y un enganche (puntero)\n";
    std::cout << "    • El enganche conecta con el siguiente vagón\n";
    std::cout << "    • El último vagón no tiene enganche (nullptr)\n\n";

    std::cout << Color::CYAN << ">>> VECTOR vs LISTA ENLAZADA:" << Color::RESET << "\n";
    std::cout << "    VECTOR:       [10][20][30][40]  (contiguos en memoria)\n";
    std::cout << "                   0   1   2   3    (acceso directo por índice)\n";
    std::cout << "    \n";
    std::cout << "    LISTA:        [10]→[20]→[30]→[40]→nullptr\n";
    std::cout << "                   │     │     │     │\n";
    std::cout << "                  dato  dato  dato  dato\n";
    std::cout << "                  (hay que recorrer para llegar a uno)\n\n";

    std::cout << Color::CYAN << ">>> ¿QUÉ ES UN PUNTERO?" << Color::RESET << "\n";
    std::cout << "    Un puntero es una variable que guarda una DIRECCIÓN de memoria.\n";
    std::cout << "    int* p = &x;  // p 'apunta' a donde está x en memoria\n";
    std::cout << "    *p = 5;       // Cambiar el valor EN esa dirección\n\n";

    mostrarAlgoritmo(
        "// ═══════════════════════════════════════════════════════════\n"
        "// DEFINICIÓN DEL NODO\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "struct Nodo {\n"
        "    int valor;         // El dato que guarda este nodo\n"
        "    Nodo* siguiente;   // Puntero al próximo nodo\n"
        "//        │\n"
        "//        └─ Es un puntero a OTRO Nodo (referencia circular)\n"
        "};\n"
        "\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "// INSERTAR AL PRINCIPIO (más fácil)\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "void insertarAlPrincipio(Nodo*& cabeza, int valor) {\n"
        "//                         │\n"
        "//                         └─ Nodo*& : referencia a puntero (para modificarlo)\n"
        "\n"
        "    Nodo* nuevo = new Nodo();  // 1. Pedir memoria para un nuevo nodo\n"
        "    //             │\n"
        "    //             └─ 'new' reserva memoria en el HEAP\n"
        "\n"
        "    nuevo->valor = valor;       // 2. Guardar el dato\n"
        "    //    │\n"
        "    //    └─ '->' accede a campos a través de un puntero\n"
        "\n"
        "    nuevo->siguiente = cabeza;  // 3. El nuevo apunta al antiguo primero\n"
        "\n"
        "    cabeza = nuevo;             // 4. Ahora la cabeza es el nuevo nodo\n"
        "}"
    );

    explicacion({
        "struct Nodo: Define la estructura de cada 'eslabón' de la cadena.",
        "Nodo* siguiente: Un puntero que guarda la dirección del próximo nodo.",
        "nullptr: Significa 'apunta a nada'. Marca el final de la lista.",
        "new Nodo(): Pide memoria al sistema operativo para un nuevo nodo.",
        "->: Operador flecha. Accede a campos de un objeto a través de un puntero.",
        "Nodo*& cabeza: Referencia a un puntero. Permite modificar el puntero original.",
        "delete: Libera la memoria cuando ya no necesitamos el nodo."
    });
    
    std::cout << Color::CYAN << ">>> OPERADORES IMPORTANTES:" << Color::RESET << "\n";
    std::cout << "  • *   Desreferencia: obtener el valor al que apunta un puntero\n";
    std::cout << "  • &   Dirección: obtener la dirección de memoria de una variable\n";
    std::cout << "  • ->  Flecha: acceder a un campo a través de un puntero\n";
    std::cout << "  • .   Punto: acceder a un campo directamente\n\n";

    std::cout << Color::RED << ">>> ¡IMPORTANTE! LIBERAR MEMORIA:" << Color::RESET << "\n";
    std::cout << "    Toda memoria pedida con 'new' DEBE liberarse con 'delete'.\n";
    std::cout << "    Si no, se produce una FUGA DE MEMORIA (memory leak).\n\n";

    subtitulo("AHORA VOS PROBÁ:");
    std::cout << Color::YELLOW << "  (Tip: ingresá 3 valores y observá cómo quedan en orden inverso)\n" << Color::RESET;
    
    int n = leerEntero("Cantidad de elementos: ");
    if (n < 1) n = 1;
    
    std::vector<int> valores;
    for (int i = 0; i < n; i++) {
        valores.push_back(leerEntero("Valor #" + std::to_string(i+1) + ": "));
    }
    
    // Crear la lista mostrando cada paso
    std::cout << "\n" << Color::YELLOW << ">>> TRAZA - Construyendo la lista:" << Color::RESET << "\n";
    
    Nodo* head = nullptr;
    std::cout << "  Estado inicial: cabeza → nullptr (lista vacía)\n\n";
    
    for (int i = 0; i < n; i++) {
        int x = valores[i];
        std::cout << "  Insertando " << x << " al principio:\n";
        std::cout << "    1. new Nodo() → Reservar memoria para nodo con valor " << x << "\n";
        std::cout << "    2. nuevo->siguiente = cabeza → ";
        if (head == nullptr) {
            std::cout << "El nuevo apunta a nullptr\n";
        } else {
            std::cout << "El nuevo apunta al nodo " << head->valor << "\n";
        }
        
        pushFront(head, x);
        
        std::cout << "    3. cabeza = nuevo → La cabeza ahora es el nodo " << x << "\n";
        
        // Mostrar estado actual
        std::cout << "    Estado: cabeza → ";
        Nodo* it = head;
        while (it) {
            std::cout << "[" << it->valor << "]";
            if (it->sig) std::cout << " → ";
            it = it->sig;
        }
        std::cout << " → nullptr\n\n";
    }
    
    // Mostrar la lista final con visualización
    std::cout << Color::CYAN << ">>> LISTA FINAL:" << Color::RESET << "\n";
    std::cout << "  ┌───────────────────────────────────────────┐\n";
    std::cout << "  │ CABEZA                                    │\n";
    std::cout << "  │   │                                       │\n";
    std::cout << "  │   ▼                                       │\n";
    
    Nodo* it = head;
    while (it) {
        std::cout << "  │ ┌─────┬─────┐                             │\n";
        std::cout << "  │ │ " << std::setw(3) << it->valor << " │  ──┼──";
        if (it->sig) {
            std::cout << "►  (siguiente nodo)\n";
        } else {
            std::cout << "► nullptr (fin)\n";
        }
        std::cout << "  │ └─────┴─────┘                             │\n";
        if (it->sig) {
            std::cout << "  │       │                                   │\n";
            std::cout << "  │       ▼                                   │\n";
        }
        it = it->sig;
    }
    std::cout << "  └───────────────────────────────────────────┘\n";
    
    std::cout << "\n" << Color::YELLOW << ">>> OBSERVACIÓN IMPORTANTE:" << Color::RESET << "\n";
    std::cout << "  ¡Los elementos quedaron en ORDEN INVERSO!\n";
    std::cout << "  Esto es porque insertamos al PRINCIPIO cada vez.\n";
    std::cout << "  Si queremos mantener el orden, hay que insertar al FINAL.\n";
    
    // Liberar memoria
    liberarLista(head);
    std::cout << "\n  (Memoria liberada correctamente con delete)\n";
    
    ProgressManager pm; pm.marcarCompletado(17);
}

// ═══════════════════════════════════════════════════════════════════════════
// ESTRUCTURAS DE DATOS - PILA (STACK)
// ═══════════════════════════════════════════════════════════════════════════
struct NodoInt {
    int valor;
    NodoInt* sig = nullptr;
};
struct Pila {
    NodoInt* top = nullptr;
};
static void pilaPush(Pila& p, int v) {
    p.top = new NodoInt{v, p.top};
}
static bool pilaPop(Pila& p, int& out) {
    if (!p.top) return false;
    NodoInt* tmp = p.top;
    out = tmp->valor;
    p.top = tmp->sig;
    delete tmp;
    return true;
}
static void pilaLiberar(Pila& p) {
    int d; while(pilaPop(p,d));
}

void ejercicio24_pila_balanceo_parentesis() {
    titulo("Ejercicio 25 (Unidad 6): Pila (Stack) - Balanceo de Paréntesis");
    
    // ═══════════════════════════════════════════════════════════════════════
    // TEORÍA EXTENDIDA
    // ═══════════════════════════════════════════════════════════════════════
    teoria("Pila (Stack) - LIFO", 
        "Una PILA es una estructura LIFO: Last In, First Out.\n"
        "    El ÚLTIMO elemento que entra es el PRIMERO que sale.\n"
        "    Como una pila de platos: ponés arriba y sacás de arriba.");
    
    std::cout << Color::YELLOW << ">>> ANALOGÍA:" << Color::RESET << "\n";
    std::cout << "    Imaginá una pila de libros sobre una mesa:\n";
    std::cout << "    • Solo podés poner un libro ARRIBA (push)\n";
    std::cout << "    • Solo podés sacar el de ARRIBA (pop)\n";
    std::cout << "    • No podés sacar uno del medio sin sacar los de arriba\n\n";

    std::cout << Color::CYAN << ">>> OPERACIONES DE LA PILA:" << Color::RESET << "\n";
    std::cout << "    PUSH: Agregar un elemento arriba (apilar)\n";
    std::cout << "    POP:  Sacar el elemento de arriba (desapilar)\n";
    std::cout << "    TOP:  Ver el elemento de arriba sin sacarlo\n";
    std::cout << "    EMPTY: ¿Está vacía?\n\n";

    std::cout << Color::CYAN << ">>> EJEMPLO VISUAL:" << Color::RESET << "\n";
    std::cout << "    push(A)     push(B)     push(C)     pop()       pop()\n";
    std::cout << "                            ┌───┐\n";
    std::cout << "                ┌───┐       │ C │       ┌───┐\n";
    std::cout << "    ┌───┐       │ B │       ├───┤       │ B │       ┌───┐\n";
    std::cout << "    │ A │       ├───┤       │ B │       ├───┤       │ A │\n";
    std::cout << "    └───┘       │ A │       ├───┤       │ A │       └───┘\n";
    std::cout << "                └───┘       │ A │       └───┘\n";
    std::cout << "                            └───┘\n\n";

    std::cout << Color::CYAN << ">>> APLICACIÓN: BALANCEO DE PARÉNTESIS" << Color::RESET << "\n";
    std::cout << "    Una expresión está BALANCEADA si:\n";
    std::cout << "    • Cada '(' tiene su ')' correspondiente\n";
    std::cout << "    • Cada '[' tiene su ']' correspondiente\n";
    std::cout << "    • Cada '{' tiene su '}' correspondiente\n";
    std::cout << "    • Se cierran en el orden correcto\n\n";
    std::cout << "    ✓ ((a+b)*c)     ✓ {[()]}     ✓ ([{}])\n";
    std::cout << "    ✗ ((a+b)        ✗ {[(})]     ✗ (])\n\n";

    mostrarAlgoritmo(
        "bool estaBalanceado(string expresion) {\n"
        "    Pila pila;\n"
        "\n"
        "    for (char c : expresion) {\n"
        "\n"
        "        if (c == '(' || c == '[' || c == '{') {\n"
        "            pila.push(c);       // Si es apertura, apilar\n"
        "        }\n"
        "\n"
        "        else if (c == ')' || c == ']' || c == '}') {\n"
        "            if (pila.vacia()) return false;  // Cierre sin apertura\n"
        "\n"
        "            char tope = pila.pop();  // Sacar el último que abrió\n"
        "\n"
        "            // Verificar que coincidan\n"
        "            if (c == ')' && tope != '(') return false;\n"
        "            if (c == ']' && tope != '[') return false;\n"
        "            if (c == '}' && tope != '{') return false;\n"
        "        }\n"
        "    }\n"
        "\n"
        "    return pila.vacia();  // Debe quedar vacía\n"
        "}"
    );

    explicacion({
        "Recorremos cada carácter de la expresión.",
        "Si es apertura ('(', '[', '{'): Lo apilamos. 'Recordamos' que abrimos esto.",
        "Si es cierre (')', ']', '}'): Desapilamos y verificamos que coincida.",
        "Si la pila está vacía al querer cerrar: Error, hay cierre sin apertura.",
        "Si no coincide el tipo: Error, ej: abrió '(' pero cierra ']'.",
        "Al final, la pila debe estar vacía (todo lo que abrió se cerró)."
    });
    
    std::cout << Color::CYAN << ">>> ¿POR QUÉ FUNCIONA CON UNA PILA?" << Color::RESET << "\n";
    std::cout << "    El último paréntesis que abriste debe ser el primero que cierres.\n";
    std::cout << "    Eso es exactamente lo que hace una pila: LIFO.\n\n";

    subtitulo("AHORA VOS PROBÁ:");
    std::cout << Color::YELLOW << "  (Tip: probá \"((a+b)*c)\" o \"([)]\" para ver la diferencia)\n" << Color::RESET;
    
    std::string s = leerString("Expresión (ej: {[a*(b+c)]} ): ");
    
    if (s.empty()) {
        std::cout << Color::GREEN << "  Expresión vacía → Balanceada (trivialmente)\n" << Color::RESET;
        ProgressManager pm; pm.marcarCompletado(25);
        return;
    }
    
    // TRAZA DETALLADA
    std::cout << "\n" << Color::YELLOW << ">>> TRAZA DEL ALGORITMO:" << Color::RESET << "\n";
    std::cout << "  ┌────────┬────────────┬───────────────────────────────────┐\n";
    std::cout << "  │ Carác. │   Pila     │ Acción                            │\n";
    std::cout << "  ├────────┼────────────┼───────────────────────────────────┤\n";
    std::cout << "  │ inicio │   (vacía)  │                                   │\n";
    
    Pila p;
    bool ok = true;
    std::string pilaStr = "";
    
    for (size_t i = 0; i < s.length() && ok; i++) {
        char c = s[i];
        
        if (c == '(' || c == '[' || c == '{') {
            pilaPush(p, c);
            pilaStr += c;
            std::cout << "  │   '" << c << "'   │ " << std::setw(10) << std::left << pilaStr << std::right 
                      << " │ Apertura → push('" << c << "')              │\n";
        }
        else if (c == ')' || c == ']' || c == '}') {
            int top;
            if (!pilaPop(p, top)) { 
                std::cout << "  │   '" << c << "'   │   (vacía)  │ " << Color::RED << "ERROR: cierre sin apertura" << Color::RESET << "        │\n";
                ok = false; 
                break; 
            }
            
            char esperado = (c == ')') ? '(' : (c == ']') ? '[' : '{';
            pilaStr = pilaStr.empty() ? "" : pilaStr.substr(0, pilaStr.length()-1);
            
            if ((c==')' && top!='(') || (c==']' && top!='[') || (c=='}' && top!='{')) { 
                std::cout << "  │   '" << c << "'   │ " << std::setw(10) << std::left << pilaStr << std::right 
                          << " │ " << Color::RED << "ERROR: esperaba '" << esperado << "' encontró '" << (char)top << "'" << Color::RESET << " │\n";
                ok = false; 
                break; 
            }
            
            std::cout << "  │   '" << c << "'   │ " << std::setw(10) << std::left << (pilaStr.empty() ? "(vacía)" : pilaStr) << std::right 
                      << " │ Cierre → pop() = '" << (char)top << "' ✓ coincide    │\n";
        }
        else {
            // Otros caracteres (letras, números, operadores)
            std::cout << "  │   '" << c << "'   │ " << std::setw(10) << std::left << (pilaStr.empty() ? "(vacía)" : pilaStr) << std::right 
                      << " │ (ignorado, no es paréntesis)      │\n";
        }
    }
    
    if (ok && p.top) {
        std::cout << "  │  fin   │ " << std::setw(10) << std::left << pilaStr << std::right 
                  << " │ " << Color::RED << "ERROR: quedaron sin cerrar" << Color::RESET << "        │\n";
        ok = false;
    }
    
    std::cout << "  └────────┴────────────┴───────────────────────────────────┘\n";
    
    pilaLiberar(p);
    
    std::cout << "\n" << Color::CYAN << ">>> RESULTADO:" << Color::RESET << "\n";
    std::cout << "  Expresión: \"" << s << "\"\n";
    std::cout << "  Estado: " << (ok ? Color::GREEN + "BALANCEADA ✓" : Color::RED + "NO BALANCEADA ✗") << Color::RESET << "\n";
    
    ProgressManager pm; pm.marcarCompletado(25);
}

// ═══════════════════════════════════════════════════════════════════════════
// ESTRUCTURAS DE DATOS - COLA (QUEUE)
// ═══════════════════════════════════════════════════════════════════════════
struct Cola {
    NodoInt* frente = nullptr;  // Donde salen los elementos
    NodoInt* fondo = nullptr;   // Donde entran los elementos
};
static void colaEnqueue(Cola& c, int v) {
    NodoInt* n = new NodoInt{v, nullptr};
    if (c.fondo) c.fondo->sig = n;
    else c.frente = n;
    c.fondo = n;
}
static bool colaDequeue(Cola& c, int& out) {
    if (!c.frente) return false;
    NodoInt* tmp = c.frente;
    out = tmp->valor;
    c.frente = tmp->sig;
    if(!c.frente) c.fondo = nullptr;
    delete tmp;
    return true;
}
static void colaLiberar(Cola& c) { int d; while(colaDequeue(c,d)); }

void ejercicio25_cola_simulacion_turnos() {
    titulo("Ejercicio 26 (Unidad 6): Cola (Queue) - Simulación de Turnos");
    
    // ═══════════════════════════════════════════════════════════════════════
    // TEORÍA EXTENDIDA
    // ═══════════════════════════════════════════════════════════════════════
    teoria("Cola (Queue) - FIFO", 
        "Una COLA es una estructura FIFO: First In, First Out.\n"
        "    El PRIMER elemento que entra es el PRIMERO que sale.\n"
        "    Como una fila de supermercado: el primero en llegar es el primero en ser atendido.");
    
    std::cout << Color::YELLOW << ">>> ANALOGÍA:" << Color::RESET << "\n";
    std::cout << "    Pensá en la fila del banco:\n";
    std::cout << "    • La gente entra por el FONDO de la fila (enqueue)\n";
    std::cout << "    • La gente es atendida desde el FRENTE (dequeue)\n";
    std::cout << "    • El que llegó primero, se va primero\n\n";

    std::cout << Color::CYAN << ">>> OPERACIONES DE LA COLA:" << Color::RESET << "\n";
    std::cout << "    ENQUEUE: Agregar un elemento al fondo (encolar)\n";
    std::cout << "    DEQUEUE: Sacar el elemento del frente (desencolar)\n";
    std::cout << "    FRONT:   Ver el elemento del frente sin sacarlo\n";
    std::cout << "    EMPTY:   ¿Está vacía?\n\n";

    std::cout << Color::CYAN << ">>> EJEMPLO VISUAL:" << Color::RESET << "\n";
    std::cout << "    enqueue(A)   enqueue(B)   enqueue(C)   dequeue()    dequeue()\n";
    std::cout << "    \n";
    std::cout << "    FRENTE→[A]   [A]←→[B]     [A]←→[B]←→[C]  [B]←→[C]     [C]\n";
    std::cout << "         ←FONDO      ←FONDO          ←FONDO     ←FONDO   ←FONDO\n";
    std::cout << "                                              (sale A)   (sale B)\n\n";

    std::cout << Color::CYAN << ">>> PILA vs COLA:" << Color::RESET << "\n";
    std::cout << "    PILA (LIFO):  │▼ entra │▲ sale │  (como platos apilados)\n";
    std::cout << "    COLA (FIFO):  │→ entra │→ sale │  (como fila de personas)\n\n";

    mostrarAlgoritmo(
        "struct Cola {\n"
        "    Nodo* frente;   // Por donde SALEN (se atiende)\n"
        "    Nodo* fondo;    // Por donde ENTRAN (llegan)\n"
        "};\n"
        "\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "// ENCOLAR (agregar al fondo)\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "void enqueue(Cola& c, int valor) {\n"
        "    Nodo* nuevo = new Nodo(valor);\n"
        "\n"
        "    if (c.fondo != nullptr) {\n"
        "        c.fondo->siguiente = nuevo;  // El último apunta al nuevo\n"
        "    } else {\n"
        "        c.frente = nuevo;            // Cola vacía: nuevo es el frente\n"
        "    }\n"
        "\n"
        "    c.fondo = nuevo;  // El nuevo es ahora el fondo\n"
        "}\n"
        "\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "// DESENCOLAR (sacar del frente)\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "int dequeue(Cola& c) {\n"
        "    Nodo* tmp = c.frente;           // Guardar referencia al primero\n"
        "    int valor = tmp->valor;          // Guardar su valor\n"
        "    c.frente = c.frente->siguiente;  // Avanzar el frente\n"
        "\n"
        "    if (c.frente == nullptr) {       // Si la cola quedó vacía\n"
        "        c.fondo = nullptr;           // Actualizar el fondo también\n"
        "    }\n"
        "\n"
        "    delete tmp;                      // Liberar memoria\n"
        "    return valor;\n"
        "}"
    );

    explicacion({
        "La cola tiene DOS punteros: frente (donde salen) y fondo (donde entran).",
        "enqueue: Crea un nuevo nodo y lo conecta al fondo de la cola.",
        "dequeue: Saca el nodo del frente, avanza el puntero frente al siguiente.",
        "Si la cola queda vacía, ambos punteros deben ser nullptr.",
        "La complejidad de ambas operaciones es O(1) - tiempo constante."
    });
    
    std::cout << Color::CYAN << ">>> APLICACIONES DE COLAS:" << Color::RESET << "\n";
    std::cout << "  • Sistemas de turnos (banco, hospital, etc.)\n";
    std::cout << "  • Cola de impresión (documentos esperando)\n";
    std::cout << "  • BFS en grafos (recorrido por niveles)\n";
    std::cout << "  • Buffers de datos (reproducción de video)\n\n";

    subtitulo("SIMULACIÓN: Sistema de turnos");
    std::cout << Color::YELLOW << "  (Los turnos serán atendidos en el orden que llegaron)\n" << Color::RESET;
    
    int n = leerEntero("Cantidad de turnos a generar: ");
    if (n < 1) n = 1;
    
    Cola c;
    
    // FASE 1: LLEGADA DE TURNOS
    std::cout << "\n" << Color::YELLOW << ">>> FASE 1: Llegada de turnos (ENQUEUE)" << Color::RESET << "\n";
    std::cout << "  ┌─────────┬─────────────────────────────────────────────┐\n";
    std::cout << "  │  Turno  │  Estado de la cola                         │\n";
    std::cout << "  ├─────────┼─────────────────────────────────────────────┤\n";
    
    for(int i = 0; i < n; i++) {
        int turno = leerEntero("  Número de turno #" + std::to_string(i+1) + ": ");
        colaEnqueue(c, turno);
        
        // Mostrar estado de la cola
        std::cout << "  │   " << std::setw(3) << turno << "   │  FRENTE → ";
        NodoInt* it = c.frente;
        int count = 0;
        while (it && count < 8) {
            std::cout << "[" << it->valor << "]";
            if (it->sig) std::cout << " → ";
            it = it->sig;
            count++;
        }
        if (it) std::cout << "...";
        std::cout << " ← FONDO";
        std::cout << std::setw(20 - count*5) << "" << "│\n";
    }
    std::cout << "  └─────────┴─────────────────────────────────────────────┘\n";
    
    // FASE 2: ATENCIÓN DE TURNOS
    std::cout << "\n" << Color::YELLOW << ">>> FASE 2: Atención de turnos (DEQUEUE)" << Color::RESET << "\n";
    std::cout << "  ┌───────────────────────────────────────────────────────┐\n";
    std::cout << "  │  Procesando turnos en orden de llegada (FIFO)...     │\n";
    std::cout << "  ├───────────────────────────────────────────────────────┤\n";
    
    int orden = 1;
    int x;
    while(colaDequeue(c, x)) {
        std::cout << "  │  " << orden++ << "° atendido: Turno " << Color::GREEN << std::setw(3) << x << Color::RESET;
        
        // Mostrar cola restante
        std::cout << "  │  Cola restante: ";
        if (c.frente == nullptr) {
            std::cout << "(vacía)           │\n";
        } else {
            NodoInt* it = c.frente;
            int count = 0;
            while (it && count < 5) {
                std::cout << it->valor;
                if (it->sig) std::cout << ",";
                it = it->sig;
                count++;
            }
            if (it) std::cout << "...";
            std::cout << std::setw(18 - count*2) << "" << "│\n";
        }
    }
    std::cout << "  ├───────────────────────────────────────────────────────┤\n";
    std::cout << "  │  ✓ Todos los turnos fueron atendidos                 │\n";
    std::cout << "  └───────────────────────────────────────────────────────┘\n";
    
    std::cout << "\n" << Color::CYAN << ">>> OBSERVACIÓN:" << Color::RESET << "\n";
    std::cout << "  Los turnos fueron atendidos en el MISMO ORDEN en que llegaron.\n";
    std::cout << "  Esto es exactamente el comportamiento FIFO de una cola.\n";
    
    colaLiberar(c);
    ProgressManager pm; pm.marcarCompletado(26);
}
