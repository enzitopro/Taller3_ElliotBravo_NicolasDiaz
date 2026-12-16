
#ifndef TALLER3_ELLIOTBRAVO_NICOLASDIAZ_BUSQUEDA_H
#define TALLER3_ELLIOTBRAVO_NICOLASDIAZ_BUSQUEDA_H

#include "Grafo.h"
#include <vector>

struct ResultadoBusqueda{
    bool encontrado;
    std::vector<int> camino;
    int clics() const;

};

class Busqueda {
private:
    static std::vector<int> reconstruirCamino(const std::vector<int> &padre,int origen, int destino);
public:
    static ResultadoBusqueda bfs(const Grafo &gr, int origen, int destino);
    static ResultadoBusqueda dfs(const Grafo &gr, int origen, int destino);
};



















#endif //TALLER3_ELLIOTBRAVO_NICOLASDIAZ_BUSQUEDA_H
