#include "Mundo.h"
#include "Io.h"
#include "Manufactura.h"
#include "Robot.h"
#include <iostream>
#include <stdio.h>
#include <stdlib.h>

void step_craft(void *estructura, int x){//Funcion sin terminar
    //Esta es la funcion que hace los calculos matematicos en los
    //ticks en las manufacturas.
    int operando;//variable provisoria para que no crashee
    switch (operando){
    case 1:
        operar_suma;
        break;
    case 2:
        operar_resta;
        break;
    case 3:
        operar_division;
        break;
    case 4:
        operar_multiplicacion;
        break;
    }
}

int *operar_suma(int *a, int *b){// Suma
    //Pide memoria para el resultado, si le va bien suma
    int *resultado = (int *)malloc(sizeof(int));
    if (resultado == NULL) {
        return NULL;}
    
    *resultado = (*a) + (*b);
    return resultado;
}

int *operar_resta(int *a, int *b){// Resta
    //Pide memoria para el resultado, si le va bien resta
    int *resultado = (int *)malloc(sizeof(int));
    if (resultado == NULL) {
        return NULL;}
    
    *resultado = (*a) - (*b);
    return resultado;
}

int *operar_division(int *a, int *b){//Division
    //Pide memoria para el resultado, si le va bien multiplica
    int *resultado = (int *)malloc(sizeof(int));
    if (resultado == NULL) {
        return NULL;}
    if ((*b)==0){//Para evitar la division por 0
        *resultado = 999999999; 
    }else{
        *resultado = (*a) / (*b);
    }
    return resultado;
}

int *operar_multiplicacion(int *a, int *b){//Multiplicacion
    //Pide memoria para el resultado, si le va bien multiplica
    int *resultado = (int *)malloc(sizeof(int));
    if (resultado == NULL) {
        return NULL;}
    
    *resultado = (*a) * (*b);
    return resultado;
}
