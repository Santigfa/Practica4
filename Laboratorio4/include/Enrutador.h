#ifndef ENRUTADOR_H
#define ENRUTADOR_H

#include <string>
#include <vector>
#include <map>

using namespace std;

class Enrutador
{
private:
    string id;

    vector<string> vecinos;
    vector<int> costos;

    vector<string> destinos;
    vector<int> costosTabla;

public:
    Enrutador();
    Enrutador(string id);

    string getId();

    void agregarVecino(string vecino, int costo);
    void eliminarVecino(string vecino);
    void imprimirVecinos();

    void setCosto(string destino, int costo);
    void actualizarTablaCostos(map<string, int> tabla);
    void imprimirTabla();

    map<string, int> obtenerVecinos();
};

#endif
