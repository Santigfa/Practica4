#include "../include/Enrutador.h"
#include <iostream>

using namespace std;

Enrutador::Enrutador() {}

Enrutador::Enrutador(string id) {
    this->id = id;
}

void Enrutador::agregarVecino(string id, int costo) {
    vecinos[id] = costo;
}

void Enrutador::eliminarVecino(string id) {
    vecinos.erase(id);
}

map<string, int> Enrutador::obtenerVecinos() {
    return vecinos;
}

void Enrutador::actualizarTablaCostos(map<string, int> tabla) {
    tablaCostos = tabla;
}

void Enrutador::imprimirTabla() {
    cout << "Enrutador " << id << endl;

    for (auto &par : tablaCostos) {
        cout << par.first << " -> " << par.second << endl;
    }
}