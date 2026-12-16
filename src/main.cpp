#include "Articulos.h"
#include "Grafo.h"

#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "ListaAdyacencia.h"
#include "ListaArcos.h"
#include "MatrizAdyacencia.h"

using namespace std;

const int repeticiones = 10;

bool cargarEnlaces(const string& rutaArchivo, const Articulos& articulos, vector<Grafo*>& grafos) {
    ifstream archivo(rutaArchivo);
    if (!archivo.is_open()) {
        return false;
    }

    string nombreOrigen;
    string nombreDestino;
    int arcosLeidos = 0;
    int arcosIgnorados = 0;

    while (archivo >> nombreOrigen >> nombreDestino) {
        int origen = articulos.indiceDe(nombreOrigen);
        int destino = articulos.indiceDe(nombreDestino);

        if (origen == -1 || destino == -1) {
            arcosIgnorados++;
            continue;
        }

        for (int i = 0; i < (int) grafos.size(); i++) {
            grafos[i]->agregarArco(origen, destino);
        }
        arcosLeidos++;
    }

    cout << "Enlaces cargados: " << arcosLeidos;
    if (arcosIgnorados > 0) {
        cout << " (ignorados por articulo desconocido: " << arcosIgnorados << ")";
    }
    cout << endl;
    return true;
}

int main() {
    Articulos articulos;
    if (!articulos.cargar("datos/articulos.txt")) {
        cout << "Error al abrir el archivo articulos" << endl;
        return 1;
    }
    cout << "Articulos cargados " << articulos.cantidad() << endl;
   int cantidad=articulos.cantidad();
    vector<Grafo*> grafos;
    grafos.push_back(new MatrizAdyacencia(cantidad));
    grafos.push_back(new ListaArcos(cantidad));
    grafos.push_back(new ListaAdyacencia(cantidad));

    if (!cargarEnlaces("datos/enlaces.txt", articulos, grafos)) {
        cout << "Error al abrir datos "<< endl;
        return 1;

    }
    for (int i = 0; i < (int) grafos.size(); i++) {
        delete grafos[i];
    }
    return 0;

}
