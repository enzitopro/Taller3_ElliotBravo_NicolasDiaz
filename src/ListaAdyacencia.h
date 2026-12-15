//
// Created by enzit on 15-12-2026.
//

#ifndef TALLER3_ELLIOTBRAVO_NICOLASDIAZ_LISTAADYACENCIA_H
#define TALLER3_ELLIOTBRAVO_NICOLASDIAZ_LISTAADYACENCIA_H

#endif //TALLER3_ELLIOTBRAVO_NICOLASDIAZ_LISTAADYACENCIA_H

#include "Grafo.h"

class ListaAdyacencia : public Grafo {
private:
    std::vector<std::vector<int>> lista;
public:
    ListaAdyacencia(int cantidadVertices);
    void agregarArco(int origen, int destino) override;
    void obtenerVecinos(int u, std::vector<int> &vecinos) const override; // copia solo los vevninos de u
    std::string nombreRepresentacion() const override;
};

#endif
