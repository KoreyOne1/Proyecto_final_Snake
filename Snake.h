// SEGUNDA PARTE
#ifndef SNAKE_H
#define SNAKE_H

//INCLUIMOS LAS LIBRERIAS QUE CREAMOS PARA USARLAS EN LA CLASE SNAKE
//INCLUIMOS ESTRUCTURAS PARA USAR NODOS Y DIRECCIONES
//INCLUIMOS INTERFAZ PARA USAR FUNCIONES DE CONSOLA COMO GOTXY Y CAMBIAR COLOR
#include "Estructuras.h"
#include "Interfaz.h"
//INCLUIMOS LIBRERIAS ESTANDAR NECESARIAS
// INCLUIMOS CONIO.H PARA ENTRADA DE TECLADO
// INCLUIMOS CTIME PARA MANEJAR TIEMPOS Y RELOJES
#include <conio.h>
#include <ctime>
using namespace std; // USAMOS EL NAMESPACE ESTANDAR PARA EVITAR PONER std:: CADA VEZ

//DEFINIMOS LA CLASE SNAKE QUE SERA LA CLASE BASE PARA JUGADOR Y BOT
// LA CLASE SNAKE MANEJA LA LOGICA COMUN DE AMBOS TIPOS DE SNAKE
// COMO EL MOVIMIENTO, DIBUJAR, CRECER, PUNTOS, VELOCIDAD Y EL SUPER PODER
class Snake {
    protected:
    //OCUPAMOS NODO* PARA LA CABEZA DE LA SERPIENTE DE LA LIBRERIA ESTRUCTURAS.H
    // CADA SERPIENTE TENDRA UNA LISTA ENLAZADA DE NODOS QUE REPRESENTAN SU CUERPO
    // IMPORTANTE RESALTAR QUE NODO ES UNA ESTRUCTURA NO UNA CLASE
    // ESTA ES UNA RELACION DE COMPOSICION YA QUE LA CLASE SNAKE CONTIENE NODOS
    // QUE SON PARTE INTEGRAL DE ELLA Y NO PUEDEN EXISTIR POR SI SOLOS
        Nodo* cabeza; 
        //OCUPAMOS DIRECCION DE LA LIBRERIA ESTRUCTURAS.H 
        // IMPORTANTE RESALTAR QUE DIRECCION ES UN ENUM NO UNA CLASE
        // EA ES UNA RELACION DE COMPOSICION YA QUE LA CLASE SNAKE CONTIENE 
        // UNA DIRECCION QUE ES PARTE INTEGRAL DE ELLA Y NO PUEDE EXISTIR POR SI SOLA
        Direccion direccion; 
        
        //ATRIBUTOS PROPIOS DE LA SERPIENTE
        int colorCuerpo; //COLOR DEL CUERPO DE LA SERPIENTE PARA CADA TIPO DE JUGADOR
        int colorOriginal; //COLOR ORIGINAL PARA RESTAURAR DESPUES DEL SUPER PODER
        int velocidad; //TIEMPO DE ESPERA (MS) NUMERO MENOR ES MAS RAPIDO
        int puntos; //PUNTOS DEL JUGADOR
        //ATRIBUTOS PARA EL MODO SUPER PODER
        bool modoSuperPoder; //INDICA SI LA SERPIENTE ESTA EN MODO SUPER PODER
        clock_t tiempoInicioSuperPoder; //TIEMPO DE INICIO DEL MODO SUPER PODER

    public:
        //CONSTRUCTOR   
        // INICIALIZA LA SERPIENTE CON POSICION INICIAL (x,y), COLOR Y PUNTOS INICIALES
        // CREA LA CABEZA Y DOS NODOS INICIALES DEL CUERPO
        // LA SERPIENTE SIEMPRE EMPEZARA CON TRES PARTES (CABEZA + 2 CUERPO)
        Snake(int x, int y, int colorCuerpo, int puntos =0){
            this->colorCuerpo = colorCuerpo;//ASIGNAMOS EL COLOR DEL CUERPO
            this->colorOriginal = colorCuerpo; //GUARDAMOS EL COLOR ORIGINAL
            this-> direccion = DERECHA; //DIRECCION INICIAL HACIA LA DERECHA
            this->velocidad = 100; //VELOCIDAD INICIAL
            this->modoSuperPoder = false; //INICIALMENTE NO ESTA EN MODO SUPER PODER
            this->puntos = puntos; // PUNTOS INICIALES
            //CREAMOS LA CABEZA DE LA SERPIENTE
            this->cabeza = new Nodo(x, y);

            //AGREGAMOS DOS NODOS AL CUERPO INICIAL DE LA SERPIENTE PARA QUE NO NAZACA SIENDO SOLO LA CABEZA
            Nodo* cuerpo1 = new Nodo(x-1, y); //PRIMER PEDAZO DEL CUERPO
            Nodo* cuerpo2 = new Nodo(x-2, y); //SEGUNDO PEDAZO DEL CUERPO
            cabeza->sig =cuerpo1; //LA CABEZA APUNTA AL PRIMER PEDAZO DEL CUERPO
            cuerpo1->sig = cuerpo2; //EL PRIMER PEDAZO DEL CUERPO APUNTA AL SEGUNDO PEDAZO
            cuerpo2->sig = nullptr; //EL ULTIMO PEDAZO APUNTA A NULO
            
        }

        //DESTRUCTOR
        // HACEMOS USO DE UN DESTRUCTOR VIRTUAL PARA QUE CUANDO SE DESTRUYA UN OBJETO DERIVADO DE SNAKE 
        // LIBEREMOS MEMORIA CORRECTAMENTE
        // AL DESTRUIR LA SERPIENTE, DEBEMOS RECORRER LA LISTA Y ELIMINAR CADA NODO PARA EVITAR FUGAS DE MEMORIA
        // Y DEJAR BASURA EN LA MEMORIA RAM
        virtual ~Snake(){
            Nodo* aux = cabeza; //aux APUNTA A LA CABEZA 
            while(aux != nullptr){ //MIENTRAS AUX NO SEA NULO
                Nodo* siguiente = aux->sig; //GUARDAMOS EL SIGUIENTE NODO ANTES DE ELIMINAR
                delete aux; //ELIMINAMOS EL NODO ACTUAL
                aux = siguiente; //AVANZAMOS AL SIGUIENTE NODO
            }
        }

        //METODO VIRTUALE PURO
        //OBLIGA A QUE JUGADOR Y BOT TENGAN SU PROPIA VERSION DE ELEGIR DIRECCION
        // LA DIFERENCIA ES QUE EL JUGADOR LO HARA MANUALMENTE Y EL BOT AUTOMATICAMENTE
        //SI ES 0 POR DEFECTO ES QUE NADIE PRESIONO NADA O ES EL BOT
        virtual void elegirDireccion(int =0)=0;
        
        // METODOS COMUNES
        void dibujar(){
            //CAMCIARCOLOR ES UNA FUNCION DE INTERFAZ.H QUE CAMBIA EL COLOR DE DIBUJO EN LA CONSOLA
            //MIENTRAS QUE COLORCUERPO ES EL COLOR ASIGNADO A LA SERPIENTE EN EL CONSTRUCTOR 
            // DE LA CLASE SNAKE.
            cambiarColor(colorCuerpo);
            // VOLVEMOS HACER USO DE NODO DE ESTRUCTURAS.H PARA RECORRER LA LISTA
            // BAJO EL PUNTERO AUX QUE INICIA EN LA CABEZA
            Nodo* aux = cabeza;
            //RECORREMOS LA LISTA HASTA QUE AUX SEA NULO
            while(aux != nullptr){
                //USAMOS GOTXY DE INTERFAZ.H PARA MOVER EL CURSOR A LA POSICION (X,Y) DEL NODO ACTUAL
                gotoxy(aux->x, aux->y);
                // SI AUX ES LA CABEZA DIBUJAMOS UN CARACTER ESPECIAL
                if (aux == cabeza) 
                printf("%c",254); //DIBUJAMOS LA CABEZA COMO UN CUADRADO SOLIDO
                // SI NO ES LA CABEZA DIBUJAMOS EL CUERPO
                else
                printf("O"); //DIBUJAMOS CADA PARTE DEL CUERPO COMO UNA "O"
                aux = aux->sig;

            }
        }

        //METODO PARA BORRAR LA SERPIENTE DE LA PANTALLA
        // ESTO PARA PODER REDIBUJARLA EN LA NUEVA POSICION DESPUES DE MOVERLA
        // ES DECIR LA SERPIENTE SE BORRA DE SU POSICION ANTERIOR Y SE DIBUJA EN LA NUEVA
        // SI ESTO NO SE HACE, LA SERPIENTE DEJARIA UN RASTRO DETRAS DE ELLA
        void borrar(){ 
            Nodo* aux = cabeza;
            while(aux != nullptr){
                gotoxy(aux->x, aux->y);
                printf(" "); //SOBREESCRIBIMOS LA POSICION CON UN ESPACIO EN BLANCO
                aux = aux->sig;
            }       
        }

        //METODO PARA HACER CRECER LA SERPIENTE
        // CUANDO LA SERPIENTE COME, SE AGREGA UN NUEVO NODO AL FINAL DE LA LISTA
        // ESTO SIMULA QUE LA SERPIENTE CRECE CUANDO COME
        void crecer(){
            Nodo* aux = cabeza;
            while(aux->sig != nullptr){
                aux = aux->sig; //RECORREMOS HASTA EL ULTIMO NODO
            }
            //AGREGAMOS UN NUEVO NODO AL FINAL DE LA SERPIENTE
            aux->sig = new Nodo(aux->x -1, aux->y); //AGREGAMOS EL NUEVO NODO A LA DERECHA DEL ULTIMO NODO
            this->puntos +=10; //CADA VEZ QUE CRECE SUMA 10 PUNTOS
        }

        //SOBRE CARGA DEL OPERADOR += (PARA EL SUPER PODER)
        // DELAY SE REFIERE A LA VELOCIDAD DE LA SERPIENTE 
        // 
        void operator+=(int incremento){
            if (!modoSuperPoder){ //SI NO ESTA EN MODO SUPER PODER
                this->velocidad -= incremento; //MENOS DELAY ES MAS RAPIDO
                if (this->velocidad < 10) this->velocidad = 10; //VELOCIDAD MINIMA
                this->modoSuperPoder = true; //ACTIVAMOS EL MODO TURBO
                // HACEMOS USO DE LA LIBRERIA CTIME PARA OBTENER EL TIEMPO ACTUAL
                //REGISTRAMOS EL TIEMPO DE INICIO DEL MODO TURBO
                this->tiempoInicioSuperPoder = clock(); 
                //CAMBIAMOS EL COLOR DEL CUERPO AL COLOR DEL SUPER PODER
                // AMARILLO DEFINIDO EN INTERFAZ.H
                colorCuerpo = (AMARILLO); 
            }
            
            
        }

        // DECLARACION DE FUNCION AMIGA 
        // ESTA FUNCION ESTA DEFINIDA FUERA DE LA CLASE PERO PUEDE ACCEDER A CABEZA, X, Y.
        // ESTO ES NECESARIO PARA MOVER LA SERPIENTE
        friend void movimiento(Snake* snake1);

        //GETTERS

        // GETTER PARA LA CABEZA NECESARIA EN LA FUNCION DE COLISIONES
        Nodo* getCabeza(){
            return cabeza;
        }

        // GETTER PARA LA VELOCIDAD ACTUAL NECESARIA EN EL HILO PRINCIPAL "MAIN"
        // SE IMPLEMENTA EN JUGADOR Y BOT
        int getVelocidad(){
            return velocidad;
        }
        // GETTER PARA LOS PUNTOS
        // NECESARIO PARA MOSTRARLOS EN PANTALLA SE IMPLEMENTA EN JUGADOR Y BOT
        int getPuntos(){
            return puntos;
        }
};
#endif   