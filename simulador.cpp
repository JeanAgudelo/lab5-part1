#include "Simulador.h"
#include <iostream>
#include <fstream>
#include <cmath>

using namespace std;

Simulador::Simulador(double ancho, double alto)
    : ancho(ancho), alto(alto), dt(0.1), coefRestitucion(0.7) {}

Simulador::~Simulador() {
    for (auto p : particulas) delete p;
    for (auto o : obstaculos) delete o;
}

void Simulador::agregarParticula(Particula* p) {
    p->id = particulas.size();
    particulas.push_back(p);
}

void Simulador::agregarObstaculo(Obstaculo* o) {
    obstaculos.push_back(o);
}

bool Simulador::colisionParedes(Particula* p) {
    bool colisiono = false;

    if (p->x - p->radio <= 0 || p->x + p->radio >= ancho) {
        p->vx = -p->vx;
        colisiono = true;
    }

    if (p->y - p->radio <= 0 || p->y + p->radio >= alto) {
        p->vy = -p->vy;
        colisiono = true;
    }

    return colisiono;
}

bool Simulador::colisionObstaculos(Particula* p, double tiempo) {
    double px_ant = p->x - p->vx * dt;
    double py_ant = p->y - p->vy * dt;

    for (auto obs : obstaculos) {
        if (obs->contiene(p->x, p->y)) {
            string lado = obs->ladoColision(p->x, p->y, px_ant, py_ant);

            if (lado == "izquierda" || lado == "derecha") {
                p->vx = -coefRestitucion * p->vx;
            } else {
                p->vy = -coefRestitucion * p->vy;
            }

            logColisiones.push_back(
                to_string(tiempo) + ",particula_" + to_string(p->id) +
                ",obstaculo,lado_" + lado
                );

            return true;
        }
    }
    return false;
}

bool Simulador::colisionParticulas(double tiempo) {
    for (size_t i = 0; i < particulas.size(); i++) {
        if (!particulas[i]->activa) continue;

        for (size_t j = i + 1; j < particulas.size(); j++) {
            if (!particulas[j]->activa) continue;

            Particula* p1 = particulas[i];
            Particula* p2 = particulas[j];

            double dx = p1->x - p2->x;
            double dy = p1->y - p2->y;
            double dist = sqrt(dx*dx + dy*dy);

            if (dist < (p1->radio + p2->radio)) {
                double masaTotal = p1->masa + p2->masa;

                double nvx = (p1->masa * p1->vx + p2->masa * p2->vx) / masaTotal;
                double nvy = (p1->masa * p1->vy + p2->masa * p2->vy) / masaTotal;

                double nx = (p1->masa * p1->x + p2->masa * p2->x) / masaTotal;
                double ny = (p1->masa * p1->y + p2->masa * p2->y) / masaTotal;

                double nradio = sqrt(p1->radio * p1->radio + p2->radio * p2->radio);

                p1->activa = false;
                p2->activa = false;

                Particula* nueva = new Particula(nx, ny, nvx, nvy, masaTotal, nradio);
                agregarParticula(nueva);

                logColisiones.push_back(
                    to_string(tiempo) + ",particula_" + to_string(p1->id) +
                    ",particula_" + to_string(p2->id) + ",fusion"
                    );

                return true;
            }
        }
    }
    return false;
}

void Simulador::simular(double tiempoTotal, string archivoSalida) {
    cout << "========================================" << endl;
    cout << "SIMULACION DE COLISIONES MULTIPLES" << endl;
    cout << "========================================" << endl;
    cout << "Caja: " << ancho << "x" << alto << endl;
    cout << "Particulas: " << particulas.size() << endl;
    cout << "Obstaculos: " << obstaculos.size() << endl;
    cout << "Iniciando simulacion..." << endl << endl;

    ofstream archivo(archivoSalida);
    archivo << "# Simulacion de Sistema de Colisiones Multiples\n";
    archivo << "# Dimensiones caja: " << ancho << " x " << alto << "\n";
    archivo << "# Coeficiente de restitución: " << coefRestitucion << "\n";
    archivo << "# Delta t: " << dt << "\n\n";
    archivo << "tiempo,particula_id,posicion_x,posicion_y\n";

    double tiempo = 0;
    int paso = 0;

    while (tiempo < tiempoTotal) {
        for (auto p : particulas) {
            if (p->activa) {
                p->x += p->vx * dt;
                p->y += p->vy * dt;
            }
        }

        for (auto p : particulas) {
            if (p->activa) {
                if (colisionParedes(p)) {
                    logColisiones.push_back(
                        to_string(tiempo) + ",particula_" + to_string(p->id) +
                        ",pared,elastica"
                        );
                }

                colisionObstaculos(p, tiempo);
            }
        }

        colisionParticulas(tiempo);

        for (auto p : particulas) {
            if (p->activa) {
                archivo << tiempo << "," << p->id << ","
                        << p->x << "," << p->y << "\n";
            }
        }

        tiempo += dt;
        paso++;

        if (paso % 100 == 0) {
            int activas = 0;
            for (auto p : particulas) {
                if (p->activa) activas++;
            }
            cout << "Tiempo: " << tiempo << "s - Particulas activas: "
                 << activas << endl;
        }
    }

    archivo << "\n# Log de Colisiones\n";
    archivo << "# tiempo,objeto1,objeto2,tipo\n";
    for (const auto& log : logColisiones) {
        archivo << log << "\n";
    }

    archivo.close();

    int activasFinales = 0;
    for (auto p : particulas) {
        if (p->activa) activasFinales++;
    }

    cout << "\n========================================" << endl;
    cout << " Simulacion completada!" << endl;
    cout << " Total de colisiones: " << logColisiones.size() << endl;
    cout << " Datos guardados en: " << archivoSalida << endl;
    cout << " Particulas finales activas: " << activasFinales << endl;
    cout << "========================================" << endl;
}
