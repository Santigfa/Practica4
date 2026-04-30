#ifndef RED_H
#define RED_H

#include "Enrutador.h"
#include <map>
#include <vector>
#include <string>

using namespace std;

class Red {
private:
    map<string, Enrutador> enrutadores;

public:
    void agregarEnrutador(string id);
    void eliminarEnrutador(string id);

    void conectar(string a, string b, int costo);
    void eliminarConexion(string a, string b);

    void cargarDesdeArchivo(string nombreArchivo);

    vector<string> caminoMasCorto(string origen, string destino);
    int costoCamino(string origen, string destino);

    void calcularTablas();

    void mostrarTopologia();
    void mostrarEnrutadores();
};

#endif