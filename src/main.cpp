#include <chrono>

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
    cout << articulos.nombreDe(res.camino[0]);
    for (int i = 1; i < (int) res.camino.size(); i++) {
        cout << " -> " << articulos.nombreDe(res.camino[i]);
    }
    cout << endl;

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
        return;
    }
    if (destino == -1 ) {
        cout << "Error destino no existe" << endl;
        return;
    }


    ResultadoBusqueda resBfs = Busqueda::bfs(grafo,origen,destino);
    ResultadoBusqueda resDfs= Busqueda::dfs(grafo,origen,destino);

    cout << "Origen: " << nombreOrigen << " Destino: " << nombreDestino << endl;

if (!resBfs.encontrado) {
    cout << "Error BFS: sin camino" << endl;
    cout << "Error DFS: sin camino" << endl;

    return;
}
    cout << "BFS (" << resBfs.clics() << " Clics)" << endl;
    imprimirCamino(resBfs, articulos);
    cout << "DFS  (" << resDfs.clics() << " Clics)" << endl;
    imprimirCamino(resDfs, articulos);


}
double medirTiempo(bool usarBfs, const Grafo& grafo, int origen,int destino,int& clics) {
        double total=0;
    for (int i = 0; i < repeticiones; i++) {
        chrono::steady_clock::time_point inicio = chrono::steady_clock::now();
        ResultadoBusqueda res;

        if (usarBfs) {
            res = Busqueda::bfs(grafo,origen,destino);
        }else
        {
            res = Busqueda::dfs(grafo,origen,destino);
        }

        chrono::steady_clock::time_point fin = chrono::steady_clock::now();
        total+= chrono::duration<double, milli>(fin - inicio).count();
        clics=res.clics();

    }
    return total/repeticiones;



}
void correrExperimentos(const vector<Grafo*>& grafos, const Articulos& articulos) {
    string origenes[11]={
        "Isaac_Newton", "Easter_Island", "Linux", "Toy_Story","Google", "Vampire", "Scheme_programming_language","Guitar", "Color_Graphics_Adapter","Chile", ""
    };
    string destinos[11]={
        "The_Simpsons", "Star_Wars","Toy_Story","Linux","Vampire","Google","Black_panther","AC_DC","Computer","Chile",""
    };
    cout << "Par 11 - origen: ";
    cin >> origenes[10];
    cout << "Par 11 - destino: ";
    cin >> destinos[10];

    for (int par= 0; par < 11; par++) {
        int origen=articulos.indiceDe(origenes[par]);
        int destino=articulos.indiceDe(destinos[par]);

        cout << "Par" << par + 1 << ": " << origenes[par] << "->" << destinos[par] << endl;
        if (origen == -1 || destino == -1) {
            cout << "Articulo no encontrado" << endl;
            continue;
        }

        for (int i =0; i < grafos.size(); i++) {
            int clics;
            double tiempo=medirTiempo(true,*grafos[i], origen,destino,clics);
            cout << "BFS " << grafos[i]->nombreRepresentacion() << ": ";
            if (clics==-1) {
                cout << "Sin camino";
            }else {
               cout << clics << " clics ";
            }
            cout << ", " << tiempo << " ms" << endl;
        }
        for (int i = 0; i < grafos.size(); i++) {
            int clics;
            double tiempo=medirTiempo(false,*grafos[i], origen,destino,clics);
            cout << "DFS " << grafos[i]->nombreRepresentacion() << ": ";
            if (clics==-1) {
                cout << "Sin camino";
            }else {
                cout << clics << " clics ";
            }
            cout << ", " << tiempo << " ms" << endl;
        }
    }


    };


int main() {
    Articulos articulos;
    if (!articulos.cargar("datos/articulos.txt")) {
        cout << "Error al abrir el archivo articulos" << endl;
        return 1;
    }
    cout << "Articulos cargados " << articulos.cantidad() << endl;
    int cantidad=articulos.cantidad();
    int seleccion =0;
    while (seleccion <1 || seleccion >5 ) {
        cout<< "=== MENU DE CREACION ===" << endl;
        cout << "1. Todas" << endl
        << "2. Solo Matriz de adyacencia " << endl
        << "3. Solo lista de arcos " << endl
        << "4. Solo lista de adyacencia " << endl
        << "5. Ninguna  " << endl

        << "Seleccionar opcion: ";
        cin >> seleccion;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Opcion invalida" << endl;
            continue;
        }
    }
    vector<Grafo*> grafos;

    if (seleccion == 1 || seleccion == 2) {
        grafos.push_back(new MatrizAdyacencia(cantidad));
    }
    if (seleccion == 1 || seleccion == 3){
        grafos.push_back(new ListaArcos(cantidad));
    }
    if (seleccion == 1 || seleccion == 4){
    grafos.push_back(new ListaAdyacencia(cantidad));
}
    if (seleccion !=1 ) {
        cout << "Creado" << endl;
    }
    if (!cargarEnlaces("datos/enlaces.txt", articulos, grafos)) {
        cout << "Error al abrir datos "<< endl;
        return 1;

    }
    int opcion=0;
    while (opcion != 3) {
        cout<< "=== MENU ===" << endl;
        cout << "1. Consultar Caminos" << endl
        << "2. Medir tiempo" << endl
        << "3. Salir" << endl
        << "Seleccionar opcion: ";
        cin >> opcion;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Opcion invalida" << endl;
            continue;
        }
        switch (opcion) {
            case 1:
                if (grafos.empty()) {
                    cout << "No hay"<< endl;
                }else {
                    caminoAEligir(*grafos[grafos.size()-1],articulos);
                }
                break;
            case 2:
                if (seleccion != 1) {
                    cout << "opcion invalida, hay que construir todas" << endl;
                }else {
                    correrExperimentos(grafos,articulos);
                }
                break;
        }
    }
















    for (int i = 0; i < (int) grafos.size(); i++) {
        delete grafos[i];
    }
    return 0;
}