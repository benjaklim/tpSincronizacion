#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Proceso {
    int id;
    int reloj;

    Proceso(int i) : id(i), reloj(0) {}

    void eventoLocal() {
        reloj++;
        cout << "Evento local en P" << id << " -> Reloj: " << reloj << endl;
    }

    void enviarMensaje(Proceso &destino) {
        reloj++;
        cout << "P" << id << " envia mensaje a P" << destino.id << " (Reloj: " << reloj << ")\n";
        destino.recibirMensaje(reloj);
    }

    void recibirMensaje(int relojRemoto) {
        reloj = max(reloj, relojRemoto) + 1;
        cout << "P" << id << " recibe mensaje -> Nuevo reloj: " << reloj << endl;
    }
};

int main() {
    Proceso P1(1), P2(2), P3(3), P4(4);

    cout << "=== Sincronización con Algoritmo de Lamport ===\n";

    P1.eventoLocal();
    P1.enviarMensaje(P2);
    P2.enviarMensaje(P3);
    P3.enviarMensaje(P4);

    cout << "\nRelojes finales:\n";
    cout << "P1: " << P1.reloj << endl;
    cout << "P2: " << P2.reloj << endl;
    cout << "P3: " << P3.reloj << endl;
    cout << "P4: " << P4.reloj << endl;

    return 0;
}
