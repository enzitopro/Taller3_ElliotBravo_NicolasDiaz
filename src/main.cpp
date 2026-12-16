#include "Articulos.h"
#include "Grafo.h"

#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "ListaAdyacencia.h"
#include "ListaArcos.h"
#include "MatrizAdyacencia.h"
#include "Busqueda.h"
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
void imprimirCamino(const ResultadoBusqueda& res, const Articulos& articulos) {
    for (int i = 0; i < (int) res.camino.size(); i++) {
        if (i >0) {
            cout << res.camino[i] << " " << endl;
        }
    }
}
void caminoAEligir(const Grafo& grafo, const Articulos& articulos) {
    string nombreOrigen;
    string nombreDestino;
    cout << "Origen:";
    cin >> nombreOrigen;
    cout << "Destino:";
    cin >> nombreDestino;

    int origen= articulos.indiceDe((nombreOrigen));
    int destino=articulos.indiceDe((nombreDestino));

    if (origen == -1) {
        cout << "Error: no encontrado origen" <<    endl;
    }
    if (destino == -1 ) {
        cout << "Error destino no existe" << endl;
    }


    ResultadoBusqueda resBfs = Busqueda::bfs(grafo,origen,destino);
    ResultadoBusqueda resDfs= Busqueda::dfs(grafo,origen,destino);

    cout << "Origen: " << nombreOrigen << " Destino: " << nombreDestino << endl;

if (!resBfs.encontrado) {
    cout << "Error camino no existe" << endl;
    return;
}
    cout << "BFS" << resBfs.clics() << "Clics" << endl;
    imprimirCamino(resBfs, articulos);
    cout << "DFS: " << resDfs.clics() << "Clics" << endl;
    imprimirCamino(resDfs, articulos);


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
