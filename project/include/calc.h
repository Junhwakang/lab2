#ifndef CALC_H
#define CALC_H

#ifdef __cplusplus
extern "C" {
#endif

double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b); // 0으로 나눌 때는 inf/NaN

#ifdef __cplusplus
}
#endif
#endif