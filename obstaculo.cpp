#include "Obstaculo.h"

Obstaculo::Obstaculo(double x, double y, double ancho, double alto)
    : x(x), y(y), ancho(ancho), alto(alto) {}

bool Obstaculo::contiene(double px, double py) {
    return (px > x && px < x + ancho && py > y && py < y + alto);
}

std::string Obstaculo::ladoColision(double px, double py, double px_ant, double py_ant) {
    if (px_ant <= x) return "izquierda";
    if (px_ant >= x + ancho) return "derecha";
    if (py_ant <= y) return "arriba";
    return "abajo";
}
