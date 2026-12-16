# Taller 3 - Grafos, BFS y DFS

**Estructuras de Datos, UCN Coquimbo, 2026-2**  
Profesor: Bastian Ruiz · Ayudante: Martin Droguett Robledo

| Integrante | RUT | Carrera | GitHub |
|---|---|---|---|
| Elliot Bravo De Rodt | 21.811.003-7 | ICCI | [enzitopro](https://github.com/enzitopro) |
| Nicolás Díaz Romero | 21.634.061-2 | ICCI | [nDiaz231](https://github.com/nDiaz231) |

## Descripción

El programa construye un grafo dirigido con 4.604 artículos de Wikipedia (vértices) y 119.882 hipervínculos entre ellos (arcos). Con BFS y DFS busca cuántos clics hay que hacer para llegar de un artículo a otro y muestra el camino.

El grafo se puede guardar de tres formas, para comparar su tiempo y su memoria:

- Matriz de adyacencia
- Lista de adyacencia
- Lista de arcos

## Estructura del proyecto

```
Taller3_ElliotBravo_NicolasDiaz/
├── CMakeLists.txt
├── datos/
│   ├── articulos.txt         (un artículo por línea)
│   └── enlaces.txt           (un arco por línea: "origen destino")
└── src/
    ├── main.cpp              (menús, carga de enlaces, consultas y experimentos)
    ├── Articulos.h/.cpp      (traduce nombre de artículo <-> índice)
    ├── Grafo.h/.cpp          (clase abstracta)
    ├── MatrizAdyacencia.h/.cpp
    ├── ListaAdyacencia.h/.cpp
    ├── ListaArcos.h/.cpp
    └── Busqueda.h/.cpp       (BFS, DFS y reconstrucción del camino)
```

## Diseño

- **`Grafo`** es una clase abstracta con los métodos virtuales `agregarArco`, `obtenerVecinos` y `nombreRepresentacion`.
- **`MatrizAdyacencia`**, **`ListaAdyacencia`** y **`ListaArcos`** heredan de `Grafo` y guardan los arcos cada una a su manera.
- **`Busqueda`** implementa `bfs` (con `queue`) y `dfs` (con `stack`) una sola vez, y funciona con cualquiera de las tres representaciones, porque solo usa `obtenerVecinos`. Ambas devuelven un `ResultadoBusqueda` con `encontrado`, el `camino` (vector de índices) y `clics()`. El camino se reconstruye desde el destino hacia el origen usando un arreglo `padre`.

La herencia tiene un propósito real: sin ella habría que escribir BFS y DFS tres veces, una por representación.

## Requisitos

- Compilador C++14 o superior (g++, clang o MSVC)
- CMake 3.16 o superior

## Compilación y ejecución

Con CMake (o abriendo la carpeta en CLion):

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
cd build
./Taller3_ElliotBravo_NicolasDiaz
```

El `CMakeLists.txt` compila con `-O2` y copia la carpeta `datos/` junto al ejecutable, así que el programa encuentra los archivos sin configurar nada.

Sin CMake:

```bash
g++ -std=c++14 -O2 src/*.cpp -o taller3
./taller3
```

(En este caso hay que ejecutarlo desde la raíz del repo, donde está `datos/`.)

## Uso

**1. Menú de creación.** Elige qué representaciones construir:

```
=== MENU DE CREACION ===
1. Todas
2. Solo Matriz de adyacencia
3. Solo lista de arcos
4. Solo lista de adyacencia
5. Ninguna
```

Las opciones 2 a 5 sirven para medir la memoria de cada representación por separado. La 5 mide lo que ocupa el programa sin grafo.

**2. Menú principal:**

```
=== MENU ===
1. Consultar Caminos
2. Medir tiempo
3. Salir
```

- **Consultar caminos:** se escribe el artículo de origen y el de destino (tal como aparecen en `articulos.txt`, con `_` en vez de espacios) y muestra el camino de BFS y el de DFS con sus clics. Ejemplo:

```
Origen:Batman
Destino:Tyrannosaurus
BFS (4 Clics)
Batman -> ... -> Tyrannosaurus
```

- **Medir tiempo:** requiere haber elegido "Todas". Pide el par 11 (de libre elección) y corre los 11 pares del enunciado con BFS y DFS en las tres representaciones, mostrando los clics y el tiempo promedio de 10 repeticiones en milisegundos (medido con `chrono::steady_clock`, solo la búsqueda).

## Resultados resumidos

| | Matriz | Lista de adyacencia | Lista de arcos |
|---|---|---|---|
| Costo de pedir los vecinos | O(n) | O(grado) | O(m) |
| Costo de BFS/DFS completo | O(n²) | O(n + m) | O(n · m) |
| Memoria total del programa (sin grafo: 1,1 MB) | 21,9 MB | 2,0 MB | 2,6 MB |

La lista de adyacencia fue la más rápida en todos los pares. Las tablas completas y el análisis están en el informe.
