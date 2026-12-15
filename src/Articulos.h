//
// Created by enzit on 15-12-2026.
//

#ifndef TALLER3_ELLIOTBRAVO_NICOLASDIAZ_ARTICULOS_H
#define TALLER3_ELLIOTBRAVO_NICOLASDIAZ_ARTICULOS_H

#endif //TALLER3_ELLIOTBRAVO_NICOLASDIAZ_ARTICULOS_H


#include <string>
#include <unordered_map>
#include <vector>

class Articulos {
private:
    std::vector<std::string> nombres;
    std::unordered_map<std::string, int> indices;
public:
    bool cargar(const std::string& rutaArchivo);
    int indiceDe(const std::string& nombre) const;
    const std::string& nombreDe(int indice) const;
    int cantidad() const;
};

#endif
