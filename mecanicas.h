//CUARTA PARTE DE PRESENTACION
//AQUI SE IMPLEMENTAN LAS MECANICAS DEL JUEGO
#ifndef MECANICAS_H
#define MECANICAS_H

//INCLUIMOS LA CLASE SNAKE PARA PODER ACCEDER A SUS ATRIBUTOS Y METODOS
#include "Snake.h"

//IMPLEMENTACION DE LA FUNCION AMIGA QUE DEFINIMOS PREVIAMENTE EN LA CLASE SNAKE
// ESTA FUNCION SE ENCARGA DE MOVER LA SERPIENTE SEGUN SU DIRECCION
// ACTUALIZA LAS COORDENADAS DE CADA NODO EN LA LISTA ENLAZADA
void movimiento(Snake* snake){ //RECIBE UN PUNTERO A UN OBJETO DE TIPO SNAKE
    // 1.- PRIMERO GUARDAMOS LA POSICION ANTERIOR DE LA CABEZA
    int prevX = snake->cabeza->x;
    int prevY = snake->cabeza->y;

    // 2.- LUEGO ACTUALIZAMOS LA POSICION DE LA CABEZA SEGUN LA DIRECCION
    int newX = prevX; 
    int newY = prevY;

    //3.-CALCULAMOS LA NUEVA POSICION DE LA CABEZA SEGUN LA DIRECCION
    switch(snake->direccion){
        case ARRIBA: 
            newY--;
            break;
        case ABAJO:
            newY++;
            break;
        case IZQUIERDA:
            newX--;
            break;
        case DERECHA:
            newX++;
            break;
    }

    //4.- MOVEMOS LA CABEZA A LA NUEVA POSICION
    //COMO ES UNA FUNCIÓN AMIGA PODEMOS MODIFICAR snake->cabeza->x DIRECTAMENTE
    snake->cabeza->x = newX;
    snake->cabeza->y = newY;

    /*5.- AHORA DEBEMOS MOVER CADA PARTE DEL CUERPO A LA POSICION DE LA PARTE ANTERIOR
    ES DECIR, CADA NODO DEBE TOMAR LA POSICION DEL NODO QUE LO ADELANTA
    POR EJEMPLO, EL PRIMER NODO DEBE TOMAR LA POSICION DE LA CABEZA
    EL NODO 2 DEBE TOMAR LA POSICION DEL NODO 1, Y ASI SUCESIVAMENTE HASTA EL FINAL DE LA LISTA*/

    Nodo* aux = snake->cabeza->sig; //EMPEZAMOS DESDE EL PRIMER NODO DEL CUERPO
    int tempX, tempY; //VARIABLES TEMPORALES PARA ALMACENAR LA POSICION ANTERIOR

    while(aux != nullptr){
        //GUARDAMOS LA POSICION ACTUAL DEL NODO
        tempX = aux->x;
        tempY = aux->y;

        //ACTUALIZAMOS LA POSICION DEL NODO A LA POSICION ANTERIOR
        aux->x = prevX;
        aux->y = prevY;

        //ACTUALIZAMOS prevX Y prevY A LA POSICION QUE ACABAMOS DE MOVER
        prevX = tempX;
        prevY = tempY;

        //AVANZAMOS AL SIGUIENTE NODO
        aux = aux->sig;
    }

    // AQUI GESTIONAMOS EL MODO SUPER PODER 
    // QUE AUMENTA LA VELOCIDAD DE LA SERPIENTE TEMPORALMENTE "3 SEGUNDOS"
    if (snake -> modoSuperPoder){
        //SI HAN PASADO MAS DE 3 SEGUNDOS(3000 MS)
        if(clock()-snake->tiempoInicioSuperPoder > 3000){
            // DESACTIVAMOS EL MODO SUPER PODER
            snake->modoSuperPoder = false;
            // RESTAURAMOS EL COLOR ORIGINAL
            //DEFINIDO EN EL CONSTRUCTOR DE SNAKE QUE ASIGAMOS MEDIANTE ENUM EN INTERFAZ.H
            // ES DECIR INTERFAZ.H CONTIENE LOS COLORES Y SNAKE USA ESOS COLORES
            // PARA ASIGNAR EL COLOR ORIGINAL DESPUES DEL MODO SUPER PODER
            snake->colorCuerpo = snake->colorOriginal;
            // RESTABLECEMOS LA VELOCIDAD A SU VALOR ORIGINAL
            snake->velocidad = 100; //VELOCIDAD ORIGINAL
        }
    }   
}
#endif // MECANIAS_H