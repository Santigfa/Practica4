#include "../include/Red.h"
#include <iostream>
#include <fstream>
#include <queue>
#include <limits>
#include <algorithm>

using namespace std;

void Red::agregarEnrutador(string id) {
    if (enrutadores.find(id) == enrutadores.end()) {
        enrutadores[id] = Enrutador(id);
        cout << "Enrutador " << id << " agregado." << endl;
    } else {
        cout << "El enrutador " << id << " ya existe." << endl;
    }

    calcularTablas();
}

void Red::eliminarEnrutador(string id) {
    if (enrutadores.find(id) == enrutadores.end()) {
        cout << "El enrutador " << id << " no existe." << endl;
        return;
    }

    enrutadores.erase(id);

    for (auto &par : enrutadores) {
        par.second.eliminarVecino(id);
    }

    cout << "Enrutador " << id << " eliminado." << endl;

    calcularTablas();
}

void Red::conectar(string a, string b, int costo) {
    if (costo < 0) {
        cout << "El costo no puede ser negativo." << endl;
        return;
    }

    if (enrutadores.find(a) == enrutadores.end()) {
        enrutadores[a] = Enrutador(a);
    }

    if (enrutadores.find(b) == enrutadores.end()) {
        enrutadores[b] = Enrutador(b);
    }

    enrutadores[a].agregarVecino(b, costo);
    enrutadores[b].agregarVecino(a, costo);

    cout << "Conexion creada: " << a << " <-> " << b << " costo " << costo << endl;

    calcularTablas();
}

void Red::eliminarConexion(string a, string b) {
    if (enrutadores.find(a) == enrutadores.end() || enrutadores.find(b) == enrutadores.end()) {
        cout << "Uno de los enrutadores no existe." << endl;
        return;
    }

    enrutadores[a].eliminarVecino(b);
    enrutadores[b].eliminarVecino(a);

    cout << "Conexion eliminada: " << a << " <-> " << b << endl;

    calcularTablas();
}

void Red::cargarDesdeArchivo(string nombreArchivo) {
    ifstream archivo(nombreArchivo);

    if (!archivo.is_open()) {
        cout << "No se pudo abrir el archivo: " << nombreArchivo << endl;
        return;
    }

    string a, b;
    int costo;

    while (archivo >> a >> b >> costo) {
        conectar(a, b, costo);
    }

    archivo.close();

    cout << "Topologia cargada correctamente." << endl;

    calcularTablas();
}

vector<string> Red::caminoMasCorto(string origen, string destino) {
    vector<string> camino;

    if (enrutadores.find(origen) == enrutadores.end() || enrutadores.find(destino) == enrutadores.end()) {
        cout << "Origen o destino no existe." << endl;
        return camino;
    }

    const int INF = numeric_limits<int>::max();

    map<string, int> distancia;
    map<string, string> anterior;

    for (auto &par : enrutadores) {
        distancia[par.first] = INF;
        anterior[par.first] = "";
    }

    distancia[origen] = 0;

    priority_queue<pair<int, string>, vector<pair<int, string>>, greater<pair<int, string>>> cola;
    cola.push({0, origen});

    while (!cola.empty()) {
        int costoActual = cola.top().first;
        string actual = cola.top().second;
        cola.pop();

        if (costoActual > distancia[actual]) {
            continue;
        }

        map<string, int> vecinos = enrutadores[actual].obtenerVecinos();

        for (auto &vecino : vecinos) {
            string nodoVecino = vecino.first;
            int costoEnlace = vecino.second;

            if (distancia[actual] != INF && distancia[actual] + costoEnlace < distancia[nodoVecino]) {
                distancia[nodoVecino] = distancia[actual] + costoEnlace;
                anterior[nodoVecino] = actual;
                cola.push({distancia[nodoVecino], nodoVecino});
            }
        }
    }

    if (distancia[destino] == INF) {
        cout << "No existe camino entre " << origen << " y " << destino << endl;
        return camino;
    }

    string actual = destino;

    while (actual != "") {
        camino.push_back(actual);

        if (actual == origen) {
            break;
        }

        actual = anterior[actual];
    }

    reverse(camino.begin(), camino.end());

    return camino;
}

int Red::costoCamino(string origen, string destino) {
    if (enrutadores.find(origen) == enrutadores.end() || enrutadores.find(destino) == enrutadores.end()) {
        return -1;
    }

    vector<string> camino = caminoMasCorto(origen, destino);

    if (camino.empty()) {
        return -1;
    }

    int costoTotal = 0;

    for (int i = 0; i < camino.size() - 1; i++) {
        string actual = camino[i];
        string siguiente = camino[i + 1];

        map<string, int> vecinos = enrutadores[actual].obtenerVecinos();
        costoTotal += vecinos[siguiente];
    }

    return costoTotal;
}

void Red::calcularTablas() {
    for (auto &origen : enrutadores) {
        map<string, int> tabla;

        for (auto &destino : enrutadores) {
            if (origen.first == destino.first) {
                tabla[destino.first] = 0;
            } else {
                int costo = costoCamino(origen.first, destino.first);

                if (costo == -1) {
                    tabla[destino.first] = 999999;
                } else {
                    tabla[destino.first] = costo;
                }
            }
        }

        origen.second.actualizarTablaCostos(tabla);
    }
}

void Red::mostrarTopologia() {
    cout << "\n===== TOPOLOGIA DE LA RED =====" << endl;

    for (auto &par : enrutadores) {
        cout << par.first << " conectado con: ";

        map<string, int> vecinos = par.second.obtenerVecinos();

        for (auto &vecino : vecinos) {
            cout << vecino.first << "(" << vecino.second << ") ";
        }

        cout << endl;
    }
}

void Red::mostrarEnrutadores() {
    cout << "\n===== ENRUTADORES =====" << endl;

    for (auto &par : enrutadores) {
        cout << "- " << par.first << endl;
    }
}