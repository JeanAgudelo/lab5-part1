#ifndef PARTICULA_H
#define PARTICULA_H

class Particula {
public:
    double x, y;
    double vx, vy;
    double masa;
    double radio;
    bool activa;
    int id;

    Particula(double x, double y, double vx, double vy, double masa, double radio);
};

#endif
