//
// Created by enzit on 15-12-2026.
//

#ifndef TALLER3_ELLIOTBRAVO_NICOLASDIAZ_LISTAARCOS_H
#define TALLER3_ELLIOTBRAVO_NICOLASDIAZ_LISTAARCOS_H

#endif //TALLER3_ELLIOTBRAVO_NICOLASDIAZ_LISTAARCOS_H

#include "Grafo.h"

struct Arco {
    int origen;
    int destino;
};

class ListaArcos : public Grafo {
private:
    std::vector<Arco> arcos;
public:
    ListaArcos(int cantidadVertices);

    void agregarArco(int origen, int destino) override;
    void obtenerVecinos(int u, std::vector<int> &vecinos) const override; // para saber los vecinos de u hay que revisarlos todos: O(m)
    std::string nombreRepresentacion() const override;
};

#endif