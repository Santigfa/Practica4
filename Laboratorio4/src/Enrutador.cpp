#include "../include/Enrutador.h"
#include <iostream>

using namespace std;

Enrutador::Enrutador()
{
}

Enrutador::Enrutador(string nombre)
{
    id = nombre;
}

string Enrutador::getId()
{
    return id;
}

void Enrutador::agregarVecino(string vecino, int costo)
{
    for (int i = 0; i < vecinos.size(); i++)
    {
        if (vecinos[i] == vecino)
        {
            costos[i] = costo;
            return;
        }
    }

    vecinos.push_back(vecino);
    costos.push_back(costo);
}

void Enrutador::eliminarVecino(string vecino)
{
    for (int i = 0; i < vecinos.size(); i++)
    {
        if (vecinos[i] == vecino)
        {
            vecinos.erase(vecinos.begin() + i);
            costos.erase(costos.begin() + i);
            return;
        }
    }
}

void Enrutador::imprimirVecinos()
{
    cout << "Enrutador: " << id << endl;

    for (int i = 0; i < vecinos.size(); i++)
    {
        cout << "-> " << vecinos[i]
             << " costo: " << costos[i] << endl;
    }
}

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

void Enrutador::actualizarTablaCostos(map<string, int> tabla)
{
    destinos.clear();
    costosTabla.clear();

    for (auto &par : tabla)
    {
        destinos.push_back(par.first);
        costosTabla.push_back(par.second);
    }
}

void Enrutador::imprimirTabla()
{
    cout << "Tabla de " << id << endl;

    for (int i = 0; i < destinos.size(); i++)
    {
        cout << id << " -> "
             << destinos[i]
             << " = "
             << costosTabla[i] << endl;
    }
}

map<string, int> Enrutador::obtenerVecinos()
{
    map<string, int> resultado;

    for (int i = 0; i < vecinos.size(); i++)
    {
        resultado[vecinos[i]] = costos[i];
    }

    return resultado;
}

