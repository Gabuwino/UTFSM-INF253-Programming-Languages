#include "Io.h"
#include "Manufactura.h"
#include "Manufactura.c"
#include "Robot.h"
#include "Robot.c"
#include "Mundo.h"
#include "Mundo.c"
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
using namespace std;

void construir(int coord, int tipo, int direc, int operacion){
    //Recibe como parametros la coordenada a construir, el tipo de estructura que se construira,
    //la direccion en caso del robot y la operacion en caso de la manufactura
    if (coord < 0 || mundo[coord] == NULL) {//este if es solo para evitar errores
        printf("Error: Coordenada invalida.\n");
        return;
    }

    switch (tipo) {
        case 1: // Caso Robot
            if (((casilla *)mundo[coord])->tipo_estructura == ' ') {
                robot *new_robot = (robot *)malloc(sizeof(robot));
                if (new_robot == NULL) { //este if es solo para evitar errores
                    printf("Error: No se pudo asignar memoria para el robot.\n");
                    return;
                }
                new_robot->inventario = NULL;
                new_robot->tiene_inventario = ' ';
                new_robot->direccion = direc;
                ((casilla *)mundo[coord])->tipo_estructura = 'R';
                ((casilla *)mundo[coord])->estructura = new_robot;

            } else {//este else es solo para evitar errores
                printf("Error: La casilla en la posicion %d ya está ocupada.\n", coord);
            }break;

        case 2: // Caso Manufactura
            if (((casilla *)mundo[coord])->tipo_estructura == ' ') {
                manufactura *new_manufactura = (manufactura *)malloc(sizeof(manufactura));
                if (new_manufactura == NULL) {//este if es solo para evitar errores
                    printf("Error: No se pudo asignar memoria para la manufactura.\n");
                    return;
                }
                // Creacion de los inventarios vacios
                for (int i = 0; i < 10; i++) {
                    new_manufactura->invenrtario[i] = NULL;
                    new_manufactura->salida[i] = NULL;
                }
                new_manufactura->tamanio = 0;
                new_manufactura->tamanio_salida = 0;

                manufactura *manf = (manufactura *)((casilla *)mundo[coord])->estructura;
                //manf->operar = *operacion;
                
                ((casilla *)mundo[coord])->tipo_estructura = 'M';
                ((casilla *)mundo[coord])->estructura = new_manufactura;
                ((casilla *)mundo[coord])->step = step_craft;
            } else {//este else es solo para evitar errores
                printf("Error: La casilla en la posición %d ya está ocupada.\n", coord);
            }break;

        default: //este default es solo para evitar errores
            printf("Error: Tipo de estructura no válido.\n");
    }
}

void destruir(int coord, int tamanio_mundo){
    //Recie la coordenada a destruir y el tamaño del mundo, asi sabe la coordenada si es valida o no
    if (coord < 0 || coord >= tamanio_mundo) {//este if es solo para evitar errores
        printf("Error: La coordenada es invalida.\n");
        return;
    }
    casilla *c = (casilla *)mundo[coord];
    if (c->tipo_estructura == 'I' || c->tipo_estructura == 'O') {//este if es solo para evitar errores
        printf("Error: No se puede destruir un I/O.\n");
        return;}

    //Si todo esta bien procede a destruir
    c->estructura = NULL;
    c->tipo_estructura = ' ';
}

void informacion(int coord){
    //Solo recibe la coordenada que se quiere saber su info, 
    //revisa el mundo en la coordenada indicada y da info de esta

    char tipo = ((casilla *)mundo[coord])->tipo_estructura;
    if (tipo == 'I' || tipo == 'O') {//En caso de ser tipo IO
        cout << "IO >>" << endl;
        switch (tipo){
        case 'I':
            cout << "Tipo: ENTRADA" << endl;
            break;
        default:
            cout << "Tipo: SALIDA" << endl;
            break;}

    } else if (tipo == 'R') {//En caso de ser un robot
        cout << "Robot >>" << endl;
        cout << "Direccion Actual :" << ((robot *)((casilla *)mundo[coord])->estructura)->direccion << endl;
        cout << "Inventario :" << ((robot *)((casilla *)mundo[coord])->estructura)->inventario <<endl;

    } else if (tipo == 'M') {//En caso de ser una manufactura
        cout << "Manufactura >>" << endl;
        manufactura *manf = (manufactura *)((casilla *)mundo[coord])->estructura;
        cout << "Operacion: " << manf->operar<< endl;
        cout << "Inventario: ";
        if (manf->tamanio > 0) {
            cout << "Lleno" << endl;
        } else {
            cout << "Vacio" << endl;
        }
        cout << "Salida: ";
        if (manf->tamanio_salida > 0) {
            cout << "Lleno" << endl;
        } else {
            cout << "Vacio" << endl;}

    } else {//Si no es niuna de las anteriores entonces esta vacia
        cout << "Casilla vacia" << endl;
    }
}

void liberar_estructura(void *estructura) {
    //Mini funcion para liberar memoria
    if (estructura != NULL) {
        free(estructura);
    }
}

void salir(){
    //Limpia todos los espacios de la memoria dinamica que este utilizando el programa,
    //para luego cerrarlo y que no se formen perdidas de memoria.
    borrar_mundo();
    for (int i = 0; mundo[i] != NULL; i++) {
        casilla *celda = (casilla *)mundo[i];
        liberar_estructura(celda->estructura);
        free(celda);
        switch (((casilla *)mundo[i])->tipo_estructura){
        case 'R':
            liberar_estructura(((casilla *)mundo[i])->estructura);
            break;  
        case 'M':
            liberar_estructura(((casilla *)mundo[i])->estructura);
            break;
        case 'I':
            liberar_estructura(((casilla *)mundo[i])->estructura);
            break;
        case 'O':
            liberar_estructura(((casilla *)mundo[i])->estructura);
            break;
        }
    }
    free(mundo);
}

int main(){
    //Inicio del programa y flujo del juego (lo que ve el jugador)
    cout << "Factory Of Numbers" << endl;
    int tamanio_mundo;
    cout << "Ingrese un tamanio: ";
    cin >> tamanio_mundo;
    if (tamanio_mundo < 5) {//este if es solo para evitar errores
        printf("Opcion invalida. El tamanio del mundo debe ser al menos 5.\n");
        return 0;
    }
    crear_mundo(tamanio_mundo);//Crea mundo vacio del tamanio especificado
    
    while (true) {// Ciclo infinito
        mostrar_mundo();
        cout << "MENU PRINCIPAL\n1.- Construir" << endl;
        cout << "2.- Destruir\n3.- Simular"<< endl;
        cout << "4.- Informacion\n5.- Salir" << endl;

        int opcion;
        cout << "Ingresa una Accion: ";
        cin >> opcion;
        
        switch(opcion) {
            case 1://Construccion
                //creacion de variables cuales se usaran mas adelante
                int coordconstruir;
                int coorddestruir;
                int tipo;
                int direc;
                int operacion;

                cout << "Ingrese Cordenada :";
                cin >> coordconstruir;
                cout << "Elige una opcion para Construir"<< endl;
                cout << "1.- Robot\n2.- Manufactura\n>>";
                cin >> tipo;
                switch (tipo){
                case 1://En caso de construir un robot
                    cout <<"Direccion Inicial"<< endl;
                    cout << "0.- IZQ\n1.- DER"<< endl;
                    cin >> direc;
                    break;
                case 2://En caso de construir una manufactura
                    cout <<"Selecciona Operacion"<< endl;
                    cout << "1.- Suma\n2.- Resta"<< endl;
                    cout << "3.- Mult\n4.- Div\n>>";
                    cin >> operacion;
                    break;
                }

                construir(coordconstruir, tipo, direc, operacion);//Construye
                break;

            case 2://Destruccion 
                cout <<"Igrese coordenada: ";
                cin >> coorddestruir;
                destruir(coorddestruir,tamanio_mundo);//Destruye
                break;

            case 3://Simulacion
                int ticks;
                cout << "Ingrese la cantidad de ticks a simular: ";
                cin >> ticks;
                simular(ticks);//Simula
                break;

            case 4://Informacion
                int coord;
                cout << "VER INFORMACION EXTRA :\nIngrese Cordenada: ";
                cin >> coord;
                informacion(coord);//Muestra la info en pantalla
                break;

            case 5://Salir del programa
                cout << "Saliendo ..." << endl;
                salir();
                return 0; //Finaliza luego de liberar memoria

            default://este default es solo para evitar errores
                cout << "Opcion invalida. Intente de nuevo." << endl;
                salir();
                return 0;//De igual manera se liberar memoria POR SI ACASO uno nunca sabe
        }
    }
}// :v