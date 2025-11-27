#include <iostream>
#include "Simulador.h"
#include "Particula.h"
#include "Obstaculo.h"

using namespace std;

int main() {
    cout << "==========================================================" << endl;
    cout << "     SIMULACION DE SISTEMA DE COLISIONES MULTIPLES" << endl;
    cout << "==========================================================" << endl;
    cout << endl;

    Simulador sim(100, 100);

    cout << "Configurando particulas..." << endl;
    sim.agregarParticula(new Particula(20, 20, 5, 3, 1.0, 2));
    sim.agregarParticula(new Particula(80, 80, -4, -2, 1.5, 2));
    sim.agregarParticula(new Particula(20, 80, 3, -4, 1.2, 2));
    sim.agregarParticula(new Particula(80, 20, -2, 4, 0.8, 2));

    cout << "Configurando obstaculos..." << endl;
    sim.agregarObstaculo(new Obstaculo(30, 30, 10, 10));
    sim.agregarObstaculo(new Obstaculo(60, 30, 10, 10));
    sim.agregarObstaculo(new Obstaculo(30, 60, 10, 10));
    sim.agregarObstaculo(new Obstaculo(60, 60, 10, 10));

    cout << endl;

    sim.simular(50);

    cout << endl;

    return 0;
}
