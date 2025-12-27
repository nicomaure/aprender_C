#include "unit7.h"
#include "utils.h"
#include "progress.h"
#include <vector>
#include <queue>
#include <iomanip>

// ═══════════════════════════════════════════════════════════════════════════
// ESTRUCTURAS DE DATOS - ÁRBOL BINARIO DE BÚSQUEDA (ABB)
// ═══════════════════════════════════════════════════════════════════════════
struct NodoABB {
    int clave;
    NodoABB *izq=nullptr, *der=nullptr;
};

static void abbInsertar(NodoABB*& r, int x, bool conTraza = false, int nivel = 0) {
    std::string indent(nivel * 4, ' ');
    
    if(!r) {
        r = new NodoABB{x};
        if (conTraza) {
            std::cout << indent << "  → Encontré lugar vacío, creo nodo con " << x << "\n";
        }
    }
    else if(x < r->clave) {
        if (conTraza) {
            std::cout << indent << "  " << x << " < " << r->clave << " → voy a la IZQUIERDA\n";
        }
        abbInsertar(r->izq, x, conTraza, nivel + 1);
    }
    else if(x > r->clave) {
        if (conTraza) {
            std::cout << indent << "  " << x << " > " << r->clave << " → voy a la DERECHA\n";
        }
        abbInsertar(r->der, x, conTraza, nivel + 1);
    }
    else if (conTraza) {
        std::cout << indent << "  " << x << " = " << r->clave << " → ya existe, no inserto (duplicado)\n";
    }
}

static void abbInorden(NodoABB* r, bool conTraza = false, int nivel = 0) {
    if(!r) return;
    
    abbInorden(r->izq, conTraza, nivel + 1);
    
    if (conTraza) {
        std::cout << "  [nivel " << nivel << "] Visito: " << r->clave << "\n";
    } else {
        std::cout << r->clave << " ";
    }
    
    abbInorden(r->der, conTraza, nivel + 1);
}

static void abbLiberar(NodoABB*& r) {
    if(!r) return;
    abbLiberar(r->izq);
    abbLiberar(r->der);
    delete r; r=nullptr;
}

// Función auxiliar para dibujar el árbol
static void dibujarArbol(NodoABB* r, std::string prefijo = "", bool esIzq = true) {
    if (!r) return;
    
    std::cout << prefijo;
    std::cout << (esIzq ? "├── " : "└── ");
    std::cout << Color::GREEN << r->clave << Color::RESET << "\n";
    
    if (r->izq || r->der) {
        if (r->izq) dibujarArbol(r->izq, prefijo + (esIzq ? "│   " : "    "), true);
        else std::cout << prefijo + (esIzq ? "│   " : "    ") + "├── " << Color::YELLOW << "null" << Color::RESET << "\n";
        
        if (r->der) dibujarArbol(r->der, prefijo + (esIzq ? "│   " : "    "), false);
        else std::cout << prefijo + (esIzq ? "│   " : "    ") + "└── " << Color::YELLOW << "null" << Color::RESET << "\n";
    }
}

void ejercicio18_arbol_abb_recorridos() {
    titulo("Ejercicio 19 (Unidad 7): Árbol Binario de Búsqueda (ABB)");
    
    // ═══════════════════════════════════════════════════════════════════════
    // TEORÍA EXTENDIDA
    // ═══════════════════════════════════════════════════════════════════════
    teoria("Árbol Binario de Búsqueda (ABB)", 
        "Una estructura de datos jerárquica donde cada nodo tiene máximo 2 hijos.\n"
        "    PROPIEDAD FUNDAMENTAL: Izquierda < Raíz < Derecha.\n"
        "    Esto permite búsquedas muy eficientes: O(log n) en promedio.");
    
    std::cout << Color::YELLOW << ">>> ANALOGÍA:" << Color::RESET << "\n";
    std::cout << "    Pensá en un árbol genealógico al revés:\n";
    std::cout << "    • La raíz está arriba (el ancestro común)\n";
    std::cout << "    • Cada nodo puede tener hasta 2 hijos\n";
    std::cout << "    • Las hojas están abajo (nodos sin hijos)\n\n";

    std::cout << Color::CYAN << ">>> TERMINOLOGÍA:" << Color::RESET << "\n";
    std::cout << "    • Raíz: El nodo superior (no tiene padre)\n";
    std::cout << "    • Hoja: Nodo sin hijos\n";
    std::cout << "    • Nivel: Distancia desde la raíz\n";
    std::cout << "    • Subárbol: Un nodo y todos sus descendientes\n\n";

    std::cout << Color::CYAN << ">>> PROPIEDAD DEL ABB:" << Color::RESET << "\n";
    std::cout << "    Para CADA nodo:\n";
    std::cout << "    • Todos los valores en el subárbol IZQUIERDO son MENORES\n";
    std::cout << "    • Todos los valores en el subárbol DERECHO son MAYORES\n\n";

    std::cout << Color::CYAN << ">>> EJEMPLO VISUAL:" << Color::RESET << "\n";
    std::cout << "            50           ← Raíz\n";
    std::cout << "           /  \\\n";
    std::cout << "         30    70        ← 30<50, 70>50 ✓\n";
    std::cout << "        /  \\     \\\n";
    std::cout << "       20   40    80     ← 20<30, 40>30, 80>70 ✓\n\n";

    std::cout << Color::CYAN << ">>> RECORRIDOS:" << Color::RESET << "\n";
    std::cout << "    INORDEN (I-R-D):  Izquierda → Raíz → Derecha → DA ORDENADO\n";
    std::cout << "    PREORDEN (R-I-D): Raíz → Izquierda → Derecha\n";
    std::cout << "    POSTORDEN (I-D-R): Izquierda → Derecha → Raíz\n\n";

    mostrarAlgoritmo(
        "// ═══════════════════════════════════════════════════════════\n"
        "// ESTRUCTURA DEL NODO\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "struct NodoABB {\n"
        "    int clave;           // El valor almacenado\n"
        "    NodoABB* izquierdo;  // Puntero al hijo izquierdo (menores)\n"
        "    NodoABB* derecho;    // Puntero al hijo derecho (mayores)\n"
        "};\n"
        "\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "// INSERCIÓN RECURSIVA\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "void insertar(NodoABB*& raiz, int valor) {\n"
        "    //             │\n"
        "    //             └─ Referencia a puntero (para modificar el árbol)\n"
        "\n"
        "    // CASO BASE: Encontramos un lugar vacío\n"
        "    if (raiz == nullptr) {\n"
        "        raiz = new NodoABB{valor, nullptr, nullptr};\n"
        "        return;\n"
        "    }\n"
        "\n"
        "    // CASO RECURSIVO: Decidir si vamos a izquierda o derecha\n"
        "    if (valor < raiz->clave) {\n"
        "        insertar(raiz->izquierdo, valor);  // Buscar en subárbol izquierdo\n"
        "    }\n"
        "    else if (valor > raiz->clave) {\n"
        "        insertar(raiz->derecho, valor);    // Buscar en subárbol derecho\n"
        "    }\n"
        "    // Si valor == raiz->clave, es duplicado (no insertamos)\n"
        "}\n"
        "\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "// RECORRIDO INORDEN (produce salida ordenada)\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "void inorden(NodoABB* raiz) {\n"
        "    if (raiz == nullptr) return;  // Caso base: árbol vacío\n"
        "\n"
        "    inorden(raiz->izquierdo);     // 1. Recorrer subárbol izquierdo\n"
        "    cout << raiz->clave << \" \";   // 2. Visitar raíz\n"
        "    inorden(raiz->derecho);       // 3. Recorrer subárbol derecho\n"
        "}"
    );

    explicacion({
        "NodoABB*& raiz: Referencia a puntero, permite modificar el árbol desde la función.",
        "Caso base (nullptr): Cuando llegamos a un lugar vacío, ahí creamos el nuevo nodo.",
        "Caso recursivo: Comparamos con la raíz y decidimos si ir a izquierda o derecha.",
        "Inorden (I-R-D): Procesa primero todo lo de izquierda, luego la raíz, luego derecha.",
        "¡MAGIA! El recorrido inorden de un ABB siempre da los elementos ORDENADOS."
    });

    std::cout << Color::CYAN << ">>> ¿POR QUÉ INORDEN DA ORDENADO?" << Color::RESET << "\n";
    std::cout << "  1. Primero visitamos TODO el subárbol izquierdo (los menores)\n";
    std::cout << "  2. Luego visitamos la raíz (valor intermedio)\n";
    std::cout << "  3. Finalmente visitamos TODO el subárbol derecho (los mayores)\n";
    std::cout << "  → Resultado: menor → medio → mayor = ¡ORDENADO!\n\n";

    subtitulo("DEMOSTRACIÓN: Inserción y recorrido");
    std::cout << Color::YELLOW << "  (Ingresá varios números para construir el árbol)\n" << Color::RESET;
    std::cout << "  Sugerencia: probá con 50, 30, 70, 20, 40, 80\n\n";
    
    int n = leerEntero("Cantidad de claves a insertar: ");
    if (n < 1) n = 1;
    
    NodoABB* raiz = nullptr;
    std::vector<int> claves;
    
    std::cout << "\n" << Color::CYAN << ">>> PROCESO DE INSERCIÓN:" << Color::RESET << "\n";
    
    for(int i = 0; i < n; i++) {
        int clave = leerEntero("Clave #" + std::to_string(i+1) + ": ");
        claves.push_back(clave);
        
        std::cout << "\n  Insertando " << Color::GREEN << clave << Color::RESET << ":\n";
        abbInsertar(raiz, clave, true);
    }
    
    std::cout << "\n" << Color::CYAN << ">>> ÁRBOL RESULTANTE:" << Color::RESET << "\n";
    if (raiz) {
        std::cout << "  " << Color::GREEN << raiz->clave << Color::RESET << " (raíz)\n";
        if (raiz->izq) dibujarArbol(raiz->izq, "  ", true);
        if (raiz->der) dibujarArbol(raiz->der, "  ", false);
    } else {
        std::cout << "  (árbol vacío)\n";
    }
    
    std::cout << "\n" << Color::CYAN << ">>> RECORRIDO INORDEN (debe salir ordenado):" << Color::RESET << "\n";
    std::cout << "  Visitando nodos:\n";
    abbInorden(raiz, true);
    
    std::cout << "\n  Resultado: ";
    abbInorden(raiz, false);
    std::cout << "\n";
    
    std::cout << "\n" << Color::YELLOW << ">>> VERIFICACIÓN:" << Color::RESET << "\n";
    std::cout << "  Claves ingresadas: ";
    for (int c : claves) std::cout << c << " ";
    std::cout << "\n  Salida inorden:    ";
    abbInorden(raiz, false);
    std::cout << "← ¡Ordenado!\n";
    
    abbLiberar(raiz);
    ProgressManager pm; pm.marcarCompletado(19);
}

// ═══════════════════════════════════════════════════════════════════════════
// ESTRUCTURAS DE DATOS - GRAFOS
// ═══════════════════════════════════════════════════════════════════════════

void ejercicio19_grafo_representacion_bfs() {
    titulo("Ejercicio 20 (Unidad 7): BFS (Búsqueda en Anchura)");
    
    // ═══════════════════════════════════════════════════════════════════════
    // TEORÍA EXTENDIDA
    // ═══════════════════════════════════════════════════════════════════════
    teoria("Grafos - Búsqueda en Anchura (BFS)", 
        "Un GRAFO es un conjunto de NODOS conectados por ARISTAS.\n"
        "    BFS (Breadth-First Search) explora el grafo por 'niveles' o 'capas'.\n"
        "    Primero visita todos los vecinos inmediatos, luego los vecinos de vecinos, etc.");
    
    std::cout << Color::YELLOW << ">>> ANALOGÍA:" << Color::RESET << "\n";
    std::cout << "    Pensá en una onda expansiva cuando tirás una piedra al agua:\n";
    std::cout << "    • La onda parte del centro (nodo inicial)\n";
    std::cout << "    • Primero llega a los puntos más cercanos\n";
    std::cout << "    • Luego se expande a los siguientes\n";
    std::cout << "    • BFS hace lo mismo: explora por distancia creciente\n\n";

    std::cout << Color::CYAN << ">>> ¿QUÉ ES UN GRAFO?" << Color::RESET << "\n";
    std::cout << "    • NODOS (vértices): Los 'puntos' del grafo\n";
    std::cout << "    • ARISTAS (edges): Las conexiones entre nodos\n";
    std::cout << "    • VECINOS: Nodos conectados directamente\n";
    std::cout << "    • Puede ser DIRIGIDO (flechas) o NO DIRIGIDO (bidireccional)\n\n";

    std::cout << Color::CYAN << ">>> EJEMPLO VISUAL:" << Color::RESET << "\n";
    std::cout << "         0 ─── 1            BFS desde 0:\n";
    std::cout << "         │     │            Nivel 0: {0}      (inicio)\n";
    std::cout << "         │     │            Nivel 1: {1, 2}   (vecinos de 0)\n";
    std::cout << "         2 ─── 3            Nivel 2: {3}      (vecinos de 1 y 2)\n\n";

    std::cout << Color::CYAN << ">>> REPRESENTACIÓN: Lista de Adyacencia" << Color::RESET << "\n";
    std::cout << "    vector<vector<int>> adj;  // adj[i] = lista de vecinos de i\n";
    std::cout << "    adj[0] = {1, 2}   // Nodo 0 está conectado con 1 y 2\n";
    std::cout << "    adj[1] = {0, 3}   // Nodo 1 está conectado con 0 y 3\n";
    std::cout << "    adj[2] = {0, 3}   // etc.\n\n";

    mostrarAlgoritmo(
        "// ═══════════════════════════════════════════════════════════\n"
        "// ALGORITMO BFS (Breadth-First Search)\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "void BFS(int inicio) {\n"
        "    // Usamos una COLA (FIFO) para procesar por niveles\n"
        "    queue<int> cola;\n"
        "    vector<int> distancia(n, -1);  // -1 = no visitado\n"
        "\n"
        "    // Inicializar con el nodo de inicio\n"
        "    cola.push(inicio);\n"
        "    distancia[inicio] = 0;  // El inicio está a distancia 0 de sí mismo\n"
        "\n"
        "    while (!cola.vacia()) {\n"
        "        // Sacar el primero de la cola (FIFO)\n"
        "        int actual = cola.front();\n"
        "        cola.pop();\n"
        "\n"
        "        // Explorar todos sus vecinos\n"
        "        for (int vecino : adyacencia[actual]) {\n"
        "\n"
        "            // Si el vecino NO fue visitado...\n"
        "            if (distancia[vecino] == -1) {\n"
        "                distancia[vecino] = distancia[actual] + 1;  // A 1 paso más\n"
        "                cola.push(vecino);  // Agregarlo para procesarlo después\n"
        "            }\n"
        "        }\n"
        "    }\n"
        "}"
    );

    explicacion({
        "Cola (queue): Estructura FIFO que garantiza procesar por niveles de distancia.",
        "distancia[i] = -1: Indica que el nodo i no ha sido visitado.",
        "distancia[inicio] = 0: El nodo de inicio está a distancia 0 de sí mismo.",
        "cola.push(vecino): Agregamos vecinos no visitados para explorarlos después.",
        "distancia[vecino] = distancia[actual] + 1: Cada paso agrega 1 a la distancia.",
        "BFS encuentra el CAMINO MÁS CORTO (en cantidad de aristas) desde el inicio."
    });

    std::cout << Color::CYAN << ">>> ¿POR QUÉ USAMOS UNA COLA?" << Color::RESET << "\n";
    std::cout << "  La cola garantiza que procesamos en orden FIFO:\n";
    std::cout << "  1. Primero el inicio (nivel 0)\n";
    std::cout << "  2. Luego sus vecinos (nivel 1)\n";
    std::cout << "  3. Luego los vecinos de los vecinos (nivel 2)\n";
    std::cout << "  → Esto garantiza encontrar el camino más corto\n\n";

    subtitulo("DEMOSTRACIÓN: BFS en un grafo");
    std::cout << Color::YELLOW << "  (Vamos a crear un grafo y ejecutar BFS)\n" << Color::RESET;
    std::cout << "  Sugerencia: 4 nodos, aristas 0-1, 0-2, 1-3, 2-3\n\n";
    
    int n = leerEntero("Cantidad de nodos: ");
    if (n < 1) n = 1;
    int m = leerEntero("Cantidad de aristas: ");
    if (m < 0) m = 0;
    
    std::vector<std::vector<int>> adj(n);
    
    std::cout << "\n" << Color::CYAN << ">>> INGRESO DE ARISTAS:" << Color::RESET << "\n";
    std::cout << "  (Cada arista conecta dos nodos, numerados de 0 a " << n-1 << ")\n";
    
    for(int i = 0; i < m; i++) {
        std::cout << "\n  Arista #" << i+1 << ":\n";
        int u = leerEntero("    Nodo u: ");
        int v = leerEntero("    Nodo v: ");
        if(u >= 0 && u < n && v >= 0 && v < n) {
            adj[u].push_back(v);
            adj[v].push_back(u);  // Grafo no dirigido
            std::cout << "    " << Color::GREEN << "Arista " << u << " ↔ " << v << " agregada" << Color::RESET << "\n";
        } else {
            std::cout << "    " << Color::RED << "Nodos inválidos, arista ignorada" << Color::RESET << "\n";
        }
    }
    
    // Mostrar lista de adyacencia
    std::cout << "\n" << Color::CYAN << ">>> LISTA DE ADYACENCIA:" << Color::RESET << "\n";
    for (int i = 0; i < n; i++) {
        std::cout << "  Nodo " << i << " → vecinos: {";
        for (size_t j = 0; j < adj[i].size(); j++) {
            if (j > 0) std::cout << ", ";
            std::cout << adj[i][j];
        }
        std::cout << "}\n";
    }
    
    int s = leerEntero("\nNodo de inicio para BFS (0 a " + std::to_string(n-1) + "): ");
    if(s < 0 || s >= n) {
        std::cout << Color::RED << "Nodo inválido.\n" << Color::RESET;
        return;
    }
    
    // Ejecutar BFS con traza
    std::cout << "\n" << Color::YELLOW << ">>> EJECUCIÓN DE BFS:" << Color::RESET << "\n";
    std::cout << "  ┌────────────────────────────────────────────────────────────────┐\n";
    std::cout << "  │ Paso │ Cola (FIFO)     │ Procesando │ Vecinos agregados        │\n";
    std::cout << "  ├────────────────────────────────────────────────────────────────┤\n";
    
    std::queue<int> q; 
    q.push(s);
    std::vector<int> dist(n, -1); 
    dist[s] = 0;
    
    int paso = 1;
    
    // Mostrar estado inicial
    std::cout << "  │  " << std::setw(2) << 0 << "  │ {" << s << "}             │     -      │ inicio: dist[" << s << "]=0         │\n";
    
    while(!q.empty()){
        int u = q.front(); 
        q.pop();
        
        std::string colaStr = "{";
        std::queue<int> temp = q;
        bool first = true;
        while (!temp.empty()) {
            if (!first) colaStr += ", ";
            colaStr += std::to_string(temp.front());
            temp.pop();
            first = false;
        }
        colaStr += "}";
        
        std::string vecinosStr;
        for(int v : adj[u]) {
            if(dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
                if (!vecinosStr.empty()) vecinosStr += ", ";
                vecinosStr += std::to_string(v) + "(d=" + std::to_string(dist[v]) + ")";
            }
        }
        if (vecinosStr.empty()) vecinosStr = "(ninguno nuevo)";
        
        std::cout << "  │  " << std::setw(2) << paso++ << "  │ " << std::setw(15) << std::left << colaStr << std::right
                  << " │     " << u << "      │ " << std::setw(24) << std::left << vecinosStr << std::right << " │\n";
    }
    std::cout << "  └────────────────────────────────────────────────────────────────┘\n";
    
    std::cout << "\n" << Color::CYAN << ">>> RESULTADO: Distancias desde nodo " << s << Color::RESET << "\n";
    std::cout << "  ┌────────┬────────────┐\n";
    std::cout << "  │  Nodo  │  Distancia │\n";
    std::cout << "  ├────────┼────────────┤\n";
    for(int i = 0; i < n; i++) {
        std::cout << "  │   " << i << "    │     ";
        if (dist[i] == -1) {
            std::cout << Color::RED << "∞" << Color::RESET << "      │ (no alcanzable)\n";
        } else {
            std::cout << Color::GREEN << dist[i] << Color::RESET << "      │\n";
        }
    }
    std::cout << "  └────────┴────────────┘\n";
    
    ProgressManager pm; pm.marcarCompletado(20);
}

// ═══════════════════════════════════════════════════════════════════════════
// DFS - Búsqueda en Profundidad
// ═══════════════════════════════════════════════════════════════════════════

static void dfs(int u, const std::vector<std::vector<int>>& adj, std::vector<bool>& vis, 
                std::vector<int>& orden, bool conTraza = false, int nivel = 0) {
    vis[u] = true;
    orden.push_back(u);
    
    if (conTraza) {
        std::string indent(nivel * 2, ' ');
        std::cout << indent << "  → Visito nodo " << u << " (nivel recursión: " << nivel << ")\n";
    }
    
    for(int v : adj[u]) {
        if(!vis[v]) {
            if (conTraza) {
                std::string indent(nivel * 2, ' ');
                std::cout << indent << "    Vecino " << v << " no visitado, profundizo...\n";
            }
            dfs(v, adj, vis, orden, conTraza, nivel + 1);
            if (conTraza) {
                std::string indent(nivel * 2, ' ');
                std::cout << indent << "  ← Retrocedo al nodo " << u << "\n";
            }
        } else if (conTraza) {
            std::string indent(nivel * 2, ' ');
            std::cout << indent << "    Vecino " << v << " ya visitado, lo ignoro\n";
        }
    }
}

void ejercicio26_grafo_dfs_componentes() {
    titulo("Ejercicio 27 (Unidad 7): DFS (Componentes Conexas)");
    
    // ═══════════════════════════════════════════════════════════════════════
    // TEORÍA EXTENDIDA
    // ═══════════════════════════════════════════════════════════════════════
    teoria("DFS - Búsqueda en Profundidad", 
        "DFS (Depth-First Search) explora PROFUNDIZANDO todo lo posible por un camino\n"
        "    antes de retroceder y probar otro camino.\n"
        "    Usa recursión (o una pila) para recordar por dónde vino.");
    
    std::cout << Color::YELLOW << ">>> ANALOGÍA:" << Color::RESET << "\n";
    std::cout << "    Pensá en explorar un laberinto:\n";
    std::cout << "    • Tomás un camino y avanzás todo lo que podés\n";
    std::cout << "    • Cuando llegás a un callejón sin salida, retrocedés\n";
    std::cout << "    • Probás otro camino que no hayas explorado\n";
    std::cout << "    • Repetís hasta explorar todo\n\n";

    std::cout << Color::CYAN << ">>> DFS vs BFS:" << Color::RESET << "\n";
    std::cout << "    BFS: Explora por NIVELES (usa una cola)\n";
    std::cout << "         Encuentra el camino más corto\n\n";
    std::cout << "    DFS: Explora en PROFUNDIDAD (usa recursión/pila)\n";
    std::cout << "         Útil para encontrar caminos, ciclos, componentes\n\n";

    std::cout << Color::CYAN << ">>> ¿QUÉ ES UNA COMPONENTE CONEXA?" << Color::RESET << "\n";
    std::cout << "    Una 'isla' de nodos conectados entre sí.\n";
    std::cout << "    Si el grafo tiene partes desconectadas, hay múltiples componentes.\n\n";
    std::cout << "    Ejemplo con 2 componentes:\n";
    std::cout << "         0 ─── 1       3 ─── 4\n";
    std::cout << "         │             │\n";
    std::cout << "         2             5\n";
    std::cout << "       [comp. 1]     [comp. 2]\n\n";

    mostrarAlgoritmo(
        "// ═══════════════════════════════════════════════════════════\n"
        "// ALGORITMO DFS (recursivo)\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "void DFS(int u) {\n"
        "    visitado[u] = true;     // Marcar como visitado\n"
        "\n"
        "    // Para cada vecino del nodo actual\n"
        "    for (int v : adyacencia[u]) {\n"
        "        if (!visitado[v]) {  // Si no lo visité antes\n"
        "            DFS(v);          // PROFUNDIZAR recursivamente\n"
        "        }\n"
        "    }\n"
        "    // Cuando no hay más vecinos sin visitar, la función termina\n"
        "    // y la recursión 'retrocede' al nodo anterior\n"
        "}\n"
        "\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "// CONTAR COMPONENTES CONEXAS\n"
        "// ═══════════════════════════════════════════════════════════\n"
        "int contarComponentes() {\n"
        "    int componentes = 0;\n"
        "\n"
        "    // Recorrer todos los nodos\n"
        "    for (int i = 0; i < n; i++) {\n"
        "        // Si encuentro uno NO visitado, es una nueva 'isla'\n"
        "        if (!visitado[i]) {\n"
        "            componentes++;   // Nueva componente encontrada\n"
        "            DFS(i);          // Marcar toda la isla como visitada\n"
        "        }\n"
        "    }\n"
        "\n"
        "    return componentes;\n"
        "}"
    );

    explicacion({
        "visitado[u] = true: Marcamos el nodo para no volver a visitarlo.",
        "DFS(v): Llamada recursiva - profundizamos al vecino no visitado.",
        "La recursión automáticamente 'retrocede' cuando no hay más vecinos.",
        "Cada vez que el bucle principal encuentra un nodo no visitado → nueva componente.",
        "DFS marca toda la componente (isla) en una sola llamada.",
        "Componentes conexas = cantidad de veces que llamamos a DFS desde el bucle principal."
    });

    std::cout << Color::CYAN << ">>> APLICACIONES DE DFS:" << Color::RESET << "\n";
    std::cout << "  • Encontrar componentes conexas (¿cuántas 'islas'?)\n";
    std::cout << "  • Detectar ciclos en un grafo\n";
    std::cout << "  • Ordenamiento topológico\n";
    std::cout << "  • Resolver laberintos\n";
    std::cout << "  • Generar laberintos\n\n";

    subtitulo("DEMOSTRACIÓN: DFS y componentes conexas");
    std::cout << Color::YELLOW << "  (Vamos a crear un grafo y encontrar sus componentes)\n" << Color::RESET;
    std::cout << "  Sugerencia para 2 componentes:\n";
    std::cout << "    6 nodos, aristas: 0-1, 0-2, 1-2, 3-4, 3-5, 4-5\n\n";

    int n = leerEntero("Cantidad de nodos: ");
    if (n < 1) n = 1;
    int m = leerEntero("Cantidad de aristas: ");
    if (m < 0) m = 0;
    
    std::vector<std::vector<int>> adj(n);
    
    for(int i = 0; i < m; i++){
        std::cout << "\n  Arista #" << i+1 << ":\n";
        int u = leerEntero("    Nodo u: ");
        int v = leerEntero("    Nodo v: ");
        if(u >= 0 && u < n && v >= 0 && v < n) { 
            adj[u].push_back(v); 
            adj[v].push_back(u);
            std::cout << "    " << Color::GREEN << "Arista " << u << " ↔ " << v << " agregada" << Color::RESET << "\n";
        } else {
            std::cout << "    " << Color::RED << "Nodos inválidos, arista ignorada" << Color::RESET << "\n";
        }
    }
    
    // Mostrar lista de adyacencia
    std::cout << "\n" << Color::CYAN << ">>> LISTA DE ADYACENCIA:" << Color::RESET << "\n";
    for (int i = 0; i < n; i++) {
        std::cout << "  Nodo " << i << " → vecinos: {";
        for (size_t j = 0; j < adj[i].size(); j++) {
            if (j > 0) std::cout << ", ";
            std::cout << adj[i][j];
        }
        std::cout << "}\n";
    }
    
    // Ejecutar DFS para encontrar componentes
    std::cout << "\n" << Color::YELLOW << ">>> BÚSQUEDA DE COMPONENTES CONEXAS:" << Color::RESET << "\n";
    
    std::vector<bool> vis(n, false);
    int comps = 0;
    std::vector<std::vector<int>> componentesNodos;
    
    for(int i = 0; i < n; i++) {
        if(!vis[i]) {
            comps++;
            std::cout << "\n  " << Color::GREEN << "═══ COMPONENTE " << comps << " ═══" << Color::RESET << "\n";
            std::cout << "  Iniciando DFS desde nodo " << i << " (no visitado):\n\n";
            
            std::vector<int> orden;
            dfs(i, adj, vis, orden, true);
            
            componentesNodos.push_back(orden);
            
            std::cout << "\n  Nodos en esta componente: {";
            for (size_t j = 0; j < orden.size(); j++) {
                if (j > 0) std::cout << ", ";
                std::cout << orden[j];
            }
            std::cout << "}\n";
        }
    }
    
    std::cout << "\n" << Color::CYAN << ">>> RESULTADO:" << Color::RESET << "\n";
    std::cout << "  ┌──────────────────────────────────────────────────┐\n";
    std::cout << "  │ Componentes Conexas encontradas: " << Color::BOLD << Color::GREEN << comps << Color::RESET 
              << std::setw(15) << "" << "│\n";
    std::cout << "  ├──────────────────────────────────────────────────┤\n";
    
    for (size_t c = 0; c < componentesNodos.size(); c++) {
        std::cout << "  │ Componente " << c+1 << ": {";
        for (size_t j = 0; j < componentesNodos[c].size(); j++) {
            if (j > 0) std::cout << ", ";
            std::cout << componentesNodos[c][j];
        }
        std::cout << "}" << std::setw(35 - componentesNodos[c].size()*3) << "" << "│\n";
    }
    std::cout << "  └──────────────────────────────────────────────────┘\n";
    
    if (comps == 1) {
        std::cout << "\n  " << Color::GREEN << "El grafo es CONEXO (una sola componente)" << Color::RESET << "\n";
    } else {
        std::cout << "\n  " << Color::YELLOW << "El grafo NO es conexo (tiene " << comps << " partes desconectadas)" << Color::RESET << "\n";
    }
    
    ProgressManager pm; pm.marcarCompletado(27);
}
