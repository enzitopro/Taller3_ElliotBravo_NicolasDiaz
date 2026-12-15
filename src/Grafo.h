//
// Created by enzit on 15-12-2026.
//

#ifndef TALLER3_ELLIOTBRAVO_NICOLASDIAZ_GRAFO_H
#define TALLER3_ELLIOTBRAVO_NICOLASDIAZ_GRAFO_H

#endif //TALLER3_ELLIOTBRAVO_NICOLASDIAZ_GRAFO_H

#include <string>
#include <vector>

class Grafo {
protected:
    int cantidadVertices;
public:
    Grafo (int cantidadVertices);
    virtual ~Grafo(); //destructor
    virtual void agregarArco(int origen, int destino) = 0; //agrega el arco dirigido origen->destino
    virtual void obtenerVecinos(int u, std:: vector<int> &vecinos) const = 0; //vecinos todos los v tales que existe el arco u->v
    virtual std::string nombreRepresentacion() const = 0; // para imprimir resultados
    int getCantidadVertices() const;
};

#endif