#ifndef SIMULADOR_H
#define SIMULADOR_H

#include <vector>
#include <string>
#include "Particula.h"
#include "Obstaculo.h"

class Simulador {
private:
    double ancho, alto;
    double dt;
    double coefRestitucion;
    std::vector<Particula*> particulas;
    std::vector<Obstaculo*> obstaculos;
    std::vector<std::string> logColisiones;

    bool colisionParedes(Particula* p);
    bool colisionObstaculos(Particula* p, double tiempo);
    bool colisionParticulas(double tiempo);

public:
    Simulador(double ancho, double alto);
    ~Simulador();

    void agregarParticula(Particula* p);
    void agregarObstaculo(Obstaculo* o);
    void simular(double tiempoTotal, std::string archivoSalida = "simulacion.txt");
};

#endif
