

#include "Busqueda.h"
#include <algorithm>
#include <queue>
#include <stack>

#include <iostream>
using namespace std;

int ResultadoBusqueda::clics() const {
    if (!encontrado) {
        return -1;
    }
    return (int) camino.size() -1;
}

vector<int> Busqueda::reconstruirCamino(const vector<int> &padre, int origen , int destino) {
    vector <int> camino;
    int actual = destino;
    while (actual != origen) {
        camino.push_back (actual);
        actual=padre[actual];

    }
    camino.push_back (origen);
    reverse(camino.begin(), camino.end());
    return camino;
}

ResultadoBusqueda Busqueda::bfs(const Grafo &grafo, int origen, int destino) {
    ResultadoBusqueda res;
    res.encontrado = false;

    if (origen == destino) {
        res.encontrado = true;
        res.camino.push_back (origen);
        return res;
    }


    int n = grafo.getCantidadVertices();
    vector<bool> visitado(n, false);
    vector <int> padre(n,-1);
    vector<int> vecinos;
    queue<int> cola;


    visitado[origen] = true;
    cola.push(origen);

    while (!cola.empty()) {
        int delante=cola.front();
        cola.pop();
        grafo.obtenerVecinos(delante,vecinos);

        for (int i=0; i<vecinos.size(); i++) {
            int vecino= vecinos[i];
            if (!visitado[vecino]) {
                visitado[vecino] = true;
                padre[vecino] = delante;
                if (vecino == destino) {
                    res.encontrado = true;
                    res.camino=reconstruirCamino(padre,origen,vecino);
                    return res;
                }
                cola.push(vecino);

            }
        }
    }
    return res;

}

ResultadoBusqueda Busqueda::dfs(const Grafo &grafo, int origen, int destino) {
    ResultadoBusqueda res;
    res.encontrado = false;

    int n=grafo.getCantidadVertices();
    vector<bool> visitado(n, false);
    vector <int> padre(n,-1);
    vector<int> vecinos;
    stack<int> pila;
    pila.push(origen);

    while (!pila.empty()) {
        int delante=pila.top();
        pila.pop();
        if (visitado[delante]) {
            continue;
        }
        visitado[delante] = true;
        if (visitado == destino) {
            res.encontrado = true;
            res.camino= reconstruirCamino(padre,origen,delante);
            return res;
        }
        grafo.obtenerVecinos(delante,vecinos);
        for (int i=0; i<vecinos.size(); i++) {
            int vecino= vecinos[i];
            if (!visitado[vecino]) {
                padre[vecino]= delante;
                pila.push(vecino);

            }
        }
        
    }
    return res;

}






