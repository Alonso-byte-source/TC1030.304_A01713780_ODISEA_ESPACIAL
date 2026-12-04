/**
 * Proyecto Odisea Espacial clase BALA
 * Alonso Vega Reséndiz
 * A01713780
 * 03/06/2026
 * version : 1.1
 *
 * La clase BALA representa el proyectil que utilizan la NAVE y el ENEMIGO
 * para hacer daño o destruir asteroides.
 */

#ifndef BALA_H
#define BALA_H

#include "ENTIDAD.h"
#include "CONSOLE.h" // Clase auxiliar

//Declaración de clase BALA que hereda de ENTIDAD
class BALA : public ENTIDAD{
    private:
        int direccion; // Define hacia dónde se mueve la BALA (<0 arriba, >0 abajo)
    public:
        BALA(int, int, int);
        bool fuera();
        // Métodos sobreescritos de la clase ENTIDAD
        void mover() override;
        void pintar() override;
        void borrar() override;
};

/**
 * Constructor de la clase BALA.
 *
 * Crea una BALA en la posición indicada y con la dirección en la que
 * se va a mover.
 *
 * @param int x1: posición inicial en x
 * @param int y1: posición inicial en y
 * @param int direccion1: hacia dónde se moverá la bala (<0 arriba, >0 abajo)
 * @return
 */
BALA::BALA(int x1, int y1, int direccion1): ENTIDAD(x1, y1), direccion(direccion1) {}

/**
 * pintar imprime la BALA en consola.
 *
 * Coloca el cursor en las coordenadas de la BALA e imprime el
 * carácter que la representa.
 *
 * @param
 * @return
 */
void BALA::pintar(){
    gotoxy(x, y); printf("*");
}

/**
 * borrar borra la BALA de la consola.
 *
 * Esta función imprime un espacio en las coordenadas de la BALA.
 *
 * @param
 * @return
 */
void BALA::borrar(){
    gotoxy(x, y); printf(" ");
}

/**
 * mover desplaza la BALA.
 *
 * La BALA se mueve una posición hacia arriba o hacia abajo según su
 * dirección.
 *
 * @param
 * @return
 */
void BALA::mover(){
    borrar();
    if(direccion < 0){
        y--;
    }
    else if(direccion > 0){
        y++;
    }
    pintar();
}

/**
 * fuera detecta si la BALA salió del área de juego.
 *
 * Revisa el límite superior o inferior según la dirección de la BALA.
 *
 * @param
 * @return bool true si la BALA llegó al límite, false en caso contrario
 */
bool BALA::fuera(){
    if(direccion < 0 && y <= 4)
        return true;

    if(direccion > 0 && y >= 24)
        return true;

    return false;
}

#endif
