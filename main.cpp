// QUINTA PARTE: EL CONTROLADOR PRINCIPAL (MAIN)
// ESTE ARCHIVO ES EL "DIRECTOR DE ORQUESTA" DEL PROYECTO.
// SE ENCARGA DE UNIR TODAS LAS PIEZAS: LOGICA, VISTA Y CONTROL.

// =========================================================
// SECCION DE INCLUDES
// =========================================================

// LIBRERIAS ESTANDAR DE C++ Y WINDOWS
#include <iostream>
#include <windows.h> // NECESARIA PARA MANIPULAR LA CONSOLA (COORDENADAS, COLORES, CURSOR)
#include <ctime>     // NECESARIA PARA MANEJAR EL TIEMPO (CLOCK, TIME) Y CREAR EL CRONOMETRO
#include <stdlib.h>  // NECESARIA PARA GENERAR NUMEROS ALEATORIOS (RAND, SRAND)

// LIBRERIAS PROPIAS DEL PROYECTO (MODULOS)
// AQUI SE VE LA IMPORTANCIA DE LA MODULARIZACION:
// EL MAIN NO NECESITA SABER COMO SE DIBUJA UN MARCO O COMO SE MUEVE LA SERPIENTE
// SOLO NECESITA LLAMAR A LAS FUNCIONES QUE YA CREAMOS.
#include "Interfaz.h"   // FUNCIONES VISUALES (MARCOS, GOTOXY)
#include "Estructuras.h"// DEFINICION DE NODO Y DIRECCIONES
#include "Snake.h"      // CLASE PADRE (BASE)
#include "Jugadores.h"  // CLASES HIJAS (JUGADOR Y BOT)
#include "Mecanicas.h"  // LOGICA DE MOVIMIENTO (FUNCION AMIGA)

using namespace std;

// =========================================================
// VARIABLES GLOBALES
// =========================================================
// ESTAS VARIABLES DEBEN SER ACCESIBLES POR VARIAS FUNCIONES (GENERAR Y DETECTAR COLISION)
// POR ESO SE DECLARAN FUERA DEL MAIN.
int comidaX, comidaY;

// =========================================================
// FUNCIONES AUXILIARES
// =========================================================

// FUNCION: GENERAR COMIDA
// PROPOSITO: CALCULAR UNA POSICION ALEATORIA DENTRO DEL MARCO Y DIBUJARLA
// MATEMATICAMENTE: USAMOS ARITMETICA MODULAR (%) PARA LIMITAR EL RANGO DE LOS NUMEROS ALEATORIOS
void generarComida() {
    // FORMULA: (rand() % RANGO) + INICIO
    // (rand() % 70) GENERA UN NUMERO ENTRE 0 Y 69. AL SUMARLE 5, OBTENEMOS [5, 74]
    // ESTO ASEGURA QUE LA COMIDA NO APAREZCA SOBRE LAS PAREDES DEL MARCO
    comidaX = (rand() % 70) + 5; 
    comidaY = (rand() % 15) + 5; 
    
    gotoxy(comidaX, comidaY); // MOVEMOS EL CURSOR A LA POSICION CALCULADA
    cambiarColor(ROJO);       // CAMBIAMOS EL COLOR A ROJO PARA QUE PAREZCA UNA MANZANA
    printf("%c", 254);        // IMPRIMIMOS EL CARACTER ASCII 254 (CUADRADO PEQUEÑO)
}

// FUNCION: MOSTRAR MENU
// PROPOSITO: DIBUJAR LA PANTALLA DE INICIO Y CAPTURAR LA ELECCION DEL USUARIO
// ESTA FUNCION GESTIONA LA PRIMERA INTERACCION CON EL USUARIO (UI)
int mostrarMenu() {
    system("cls"); // LIMPIAMOS LA PANTALLA COMPLETAMENTE PARA DIBUJAR EL MENU DESDE CERO
    cambiarColor(BLANCO); 
    
    // DIBUJAMOS UN MARCO ESTETICO PARA EL MENU
    dibujarMarco(15, 4, 65, 18); 
    
    // COLOCAMOS LOS TEXTOS DE LAS OPCIONES EN COORDENADAS ESPECIFICAS
    gotoxy(32, 6); cout << "=== SNAKE POO ==="; 
    gotoxy(20, 8); cout << "1. Solo (Puntuacion)";
    gotoxy(20, 9); cout << "2. Humano vs CPU (1 Minuto)";
    gotoxy(20, 10); cout << "3. PvP Local (1 Minuto)";
    gotoxy(20, 11); cout << "4. Salir";
    
    // INSTRUCCIONES DE CONTROLES
    // ES IMPORTANTE GUIAR AL USUARIO SOBRE COMO JUGAR ANTES DE EMPEZAR
    gotoxy(20, 13); cout << "--- CONTROLES ---";
    cambiarColor(VERDE); gotoxy(20, 14); cout << "J1: Flechas | Poder: ESPACIO";
    cambiarColor(ROJO);  gotoxy(20, 15); cout << "J2: W,A,S,D | Poder: TECLA 'Q'";
    
    cambiarColor(BLANCO); gotoxy(25, 17); cout << "Opcion: ";
    
    int op; cin >> op; // LEEMOS LA OPCION SELECCIONADA POR EL USUARIO
    return op;         // RETORNAMOS LA OPCION AL MAIN PARA QUE TOME DECISIONES
}

// FUNCION: ACTUALIZAR MARCADOR
// PROPOSITO: MOSTRAR EN TIEMPO REAL LOS PUNTOS Y EL TIEMPO RESTANTE
// RECIBE EL MODO DE JUEGO PARA SABER QUE INFORMACION MOSTRAR
void actualizarMarcador(int modo, int tiempoRestante, int score1, int score2) {
    cambiarColor(BLANCO); 

    if (modo == 1) {
        // SI ES MODO SOLITARIO, SOLO NOS INTERESA MOSTRAR LOS PUNTOS DEL JUGADOR
        gotoxy(30, 1); 
        cout << "Puntuacion: " << score1 << "   ";
    } else {
        // SI ES MODO VS (CONTRA BOT O HUMANO), NECESITAMOS MAS INFORMACION
        gotoxy(5, 1); cout << "J1 (Verde): " << score1 << "  ";
        
        // LOGICA DE ALERTA VISUAL:
        // SI QUEDAN MENOS DE 10 SEGUNDOS, EL TIEMPO SE PONE EN ROJO PARA DAR TENSION
        gotoxy(35, 1); 
        if(tiempoRestante < 10) cambiarColor(ROJO);
        cout << "TIEMPO: " << tiempoRestante << "s  ";
        
        cambiarColor(BLANCO);
        gotoxy(60, 1); cout << "Rival: " << score2 << "  ";
    }
}

// =========================================================
// FUNCION PRINCIPAL (MAIN)
// PUNTO DE ENTRADA DEL PROGRAMA
// =========================================================
int main() {
    // INICIALIZAMOS LA SEMILLA ALEATORIA CON EL TIEMPO ACTUAL
    // SI NO HACEMOS ESTO, RAND() GENERARIA SIEMPRE LA MISMA SECUENCIA DE NUMEROS
    // Y LA COMIDA APARECERIA SIEMPRE EN LOS MISMOS LUGARES
    srand(time(NULL)); 
    ocultarCursor(); // LLAMAMOS A NUESTRA FUNCION DE INTERFAZ PARA QUE EL CURSOR NO PARPADEE
    
    // PASO 1: MOSTRAR MENU Y OBTENER MODO DE JUEGO
    int modo = mostrarMenu(); 
    if (modo == 4) return 0; // SI EL USUARIO ELIGE SALIR, TERMINAMOS EL PROGRAMA (RETURN 0)

    // PASO 2: PREPARAR EL TABLERO DE JUEGO
    system("cls"); // LIMPIAMOS EL MENU DE LA PANTALLA
    dibujarMarco(2, 2, 78, 23); // DIBUJAMOS LA CANCHA DE JUEGO
    generarComida(); // GENERAMOS LA PRIMERA PIEZA DE COMIDA

    // PASO 3: CREACION DE OBJETOS
    // AQUI APLICAMOS LA TEORIA DE POO (INSTANCIACION)
    
    // EL JUGADOR 1 ES OBLIGATORIO EN TODOS LOS MODOS, ASI QUE LO INSTANCIAMOS ESTATICAMENTE
    // EN LA PILA (STACK)
    Jugador p1(10, 10, VERDE, FLECHAS); 
    
    // EL RIVAL ES OPCIONAL Y SU TIPO PUEDE VARIAR (BOT O HUMANO)
    // POR ESO USAMOS PUNTEROS E INICIALIZAMOS EN NULLPTR (BUENA PRACTICA DE C++)
    Bot* bot = nullptr; 
    Jugador* p2 = nullptr;

    // AQUI APLICAMOS GESTION DE MEMORIA DINAMICA (HEAP)
    // USAMOS 'NEW' PORQUE SOLO QUEREMOS CREAR EL OBJETO NECESARIO SEGUN EL MODO
    if (modo == 2) bot = new Bot(60, 15, CYAN);
    if (modo == 3) p2 = new Jugador(60, 15, ROJO, WASD);

    // PASO 4: VARIABLES DE CONTROL DE TIEMPO (ASINCRONO)
    // CADA ENTIDAD TIENE SU PROPIO "RELOJ" PARA MOVERSE INDEPENDIENTEMENTE
    // ESTO PERMITE QUE UNO VAYA RAPIDO (SUPER PODER) Y EL OTRO LENTO AL MISMO TIEMPO
    clock_t tP1 = clock();
    clock_t tRival = clock();
    
    // VARIABLES PARA EL CRONOMETRO GLOBAL DE LA PARTIDA (DURACION FIJA DE 60s)
    clock_t inicioPartida = clock(); 
    int duracionPartida = 60; 

    // =========================================================
    // BUCLE PRINCIPAL DEL JUEGO (GAME LOOP)
    // ESTE WHILE ES EL CORAZON DEL JUEGO, SE EJECUTA CONTINUAMENTE
    // HASTA QUE ALGUIEN PIERDA O SE ACABE EL TIEMPO
    // =========================================================
    while (true) {
        
        // --- A. LOGICA DEL CRONOMETRO ---
        // CALCULAMOS EL TIEMPO TRANSCURRIDO RESTANDO EL TIEMPO ACTUAL MENOS EL INICIAL
        // DIVIDIMOS ENTRE 1000 PORQUE CLOCK() DEVUELVE MILISEGUNDOS
        int segundosTranscurridos = (clock() - inicioPartida) / 1000;
        int tiempoRestante = duracionPartida - segundosTranscurridos;

        // --- B. ACTUALIZAR INTERFAZ ---
        // DETERMINAMOS EL PUNTAJE DEL RIVAL USANDO PUNTEROS
        int scoreRival = 0;
        // USAMOS EL OPERADOR FLECHA (->) PORQUE BOT Y P2 SON PUNTEROS
        if (bot) scoreRival = bot->getPuntos(); 
        if (p2) scoreRival = p2->getPuntos();
        
        actualizarMarcador(modo, tiempoRestante, p1.getPuntos(), scoreRival);

        // --- C. VERIFICAR SI EL TIEMPO SE ACABO (SOLO EN MODOS VS) ---
        if (modo != 1 && tiempoRestante <= 0) {
            gotoxy(30, 12); cambiarColor(AMARILLO);
            cout << "!!! TIEMPO TERMINADO !!!";
            Sleep(1000); // HACEMOS UNA PAUSA DRAMATICA DE 1 SEGUNDO
            
            // LOGICA MATEMATICA PARA DECIDIR QUIEN GANO COMPARANDO PUNTOS
            gotoxy(28, 14);
            if (p1.getPuntos() > scoreRival) {
                cambiarColor(VERDE); cout << "  GANADOR: JUGADOR 1  ";
            } else if (scoreRival > p1.getPuntos()) {
                if(modo == 2) { cambiarColor(CYAN); cout << "  GANADOR: BOT (CPU)  "; }
                else { cambiarColor(ROJO); cout << "  GANADOR: JUGADOR 2  "; }
            } else {
                cambiarColor(BLANCO); cout << "     !!! EMPATE !!!     ";
            }
            break; // ROMPEMOS EL BUCLE (BREAK) PARA SALIR DEL JUEGO
        }

        // --- D. LECTURA DE TECLADO CENTRALIZADA ---
        // ESTO EVITA CONFLICTOS DE LECTURA ENTRE DOS JUGADORES
        int tecla = 0;
        if (_kbhit()) { // _KBHIT DETECTA SI ALGUIEN PRESIONO UNA TECLA SIN DETENER EL JUEGO
            tecla = _getch(); // LEEMOS LA TECLA
            if (tecla == 224) tecla = _getch(); // CORRECCION ESPECIAL PARA FLECHAS EN WINDOWS
        }

        // =================================================
        // LOGICA DEL JUGADOR 1 (SIEMPRE ACTIVO)
        // =================================================
        p1.elegirDireccion(tecla); // PASAMOS LA TECLA PARA QUE LA CLASE JUGADOR DECIDA SI ES PARA EL
        
        // CONTROL DE VELOCIDAD:
        // SOLO MOVEMOS AL JUGADOR SI HA PASADO SUFIENTE TIEMPO (DEFINIDO POR SU VELOCIDAD)
        if (clock() - tP1 > p1.getVelocidad()) {
            p1.borrar();        // 1. BORRAMOS LA POSICION ANTERIOR (VISUAL)
            movimiento(&p1);    // 2. CALCULAMOS LA NUEVA POSICION (LOGICA - FUNCION AMIGA)
            p1.dibujar();       // 3. DIBUJAMOS LA NUEVA POSICION (VISUAL)
            
            // DETECCION DE COLISION CON LA COMIDA
            if (p1.getCabeza()->x == comidaX && p1.getCabeza()->y == comidaY) {
                p1.crecer();     // LA SERPIENTE CRECE Y GANA PUNTOS
                generarComida(); // LA COMIDA APARECE EN OTRO LUGAR
            }
            tP1 = clock(); // REINICIAMOS EL CRONOMETRO DE ESTE JUGADOR
        }

        // =================================================
        // LOGICA DEL RIVAL (POLIMORFISMO EN ACCION)
        // =================================================
        
        // CASO 1: EL RIVAL ES UN BOT (IA)
        if (modo == 2 && bot != nullptr) {
            bot->setMeta(comidaX, comidaY); // LE DECIMOS AL BOT DONDE ESTA SU OBJETIVO
            bot->elegirDireccion();         // LA IA CALCULA SU RUTA
            
            if (clock() - tRival > bot->getVelocidad()) {
                bot->borrar(); movimiento(bot); bot->dibujar();
                
                // SI EL BOT COME
                if (bot->getCabeza()->x == comidaX && bot->getCabeza()->y == comidaY) {
                    bot->crecer(); generarComida();
                }
                
                // REGLA ESPECIAL DEL BOT: 
                // SI CHOCA CONTRA LA PARED, NO PIERDE, SE TELETRANSPORTA
                // ESTO ES UN "TRUCO" PARA QUE LA IA NO ROMPA EL JUEGO SI SE EQUIVOCA
                if (bot->getCabeza()->x <= 2 || bot->getCabeza()->x >= 78 || bot->getCabeza()->y <= 2 || bot->getCabeza()->y >= 23) {
                    bot->borrar(); 
                    bot->getCabeza()->x = 60; // REAPARECE EN ZONA SEGURA
                    bot->getCabeza()->y = 15;
                }
                tRival = clock();
            }
        } 
        
        // CASO 2: EL RIVAL ES OTRO HUMANO (JUGADOR 2)
        else if (modo == 3 && p2 != nullptr) {
            p2->elegirDireccion(tecla); // EL JUGADOR 2 RECIBE LA MISMA TECLA PERO FILTRA POR WASD
            
            if (clock() - tRival > p2->getVelocidad()) {
                p2->borrar(); movimiento(p2); p2->dibujar(); // AL USAR PUNTERO USAMOS FLECHA ->
                
                if (p2->getCabeza()->x == comidaX && p2->getCabeza()->y == comidaY) {
                    p2->crecer(); generarComida();
                }
                
                // EL JUGADOR 2 SI PIERDE SI CHOCA CONTRA LAS PAREDES
                if (p2->getCabeza()->x <= 2 || p2->getCabeza()->x >= 78 || p2->getCabeza()->y <= 2 || p2->getCabeza()->y >= 23) {
                    gotoxy(30, 12); cambiarColor(ROJO); cout << " GANA JUGADOR 1 (POR CHOQUE) ";
                    break; // TERMINA EL JUEGO
                }
                tRival = clock();
            }
        }

        // =================================================
        // VERIFICACION DE DERROTA DEL JUGADOR 1 (GLOBAL)
        // =================================================
        // SI LA CABEZA DEL J1 TOCA LOS LIMITES DEL MARCO
        if (p1.getCabeza()->x <= 2 || p1.getCabeza()->x >= 78 || p1.getCabeza()->y <= 2 || p1.getCabeza()->y >= 23) {
            gotoxy(30, 12); cambiarColor(ROJO);
            if (modo != 1) cout << " GANA RIVAL (POR CHOQUE) ";
            else cout << " GAME OVER ";
            break; // TERMINA EL JUEGO
        }
        
        // PEQUEÑA PAUSA PARA LIBERAR LA CPU Y NO SATURAR EL PROCESADOR
        Sleep(10);
        
    } // FIN DEL WHILE INFINITO

    // =================================================
    // LIMPIEZA DE MEMORIA (GARBAGE COLLECTION MANUAL)
    // =================================================
    // EN C++, SI USAMOS 'NEW', TENEMOS LA RESPONSABILIDAD DE USAR 'DELETE'
    // PARA LIBERAR LA MEMORIA QUE PEDIMOS AL SISTEMA OPERATIVO.
    if (bot) delete bot;
    if (p2) delete p2;
    
    // PAUSA FINAL PARA QUE EL USUARIO VEA QUIEN GANO ANTES DE CERRAR LA VENTANA
    gotoxy(0, 24); system("pause");
    return 0;
}