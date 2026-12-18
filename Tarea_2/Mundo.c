#include "Mundo.h"
#include "Io.h"
#include "Manufactura.h"
#include "Robot.h"
#include <stdlib.h>
#include <stdio.h>
#include <iostream>


void **mundo;

void crear_mundo(int tamanio) {
    //Pedimos memoria para crear el mundo
    mundo = (void **)malloc((tamanio + 1) * sizeof(void *));
    if (mundo == NULL) {//este if es solo para evitar errores
        printf("Error: No se pudo asignar memoria para el mundo.\n");
        exit(1);
    }

    // Crear IO en la primera y última casilla
    mundo[0] = (casilla *)malloc(sizeof(casilla));
    ((casilla *)mundo[0])->tipo_estructura = 'I';
    ((casilla *)mundo[0])->estructura = (io *)malloc(sizeof(io));
    ((casilla *)mundo[0])->step = NULL;

    mundo[tamanio - 1] = (casilla *)malloc(sizeof(casilla));
    ((casilla *)mundo[tamanio - 1])->tipo_estructura = 'O';
    ((casilla *)mundo[tamanio - 1])->estructura = (io *)malloc(sizeof(io));
    ((casilla *)mundo[tamanio - 1])->step = NULL;

    // Rellenar el resto del mundo con casillas vacias
    for (int i = 1; i < tamanio - 1; i++) {
        mundo[i] = (casilla *)malloc(sizeof(casilla));
        ((casilla *)mundo[i])->tipo_estructura = ' ';
        ((casilla *)mundo[i])->estructura = NULL;
        ((casilla *)mundo[i])->step = NULL;
    }
    // Casilla nula adicional para indicar el final del mundo
    mundo[tamanio] = NULL;
}

void mostrar_mundo() {
    //Para mostrar el mundo en el formato pedido en la tarea primero el "techo" del
    //mundo debe ser del mismo largo que el mundo, por eso el for con ---
    for (int i = 0; mundo[i] != NULL; i++){
        printf("----");
    } printf("--\n");

    //Luego viene la impresion de casillas por pantalla
    for (int i = 0; mundo[i] != NULL; i++) {
        int tipo = ((casilla *)mundo[i])->tipo_estructura;
        if (tipo == ' ') {//Si es casilla vacia
            printf("|   ");
        } else {
            if (tipo == 'R'){//Si hay algun robot lo printea
                int direcf= ((robot *)((casilla *)mundo[i])->estructura)->direccion;
                int direc;
                switch (direcf) {
                case 1:
                    direc = '>';
                    printf("| %c%c ", tipo, direc);
                    break;
                default:
                    direc = '<';
                    printf("| %c%c ", tipo, direc);
                    break;
                }
            }
            else{//Si hay alguna manufactura la printea
                printf("| %c ", tipo);
            }
        }
    }

    printf("|\n");//Lo mismo del inicio, pero ahora para el "suelo" del mundo
    for (int i = 0; mundo[i] != NULL; i++){
        printf("----");
    }printf("--\n");
}

void borrar_mundo() {
    //Libera memoria del mundo
    for (int i = 0; mundo[i] != NULL; i++) {
        free(((casilla *)mundo[i])->estructura);
        free(mundo[i]);
    }
    free(mundo);
}

void simular(int ticks) {
    //Pasa el tiempo del mundo en ticks, primero se calcula el tamaño del mundo para
    //luego trabajar de una manera correcta
    int num_casillas = 0;
    while (mundo[num_casillas] != NULL && ((casilla *)mundo[num_casillas])->tipo_estructura != 'O') {
        num_casillas++;}

    for (int tick = 0; tick < ticks; tick++) {//Por cada tick los robots se mueven
        std::cout << "Tick :" << tick+1 << std::endl;
        for (int i = num_casillas - 1; i >= 0; i--) {
            step_craft;
            casilla *celda = (casilla *)mundo[i];
            if (celda->tipo_estructura == 'R') {
                if ((((robot *)celda->estructura)->direccion) == 1) {
                    step_robot(celda->estructura, i);
                }
            }
        }
        for (int i = 0; mundo[i] != NULL; i++) {
            step_craft;
            casilla *celda = (casilla *)mundo[i];
            if (celda->tipo_estructura == 'R') {
                if ((((robot *)celda->estructura)->direccion) == 0) {
                    step_robot(celda->estructura, i);
                }
            }
        }
    }
    //Hago 2 for porque por un error tecnico no podia mover aquellos robots que se movian junto
    //a la revision de mundo, por eso lo hago 2 veces, de izq a der para mover los robots que se
    //muevan de der a izq y viceversa.
}