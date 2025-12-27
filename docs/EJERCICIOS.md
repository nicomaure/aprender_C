# Guía de ejercicios (Programación I) – C++

Esta guía acompaña al programa `./practica` (menú interactivo en `main.cpp`).

## Cómo estudiar (método recomendado)

1. Elegí una Unidad (1 → 5 primero).
2. Corré el ejercicio en el menú y leé la explicación que imprime.
3. Recién ahí abrí el código y tratá de re-escribirlo sin mirar.
4. Probá con datos distintos (casos chicos, grandes, negativos, borde).

---

## Unidad 1 – Algoritmos, estructuras de control, E/S

### Ejercicio 01: Hola Mundo

- **Objetivo:** entender la salida por pantalla con `cout`.
- **Entrada:** no hay.
- **Salida:** un mensaje.
- **Pasos:**
  - Imprimir un texto con `cout << ... << "\n";`

**Errores típicos**
- Olvidar el `;` al final.
- No incluir `#include <iostream>`.

---

### Ejercicio 02: Suma de dos números

- **Objetivo:** leer con `cin`, usar variables y sumar.
- **Entrada:** dos enteros `a` y `b`.
- **Salida:** `a + b`.

**Algoritmo (idea)**
1. Leer `a`.
2. Leer `b`.
3. Calcular `a+b`.
4. Mostrar resultado.

**Ejemplo**
- Entrada: `3 5`
- Salida: `a + b = 8`

---

### Ejercicio 03: Par o impar

- **Objetivo:** usar condicionales.
- **Idea clave:** si `n % 2 == 0` → par, sino impar.

**Ejemplo**
- Entrada: `7`
- Salida: `7 es impar`

---

### Ejercicio 04: Máximo de tres

- **Objetivo:** comparar y quedarte con el máximo.

**Algoritmo (simple)**
1. `m = a`
2. Si `b > m`, entonces `m = b`
3. Si `c > m`, entonces `m = c`

---

### Ejercicio 05: Promedio de N números

- **Objetivo:** bucles + acumulador `suma`.
- **Entrada:** `N` y luego `N` enteros.
- **Salida:** promedio como `double`.

**Ojo con esto**
- Si hacés `suma / N` con enteros, perdés decimales.
- Solución: convertir a `double`.

---

### Ejercicio 06: Sumatoria 1..n

- **Objetivo:** practicar `for`.
- **Entrada:** `n`.
- **Salida:** `S = 1 + 2 + ... + n`.

**Ejemplo**
- Entrada: `5`
- Salida: `S = 15`

---

### Ejercicio 07: Contar vocales

- **Objetivo:** `getline`, recorrer `string`.
- **Idea:** recorrer cada carácter y si es vocal, incrementar contador.
- **Tip:** convertir a minúscula con `tolower` para no duplicar condiciones.

---

## Unidad 2 – Funciones / modularización

### Ejercicio 08: esPrimo + contar primos

- **Objetivo:** crear una función que devuelve `true/false`.
- **Idea eficiente:** probar divisores `d` hasta que `d*d > n`.

**Ejemplo**
- `n=10` → primos: 2, 3, 5, 7

---

### Ejercicio 09: Factorial

- **Objetivo:** separar lógica en una función `factorial(n)`.
- **Caso base:** `0! = 1`.

**Rango sugerido**
- `0..20` para `long long`.

---

## Unidad 3 – Arreglos (vectores/matrices) y registros

### Ejercicio 10: Vector min/max/promedio

- **Objetivo:** recorrer un vector y calcular estadísticas.

**Pasos**
1. Inicializar `mn` y `mx` con el primer elemento.
2. Recorrer y actualizar.
3. Promedio = suma / N.

---

### Ejercicio 11: Matriz y suma por filas

- **Objetivo:** practicar doble bucle.
- **Entrada:** R y C, luego R*C valores.
- **Salida:** suma de cada fila.

---

### Ejercicio 12: Registros (struct) alumnos

- **Objetivo:** cargar `struct` en un `vector`.
- **Salida:** promedios y el mejor.

**Errores típicos**
- Problemas de lectura por mezclar `cin >>` con `getline` (se resuelve limpiando la entrada).

---

## Unidad 4 – Archivos

### Ejercicio 13: Guardar vector en datos.txt

- **Objetivo:** escribir en un archivo (persistencia).
- **Salida:** archivo `datos.txt` con un entero por línea.

---

### Ejercicio 14: Leer datos.txt y promedio

- **Objetivo:** leer desde archivo hasta EOF.

**Tip**
- Si falla, primero corré el Ejercicio 13.

---

## Unidad 5 – Ordenación, búsqueda e intercalación

### Ejercicio 15: Burbuja

- **Objetivo:** entender un ordenamiento simple.
- **Cómo funciona:** compara vecinos y los intercambia.

**Complejidad**
- Tiempo: $O(n^2)$.

---

### Ejercicio 16: Búsqueda binaria

- **Precondición:** el vector debe estar ORDENADO.
- **Complejidad:** $O(\log n)$.

---

### Ejercicio 21: Intercalación (merge) de dos vectores ordenados

- **Objetivo:** intercalar dos listas ordenadas en una sola lista ordenada.
- **Entrada:** dos vectores (el programa los ordena antes de intercalar).
- **Salida:** un vector `Merge` ordenado.

**Idea (muy importante)**
- Tenés dos índices `i` y `j`.
- Mientras ambos tengan elementos:
  - Si `A[i] <= B[j]`, copiás `A[i]` y avanzás `i`.
  - Si no, copiás `B[j]` y avanzás `j`.
- Al final copiás lo que sobra.

Esto es la base del **apareamiento** y también del ordenamiento por mezcla (MergeSort).

---

## Unidad 6 – Estructuras dinámicas (punteros)

### Ejercicio 17: Lista enlazada básica

- **Objetivo:** usar `new`/`delete`.
- **Estructura:** cada nodo tiene `valor` y `sig`.

**Errores típicos**
- No liberar la memoria (leak).
- Perder la referencia al `head`.

---

### Ejercicio 25: Pila (balanceo de paréntesis)

- **Objetivo:** usar una pila (LIFO) para validar expresiones.
- **Entrada:** una línea con una expresión (puede tener otros caracteres).
- **Salida:** “Balanceada” o “NO balanceada”.

**Idea (paso a paso)**
1. Si ves un símbolo de apertura `(` `[` `{` → **apilás**.
2. Si ves un símbolo de cierre `)` `]` `}`:
  - si la pila está vacía → error
  - si el tope no coincide con el tipo de cierre → error
  - si coincide → desapilás y seguís
3. Al final, si quedaron aperturas en la pila → NO balanceada.

**Por qué esto es buen ejercicio**
- Te entrena para pensar “estado + estructura auxiliar”, típico de parciales.

---

### Ejercicio 26: Cola (simulación de turnos)

- **Objetivo:** usar una cola (FIFO) con punteros.
- **Entrada:** N turnos.
- **Salida:** atenderlos en el mismo orden de llegada.

**Operaciones**
- `enqueue`: agrega al final.
- `dequeue`: saca del frente.

**Errores típicos**
- Cuando se vacía la cola, olvidarse de poner `fondo = nullptr`.

---

## Unidad 8 – Recursividad

### Ejercicio 18: Fibonacci recursivo

- **Objetivo:** entender casos base y llamado recursivo.
- **Advertencia:** es lento para `n` grande.

---

## Unidad 7 – Estructuras no lineales (árboles y grafos)

### Ejercicio 19: Árbol binario de búsqueda (ABB)

- **Objetivo:** entender un árbol y la propiedad de ABB.
- **Entrada:** N claves enteras.
- **Salida:** recorridos (preorden, inorden, postorden) y búsqueda de una clave.

**Conceptos clave**
- En un ABB:
  - Subárbol izquierdo: claves menores.
  - Subárbol derecho: claves mayores.
- **Inorden** en un ABB imprime las claves **ordenadas**.

**Errores típicos**
- No liberar memoria (`delete`) → pérdidas (leaks).
- No manejar duplicados (en este ejercicio se ignoran).

---

### Ejercicio 20: Grafo (representación) + BFS

- **Objetivo:** representar grafos con lista de adyacencia y recorrer con BFS.
- **Entrada:** `n` nodos, `m` aristas (no dirigido) y nodo de inicio `s`.
- **Salida:** distancias mínimas (en cantidad de aristas) desde `s` a cada nodo.

**BFS (Breadth-First Search)**
- Usa una **cola**.
- Explora por “capas”.
- En grafos no ponderados, BFS te da la distancia mínima en cantidad de aristas.

---

### Ejercicio 27: Grafo (DFS) + componentes conexas

- **Objetivo:** recorrer con DFS y contar componentes.
- **Entrada:** grafo no dirigido.
- **Salida:** cantidad de componentes conexas.

**Idea**
- Inicializás `visitado=false`.
- Para cada nodo `i`:
  - si no está visitado → corrés DFS desde `i` y sumás 1 componente.

Esto aparece muchísimo en cursos introductorios porque es simple y potente.

---

## Unidad 4/5 – Archivos + apareamiento/intercalación

### Ejercicio 22: Apareamiento de archivos (merge)

- **Objetivo:** mezclar dos archivos ordenados en un tercero ordenado.
- **Entrada:** el programa te pide dos vectores, los ordena y genera `a.txt` y `b.txt`.
- **Salida:** `merge.txt` con todos los números intercalados y ordenados.

**Formato**
- Un entero por línea.

**Tip**
- Abrí los archivos y miralos: entender el formato es parte de “Archivos”.

---

### Ejercicio 28: Merge de archivos en streaming

- **Objetivo:** hacer el merge leyendo de a un número por vez, sin cargar todo en memoria.
- **Entrada:** el programa genera `a.txt` y `b.txt` ordenados.
- **Salida:** `merge_stream.txt`.

**Idea**
- Leés el “próximo” número de cada archivo.
- Comparás y escribís el menor.
- Avanzás solo en el archivo del que consumiste.

Esto es el “apareamiento real” típico cuando trabajás con archivos grandes.

---

## Unidad 4 – Corte de control

### Ejercicio 23: Subtotales por cliente

- **Objetivo:** practicar el patrón de “corte” (cuando cambia una clave).
- **Entrada:** ventas (cliente, importe) **ordenadas por cliente**.
- **Salida:** subtotal por cada cliente y total general.

**Idea del corte**
- Mientras la clave no cambie, acumulo.
- Cuando cambia, imprimo el subtotal y reinicio el acumulador.

**Error típico**
- Ingresar los datos desordenados: el corte se rompe porque “cambia” todo el tiempo.

---

## Unidad 9 – Eficiencia y optimización

### Ejercicio 24: Comparar ordenamientos

- **Objetivo:** comparar algoritmos con métricas simples.
- **Entrada:** un vector.
- **Salida:**
  - cantidad de **comparaciones**
  - cantidad de **intercambios/movimientos**
  - tiempo aproximado (microsegundos)

**Importante**
- El tiempo varía según tu PC y carga del sistema.
- Las comparaciones/movimientos son más “estables” para comparar.

**Sugerencia de prueba**
- Probá con:
  - vector ya ordenado
  - vector invertido
  - vector “casi ordenado”
Y compará cómo cambia Inserción.

---

## Qué falta para que sea “completísima” (y lo podemos agregar)

- Si querés subir un nivel más (opcional):
  - Árbol: eliminar nodos en ABB.
  - Grafo: DFS + componentes conexas.
  - Archivos: intercalación sin cargar todo en memoria (streaming real con 2 lecturas en paralelo).
  - Eficiencia: comparar contra `std::sort` y discutir por qué es más rápido.
