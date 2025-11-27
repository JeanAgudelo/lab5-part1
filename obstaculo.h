#ifndef OBSTACULO_H
#define OBSTACULO_H

#include <string>

class Obstaculo {
public:
    double x, y;
    double ancho, alto;

    Obstaculo(double x, double y, double ancho, double alto);
    bool contiene(double px, double py);
    std::string ladoColision(double px, double py, double px_ant, double py_ant);
};

#endif
