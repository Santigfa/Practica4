#ifndef ENRUTADOR_H
#define ENRUTADOR_H

#include <string>
#include <vector>
using namespace std;

class Enrutador
{
private:
    string id;

    vector<string> vecinos;
    vector<int> costos;
    vector<string> destinos;
    vector<int> costosTabla;
    vector<string> getVecinos();
    vector<int> getCostos();


public:
    Enrutador();
    Enrutador(string id);

    string getId();

    void agregarVecino(string vecino, int costo);
    void imprimirVecinos();
    void setCosto(string destino, int costo);
    void imprimirTabla();
    void eliminarVecino(string vecino);

};

#endif