#include <iostream>
#include <vector>
#include <numeric>
#include <cmath>
using namespace std;

int main() {
    vector<int> relojes = {100, 105, 97, 110}; // tiempos de 4 computadoras (en ms o seg)
    int n = relojes.size();
    int coordinador = 0; // la primera computadora es el coordinador

    cout << "=== Sincronización con Algoritmo de Berkeley ===\n";
    cout << "Tiempos iniciales:\n";
    for (int i = 0; i < n; i++)
        cout << "C" << i+1 << ": " << relojes[i] << endl;

    // Calcular diferencias respecto al coordinador
    vector<int> diferencias;
    for (int i = 0; i < n; i++)
        diferencias.push_back(relojes[i] - relojes[coordinador]);

    // Calcular el promedio de las diferencias
    int suma = accumulate(diferencias.begin(), diferencias.end(), 0);
    int promedio = suma / n;

    // Ajustar los relojes
    for (int i = 0; i < n; i++)
        relojes[i] -= (diferencias[i] - promedio);

    cout << "\nRelojes sincronizados:\n";
    for (int i = 0; i < n; i++)
        cout << "C" << i+1 << ": " << relojes[i] << endl;

    cout << "\nPromedio de ajuste: " << promedio << " unidades\n";
    return 0;
}
