#include "Mundo.h"
#include "Io.h"
#include "Manufactura.h"
#include "Robot.h"
#include <iostream>
#include <stdio.h>
#include <stdlib.h>

void step_robot(void *estructura, int x) {
    //Esta funcion maneja el movimiento del robot
    robot *rob = (robot *)estructura;
    casilla *current_casilla = (casilla *)mundo[x];

    switch (rob->direccion){
    case 0: // Izq
        if (((casilla *)mundo[x - 1])->tipo_estructura == 'I' || (((casilla *)mundo[x - 1])->tipo_estructura == 'O')){
            interactuar_io(((io *)((casilla *)mundo[x - 1])->estructura), rob); // en caso de encontrarse con un IO
        } else if (((casilla *)mundo[x - 1])->tipo_estructura == 'M') {
            interactuar_manufactura(((manufactura *)((casilla *)mundo[x - 1])->estructura), rob); // en caso de encontrarse con una manufactura
        }
        if (mundo[x - 1] == NULL || ((casilla *)mundo[x - 1])->tipo_estructura != ' ') {
            rob->direccion = 1;//Si la casilla de al frente esta ocupada se da vuelta
        } else {//En otro caso avanza adelante
            ((casilla *)mundo[x - 1])->tipo_estructura = 'R';
            ((casilla *)mundo[x - 1])->estructura = rob;
            current_casilla->tipo_estructura = ' ';
            current_casilla->estructura = NULL;
        }   
        break;
    default: // Der
        if (((casilla *)mundo[x + 1])->tipo_estructura == 'I' || (((casilla *)mundo[x + 1])->tipo_estructura == 'O')){
            interactuar_io(((io *)((casilla *)mundo[x + 1])->estructura), rob); // en caso de encontrarse con un IO
        } else if (((casilla *)mundo[x + 1])->tipo_estructura == 'M') {
            interactuar_manufactura(((manufactura *)((casilla *)mundo[x + 1])->estructura), rob); // en caso de encontrarse con una manufactura
        }
        if (mundo[x + 1] == NULL || ((casilla *)mundo[x + 1])->tipo_estructura != ' ') {
            rob->direccion = 0;//Si la casilla de al frente esta ocupada se da vuelta
        } else {//En otro caso avanza adelante
            ((casilla *)mundo[x + 1])->tipo_estructura = 'R';
            ((casilla *)mundo[x + 1])->estructura = rob;
            current_casilla->tipo_estructura = ' ';
            current_casilla->estructura = NULL;
        break;
        }
    }
}

void interactuar_manufactura(manufactura *manf, robot *rob){
    //Esta funcion al igual que interactuar_io, es cuando el robot se ecunetra con la estructura
    if (rob->tiene_inventario == ' ') {// Si tiene inventario vacio
        if (manf->tamanio > 0) {// Intentar extraer un número de la manufactura
            rob->inventario = manf->invenrtario[manf->tamanio - 1];
            rob->tiene_inventario = 'X';
            manf->invenrtario[manf->tamanio - 1] = NULL;
            manf->tamanio--;
        }
    } else {// Si tiene inventario lleno
        if (manf->tamanio < 10) {
            manf->invenrtario[manf->tamanio] = rob->inventario; // Insertar el número en la manufactura
            manf->tamanio++;
            rob->inventario = NULL;
            rob->tiene_inventario = ' ';
        }
    }
}

void interactuar_io(io *io, robot *rob) {
    //"Intercambio" de numeros con los IO
    if (rob->tiene_inventario == ' ') { //El robot tiene el inventario vacío
        if (io->entrada_o_salida == 'I') { //Es una entrada
            rob->inventario = io->objeto;
            rob->tiene_inventario = 'X';
        }

    } else { //El robot tiene un número en su inventario
        if (io->entrada_o_salida == 'O') { //Es una salida
            // Intentar insertar el número en el IO
            *(io->objeto) = *(rob->inventario);
            rob->inventario = NULL; //Limpiar el inventario del robot
            rob->tiene_inventario = ' '; //Limpiar el inventario del robot
        }
    }
}
