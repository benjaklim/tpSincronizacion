#include <iostream>
#include <thread>
#include <chrono>
#include <random>
using namespace std;

int main() {
    int reloj_servidor = 1000; // hora del servidor en ms
    int reloj_cliente = 950;   // hora inicial del cliente en ms

    cout << "=== Método de Cristian ===\n";
    cout << "Reloj inicial del cliente: " << reloj_cliente << endl;
    cout << "Reloj del servidor: " << reloj_servidor << endl;

    // Simular retraso de red aleatorio
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> delay_ms(10, 50); // 10 a 50 ms de retraso

    int t1 = reloj_cliente;  // tiempo local al enviar petición
    this_thread::sleep_for(chrono::milliseconds(delay_ms(gen))); // retraso ida

    int t_servidor = reloj_servidor; // servidor envía hora
    this_thread::sleep_for(chrono::milliseconds(delay_ms(gen))); // retraso vuelta
    int t2 = t1 + 2*delay_ms(gen); // tiempo local al recibir respuesta

    // Ajuste del reloj del cliente
    int T_ronda = t2 - t1;
    reloj_cliente = t_servidor + T_ronda / 2;

    cout << "Tiempo de ida y vuelta estimado: " << T_ronda << " ms\n";
    cout << "Reloj del cliente después de sincronización: " << reloj_cliente << endl;

    return 0;
}
