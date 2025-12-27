# 📚 Aprender C++ - Práctica para Tecnicaturas Universitarias

<p align="center">
  <img src="https://img.shields.io/badge/C++-17-blue?logo=cplusplus" alt="C++17">
  <img src="https://img.shields.io/badge/Plataforma-Linux%20%7C%20Windows%20%7C%20Mac-green" alt="Plataforma">
  <img src="https://img.shields.io/badge/Licencia-MIT-yellow" alt="Licencia">
</p>

Programa interactivo con **28 ejercicios** para aprender C++ desde cero. Cada ejercicio incluye:
- ✅ Explicación teórica del concepto
- ✅ Código comentado línea por línea
- ✅ Trazas paso a paso mostrando la ejecución
- ✅ Ejemplos de entrada sugeridos

**Ideal para:** Estudiantes de Tecnicaturas Universitarias en Informática, especialmente para preparar Programación I.

---

## 🚀 Instalación Rápida

### Opción 1: Clonar con Git (recomendado)

```bash
git clone https://github.com/nicomaure/aprender_C.git
cd aprender_C
```

### Opción 2: Descargar ZIP

1. Hacé clic en el botón verde **"Code"** arriba
2. Seleccioná **"Download ZIP"**
3. Descomprimí el archivo
4. Abrí una terminal en esa carpeta

---

## 🔧 Compilar y Ejecutar

### En Linux / Mac

```bash
# Compilar (usando make)
make

# Ejecutar
./practica
```

**¿No tenés make?** Compilá manualmente:
```bash
g++ -std=c++17 -O2 -Wall -Iinclude -o practica src/*.cpp main.cpp
./practica
```

### En Windows

**Opción A: Con MinGW (recomendado)**
```cmd
g++ -std=c++17 -O2 -Wall -Iinclude -o practica.exe src/*.cpp main.cpp
practica.exe
```

**Opción B: Con Visual Studio Code**
1. Instalá la extensión "C/C++"
2. Abrí la carpeta del proyecto
3. Usá la terminal integrada para compilar

**Opción C: Con Dev-C++ o Code::Blocks**
- Creá un nuevo proyecto
- Agregá todos los archivos `.cpp` de `src/` y `main.cpp`
- Compilá y ejecutá

---

## 📖 ¿Cómo usar el programa?

1. **Ejecutá** `./practica` (Linux/Mac) o `practica.exe` (Windows)
2. **Seleccioná** un ejercicio del menú (1-28)
3. **Leé** la teoría que aparece antes de cada ejercicio
4. **Seguí** las instrucciones e ingresá los datos
5. **Observá** la traza paso a paso de cómo funciona el algoritmo

El programa guarda tu progreso automáticamente en `data/progreso.txt`.

---

## 📋 Contenido por Unidades

| Unidad | Tema | Ejercicios |
|--------|------|------------|
| **1** | Fundamentos | Hola Mundo, Suma, Par/Impar, Máximo, Promedio, Bucles, Strings |
| **2** | Funciones | Factorial, Es Primo, Modularización |
| **3** | Arreglos | Vectores, Matrices, Structs (registros) |
| **4** | Archivos | Lectura/Escritura, Corte de Control, Merge |
| **5** | Ordenamiento | Bubble Sort, Búsqueda Binaria, Intercalación |
| **6** | Estructuras Dinámicas | Listas Enlazadas, Pilas, Colas |
| **7** | Árboles y Grafos | ABB, BFS, DFS, Componentes Conexas |
| **8** | Recursividad | Fibonacci con análisis de llamadas |
| **9** | Eficiencia | Big O, Comparación de algoritmos |

---

## 📁 Estructura del Proyecto

```
aprender_C/
├── main.cpp           # Programa principal (menú)
├── Makefile           # Compilación automática
├── README.md          # Este archivo
├── include/           # Headers (.h)
│   ├── utils.h        # Funciones utilitarias
│   ├── progress.h     # Sistema de progreso
│   └── unit*.h        # Headers de cada unidad
├── src/               # Código fuente (.cpp)
│   ├── unit1.cpp      # Ejercicios Unidad 1
│   ├── unit2.cpp      # Ejercicios Unidad 2
│   └── ...            # Resto de unidades
├── data/              # Archivos generados
│   └── progreso.txt   # Tu progreso guardado
└── docs/              # Documentación extra
    └── EJERCICIOS.md  # Guía detallada
```

---

## ⚙️ Requisitos

- **Compilador C++17** o superior:
  - Linux: `g++` (viene con `build-essential`)
  - Windows: MinGW, Visual Studio, o Dev-C++
  - Mac: Xcode Command Line Tools

### Instalar en Ubuntu/Debian:
```bash
sudo apt update
sudo apt install build-essential
```

### Instalar en Fedora:
```bash
sudo dnf install gcc-c++ make
```

### Instalar en Mac:
```bash
xcode-select --install
```

---

## 🤝 Contribuir

¿Encontraste un error o querés agregar un ejercicio? ¡Las contribuciones son bienvenidas!

1. Hacé un Fork del repositorio
2. Creá una rama para tu cambio (`git checkout -b mejora/nuevo-ejercicio`)
3. Hacé commit de tus cambios (`git commit -m 'Agrego ejercicio X'`)
4. Subí la rama (`git push origin mejora/nuevo-ejercicio`)
5. Abrí un Pull Request

---

## 📄 Licencia

Este proyecto es de código abierto bajo la licencia MIT. Podés usarlo, modificarlo y distribuirlo libremente.

---

## 👨‍💻 Autor

**Desarrollado por [nicomaure.com.ar](https://nicomaure.com.ar)**

Creado con el objetivo de facilitar el aprendizaje de conceptos básicos y prácticos de C++ para estudiantes de Tecnicaturas Universitarias en Informática.

---

<p align="center">
  ⭐ Si te sirvió, dejá una estrella en el repo ⭐
</p>
