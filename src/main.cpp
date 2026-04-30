#include "../include/Red.h"
#include <iostream>
#include <vector>

using namespace std;

int main() {
    Red red;
    int opcion;

    do {
        cout << "\n========== SIMULADOR DE RED ==========" << endl;
        cout << "1. Cargar topologia desde archivo" << endl;
        cout << "2. Agregar enrutador" << endl;
        cout << "3. Eliminar enrutador" << endl;
        cout << "4. Conectar enrutadores" << endl;
        cout << "5. Eliminar conexion" << endl;
        cout << "6. Mostrar enrutadores" << endl;
        cout << "7. Mostrar topologia" << endl;
        cout << "8. Buscar camino mas corto" << endl;
        cout << "0. Salir" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        if (opcion == 1) {
            red.cargarDesdeArchivo("topologia.txt");
        }

        else if (opcion == 2) {
            string id;
            cout << "Ingrese el ID del enrutador: ";
            cin >> id;

            red.agregarEnrutador(id);
        }

        else if (opcion == 3) {
            string id;
            cout << "Ingrese el ID del enrutador a eliminar: ";
            cin >> id;

            red.eliminarEnrutador(id);
        }

        else if (opcion == 4) {
            string a, b;
            int costo;

            cout << "Ingrese el primer enrutador: ";
            cin >> a;

            cout << "Ingrese el segundo enrutador: ";
            cin >> b;

            cout << "Ingrese el costo del enlace: ";
            cin >> costo;

            red.conectar(a, b, costo);
        }

        else if (opcion == 5) {
            string a, b;

            cout << "Ingrese el primer enrutador: ";
            cin >> a;

            cout << "Ingrese el segundo enrutador: ";
            cin >> b;

            red.eliminarConexion(a, b);
        }

        else if (opcion == 6) {
            red.mostrarEnrutadores();
        }

        else if (opcion == 7) {
            red.mostrarTopologia();
        }

        else if (opcion == 8) {
            string origen, destino;

            cout << "Ingrese el origen: ";
            cin >> origen;

            cout << "Ingrese el destino: ";
            cin >> destino;

            vector<string> camino = red.caminoMasCorto(origen, destino);
            int costo = red.costoCamino(origen, destino);

            if (!camino.empty()) {
                cout << "\nCamino mas corto: ";

                for (int i = 0; i < camino.size(); i++) {
                    cout << camino[i];

                    if (i < camino.size() - 1) {
                        cout << " -> ";
                    }
                }

                cout << endl;
                cout << "Costo total: " << costo << endl;
            }
        }

        else if (opcion == 0) {
            cout << "Saliendo..." << endl;
        }

        else {
            cout << "Opcion invalida." << endl;
        }

    } while (opcion != 0);

    return 0;
}