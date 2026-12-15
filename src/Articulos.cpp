//
// Created by enzit on 15-12-2026.
//

#include "Articulos.h"
#include <fstream>

bool Articulos::cargar(const std::string &rutaArchivo) {
    std::ifstream archivo(rutaArchivo);
    if (!archivo.is_open()) {
        return false;
    }

    std::string linea;
    while (std::getline(archivo, linea)) {
        if (!linea.empty() && linea.back() == '\r') {
            linea.pop_back();
        }
        if (linea.empty()) {
            continue;
        }

        int nuevoIndice = (int) nombres.size();
        nombres.push_back(linea);
        indices[linea] = nuevoIndice;
    }
    return true;
}

int Articulos::indiceDe(const std::string &nombre) const {
    std::unordered_map<std::string, int>::const_iterator encontrado = indices.find(nombre);
    if (encontrado == indices.end()) {
        return -1;
    }
    return encontrado->second;
}

const std::string &Articulos::nombreDe(int indice) const {
    return nombres[indice];
}

int Articulos::cantidad() const {
    return (int) nombres.size();
}
