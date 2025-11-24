// TERCERA PARTE 
#ifndef JUGADORES_H
#define JUGADORES_H
//INCLUIMOS LA CLASE SNAKE PARA HEREDAR DE ELLA Y ACCEDER A SUS ATRIBUTOS Y METODOS
#include "Snake.h"

// Definimos los tipos de controles
enum TipoControl { FLECHAS, WASD };

// ==========================================
// CLASE JUGADOR (Controlado por Humano)
// ==========================================

//JUGADOR HEREDA DE SNAKE
// PERO APARTE SE VUELVE UNA CLASE ESPECIALIZADA
// AL IMPLEMENTAR SUS PROPIOS METODOS Y ATRIBUTOS
class Jugador : public Snake {
private:
    TipoControl controles; // Para saber qué teclas usar

public:
    // CONSTRUCTOR
    // INICIALIZA LA SERPIENTE LLAMANDO AL CONSTRUCTOR DE SNAKE DE LA CLASE BASE SNAKE
    // Y ASIGNA EL TIPO DE CONTROLES DEFINIDO EN EL ENUM TIPO CONTROL
    // RECIBE LA POSICION INICIAL (X,Y), COLOR Y TIPO DE CONTROLES
    Jugador(int x, int y, int color, TipoControl tipo) : Snake(x, y, color) {
        this->controles = tipo;
    }

    // AQUI SE APLICA LA SOBREESCRITURA DEL METODO ELEGIRDIRECCION
    // ESTE METODO ES VIRTUAL PURA EN LA CLASE BASE SNAKE
    //ESTO ES POLIMORFISMO YA QUE CADA TIPO DE SNAKE (JUGADOR O BOT)
    // IMPLEMENTA SU PROPIA VERSION DE ELEGIRDIRECCION
    // EL JUGADOR LO HARA MANUALMENTE MEDIANTE TECLAS
    // EL BOT LO HARA AUTOMATICAMENTE MEDIANTE IA
    void elegirDireccion(int tecla = 0) override {
        
        // SE VERIFICA SI SE PRESIONO ALGUNA TECLA
        // SI NO SE PRESIONO NINGUNA TECLA, LA FUNCION RETORNA
        if (tecla == 0) return;

        //SI SE PRESIONO UNA TECLA, VERIFICAMOS EL TIPO DE CONTROLES
        // Y ACTUALIZAMOS LA DIRECCION SEGUN LA TECLA PRESIONADA
        if (controles == FLECHAS) {
            // OCUPAMOS EL ASCII DE LAS TECLAS PARA EVITAR ERRORES
            // ACTIVAR PODER: BARRA ESPACIADORA (ASCII 32)
            if (tecla == 32) {
                (*this) += 40; // SI SE PRESIONA LA BARRA ESPACIADORA, ACTIVAMOS EL SUPER PODER
                // USAMOS LA SOBRECARGA DEL OPERADOR += DEFINIDA EN SNAKE
                // PARA AUMENTAR LA VELOCIDAD DE LA SERPIENTE TEMPORALMENTE
                // PASANDOLE 40 COMO INCREMENTO DE VELOCIDAD
            }
            
            // MOVIMIENTO CON TECLAS DE FLECHAS BAJO ASCII
            // ASI NO HACEMOS CONVERSIONES INNECESARIAS
            // NI DOBLES VERIFICACIONES
            if (tecla == 72 && direccion != ABAJO) direccion = ARRIBA;
            if (tecla == 80 && direccion != ARRIBA) direccion = ABAJO;
            if (tecla == 75 && direccion != DERECHA) direccion = IZQUIERDA;
            if (tecla == 77 && direccion != IZQUIERDA) direccion = DERECHA;
        }
        
        // --- LÓGICA PARA JUGADOR CON WASD (P2) ---
        // SIMILAR A LA ANTERIOR PERO CON OTRAS TECLAS
        // AQUI ACEPTAMOS MAYUSCULAS Y MINUSCULAS
        // SE PUEDE HACER BAJO LOS CODIGOS ASCII SI SE DESEA
        // PERO PARA SIMPLICIDAD USAMOS LOS CARACTERES DIRECTAMENTE
        else if (controles == WASD) {
            // ACTIVAR PODER: TECLA 'Q' o TAB (9)
            if (tecla == 'q' || tecla == 'Q') {
                (*this) += 40; // //NUEVAMENTE ACTIVAMOS EL SUPER PODER
                // USAMOS LA SOBRECARGA DEL OPERADOR += DEFINIDA EN SNAKE
                // PARA AUMENTAR LA VELOCIDAD DE LA SERPIENTE TEMPORALMENTE
                // PASANDOLE 40 COMO INCREMENTO DE VELOCIDAD
                // SI LO VEMOS DESDE UNA PERSPECTIVA BASADA EN POO
                // ESTO ES UN TIPO DE HERENCIA POLIMORFICA
            }

            // LA MISMA LOGICA DE MOVIMIENTO PERO CON LAS TECLAS WASD
            if ((tecla == 'w' || tecla == 'W') && direccion != ABAJO) direccion = ARRIBA;
            if ((tecla == 's' || tecla == 'S') && direccion != ARRIBA) direccion = ABAJO;
            if ((tecla == 'a' || tecla == 'A') && direccion != DERECHA) direccion = IZQUIERDA;
            if ((tecla == 'd' || tecla == 'D') && direccion != IZQUIERDA) direccion = DERECHA;
        }
    }
};

// ==========================================
// CLASE BOT (IA)
// ==========================================

// BOT HEREDA DE SNAKE
// PERO APARTE SE VUELVE UNA CLASE ESPECIALIZADA
// AL IMPLEMENTAR SUS PROPIOS METODOS Y ATRIBUTOS
// EL BOT SIMULA UNA IA BASICA QUE PERSEGUIRA LA COMIDA

class Bot : public Snake {
private:
// POSICION META (COMIDA)
//AQUI ES DONDE SE VUELVE UNA CLASE ESPECIALIZADA 
// YA QUE AGREGA UN ATRIBUTO NUEVO QUE NO ESTA EN SNAKE
    int metaX, metaY;

public:
// CONSTRUCTOR
// INICIALIZA LA SERPIENTE LLAMANDO AL CONSTRUCTOR DE SNAKE DE LA CLASE BASE SNAKE
// Y ASIGNA UNA POSICION META INICIAL (0,0) QUE LUEGO SE ACTUALIZARA
    Bot(int x, int y, int color) : Snake(x, y, color) {
        metaX = 10; metaY = 10;
    }

    // METODO PARA ACTUALIZAR LA POSICION META (COMIDA)
    // ESTE METODO ES ESENCIAL PARA QUE EL BOT PUEDA PERSEGUIR LA COMIDA
    // YA QUE CADA VEZ QUE LA COMIDA CAMBIA DE POSICION
    // DEBEMOS ACTUALIZAR LA POSICION META DEL BOT
    // ESTO SE HACE DESDE EL MAIN CUANDO SE GENERA NUEVA COMIDA
    // ASI EL BOT SIEMPRE SABE DONDE ESTA LA COMIDA
    void setMeta(int x, int y) { metaX = x; metaY = y; }

    // El BOT INGNORARA EL PARAMETRO TECLA
    // YA QUE SU MOVIMIENTO ES AUTOMATICO
    // AQUI SE APLICA LA SOBRECARGA DEL METODO ELEGIRDIRECCION
    // ESTE METODO ES VIRTUAL PURA EN LA CLASE BASE SNAKE
    //ESTO ES POLIMORFISMO YA QUE CADA TIPO DE SNAKE (JUGADOR O BOT)
    // IMPLEMENTA SU PROPIA VERSION DE ELEGIRDIRECCION
    void elegirDireccion(int tecla = 0) override {
        (void)tecla; // Evitar advertencia de variable no usada
        if (cabeza->x < metaX && direccion != IZQUIERDA) direccion = DERECHA;
        else if (cabeza->x > metaX && direccion != DERECHA) direccion = IZQUIERDA;
        else if (cabeza->y < metaY && direccion != ARRIBA) direccion = ABAJO;
        else if (cabeza->y > metaY && direccion != ABAJO) direccion = ARRIBA;
    }
};

#endif