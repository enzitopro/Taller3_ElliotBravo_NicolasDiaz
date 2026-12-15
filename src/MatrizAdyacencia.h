//
// Created by enzit on 15-12-2026.
//

#ifndef TALLER3_ELLIOTBRAVO_NICOLASDIAZ_MATRIZADYACENCIA_H
#define TALLER3_ELLIOTBRAVO_NICOLASDIAZ_MATRIZADYACENCIA_H
#include "Grafo.h"

#endif //TALLER3_ELLIOTBRAVO_NICOLASDIAZ_MATRIZADYACENCIA_H


// matriz[u][v] ) 1 su exuste el arco u->v, 0 si no

class MatrizAdyacencia : public Grafo {
private:
    std::vector<std::vector<char>> matriz;
public:
    MatrizAdyacencia(int cantidadVertices);
    void agregarArco(int origen, int destino) override;

    void obtenerVecinos(int u, std::vector<int> &vecinos) const override; // recorre toda la fila u O(n)
    std::string nombreRepresentacion() const override;
};

#endif
