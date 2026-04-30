#include "Enrutador.h"
#include <iostream>
using namespace std;

Enrutador::Enrutador()
{}

Enrutador::Enrutador(string nombre)
{
    id = nombre;
}

string Enrutador::getId()

{
    return id;
}

//Agregar vecino
void Enrutador::agregarVecino(string vecino, int costo)
{

    for (int i = 0; i < vecinos.size(); i++)
    {
        if (vecinos[i] == vecino)
        {
            costos[i] = costo; //actualiza en vez de duplicar
            return;
        }
    }

    vecinos.push_back(vecino);
    costos.push_back(costo);
}

//Mostrar vecinos
void Enrutador::imprimirVecinos()
{
    cout << "Enrutador: " << id << endl;

    for (int i = 0; i < vecinos.size(); i++)
    {
        cout << "-> " << vecinos[i]
             << " costo: " << costos[i] << endl;
    }
}

void Enrutador::eliminarVecino(string vecino)
{
    for (int i = 0; i < vecinos.size(); i++)
    {
        if (vecinos[i] == vecino) {
            vecinos.erase(vecinos.begin() + i);
            costos.erase(costos.begin() + i);
            return;
        }
    }
}

// Guardar o actualizar costo
void Enrutador::setCosto(string destino, int costo)
{

    for (int i = 0; i < destinos.size(); i++)
    {
        if (destinos[i] == destino)
        {
            costosTabla[i] = costo;
            return;
        }
    }

    destinos.push_back(destino);
    costosTabla.push_back(costo);
}

// Mostrar tabla
void Enrutador::imprimirTabla()
{
    cout << "Tabla de " << id << endl;

    for (int i = 0; i < destinos.size(); i++) {
        cout << id << " -> "
             << destinos[i]
             << " = "
             << costosTabla[i] << endl;
    }
}

vector<string> Enrutador::getVecinos() {
    return vecinos;
}

vector<int> Enrutador::getCostos() {
    return costos;
}