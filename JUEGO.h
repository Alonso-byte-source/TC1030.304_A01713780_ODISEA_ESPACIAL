/**
 * Proyecto Odisea Espacial clase JUEGO
 * Alonso Vega Reséndiz
 * A01713780
 * 03/06/2026
 * version : 3
 *
 * La clase JUEGO administra la lógica principal del videojuego.
 *
 * Coordina la interacción entre la nave del jugador, el enemigo,
 * los asteroides y las balas. Controla la entrada del usuario,
 * la actualización de estados, las colisiones, la puntuación
 * y el ciclo principal de ejecución de la partida.
 */

#ifndef JUEGO_H
#define JUEGO_H

#include <string>
#include <cstdlib>
#include <ctime>

// Bibliotecas de objetos a usar
#include "DLIST.h"
#include "ENTIDAD.h"
#include "NAVE.h"
#include "ENEMIGO.h"
#include "BALA.h"
#include "ASTEROIDE.h"
#include "CONSOLE.h"

using namespace std;

//Declaración de clase JUEGO
class JUEGO{
        int cont; // Contador para controlar la aparición del enemigo
        int puntos;
        int asteroidesDestruidos; // Estadísticas para el ranking
        int enemigosDerrotados;
        int duracion; // Segundos que duró la partida
        time_t inicio;
        int record; // Mejor puntuación del ranking (para mostrarla en pantalla)
        string nombreRecord;
        bool gameOver;
        NAVE N;
        ENEMIGO E;
        DList<ASTEROIDE*> A; // Asteroides
        DList<BALA*> B;      // Balas del jugador
        DList<BALA*> BE;     // Balas del enemigo
        DList<ENTIDAD*> entidades; // Punteros a la clase abstracta ENTIDAD
        void Input();
        void Update();
        void Render();
        void actualizarBalasJugador();
        void actualizarBalasEnemigo();
        void actualizarAsteroides();
        void colisiones();
    public:
        JUEGO();
        ~JUEGO();
        void iniciar();
        int getPuntos() const;
        int getAsteroides() const;
        int getEnemigos() const;
        int getDuracion() const;
        void setRecord(const string&, int);
};

/**
 * Constructor de la clase JUEGO.
 *
 * Inicializa la nave, el enemigo, el contador, la puntuación y el estado
 * de la partida. También establece la nave como objetivo del enemigo.
 *
 * @param
 * @return
 */
JUEGO::JUEGO() : cont(0), puntos(0), asteroidesDestruidos(0), enemigosDerrotados(0), duracion(0), inicio(0), record(0), nombreRecord(""), gameOver(false), N(37,20,3,3), E(37, 4, 6, true){
    E.setObjetivo(&N);
    entidades.add(&N);
    entidades.add(&E);
}

/**
 * Destructor de la clase JUEGO.
 *
 * Libera la memoria dinámica de asteroides y balas. Primero se libera
 * cada objeto con delete y después se vacían las listas (los nodos).
 *
 * @param
 * @return
 */
JUEGO::~JUEGO() {
	DListIterator<ASTEROIDE*> itA(&A);
	DListIterator<BALA*> itB(&B);
	DListIterator<BALA*> itBE(&BE);

	while (!itA.end()) {
		delete itA();
		++itA;
	}
	while (!itB.end()) {
		delete itB();
		++itB;
	}
	while (!itBE.end()) {
		delete itBE();
		++itBE;
	}
	A.clear();
	B.clear();
	BE.clear();
}

/**
 * iniciar ejecuta una partida.
 *
 * Configura la consola, dibuja los límites, genera los asteroides
 * iniciales y mantiene el ciclo principal mientras la partida continúe.
 *
 * @param
 * @return
 */
void JUEGO::iniciar(){
    srand(time(nullptr)); // Sin esto los "aleatorios" son los mismos en cada partida
    inicio = time(nullptr);
    limpiarPantalla();
    OcultarCursor();
    pintarLimites();
    N.pintar();

    // Crea 3 asteroides y los añade a la lista de asteroides
    for(int i=0; i<3; i++){
        A.add(new ASTEROIDE(rand()%75 + 3, rand()%5 + 4));
    }

    // Ciclo principal del juego
    while(!gameOver){
        Input();  // Lee la entrada del teclado
        Update(); // Actualiza el estado de los objetos
        Render(); // Dibuja los objetos
        SleepMs(30);
    }
    duracion = (int)difftime(time(nullptr), inicio);
}

/**
 * getPuntos regresa la puntuación de la partida.
 *
 * Se utiliza para crear el REGISTRO de la partida.
 *
 * @param
 * @return int puntos
 */
int JUEGO::getPuntos() const{ 
	return puntos; 
}

/**
 * getAsteroides regresa la cantidad de asteroides destruidos.
 *
 * Se utiliza para crear el REGISTRO de la partida.
 *
 * @param
 * @return int asteroides destruidos
 */
int JUEGO::getAsteroides() const{ 
	return asteroidesDestruidos; 
}

/**
 * getEnemigos regresa la cantidad de enemigos derrotados.
 *
 * Se utiliza para crear el REGISTRO de la partida.
 *
 * @param
 * @return int enemigos derrotados
 */
int JUEGO::getEnemigos() const{ 
	return enemigosDerrotados; 
}

/**
 * getDuracion regresa la duración de la partida.
 *
 * Se utiliza para crear el REGISTRO de la partida.
 *
 * @param
 * @return int duración en segundos
 */
int JUEGO::getDuracion() const{ 
	return duracion; 
}

/**
 * setRecord recibe el mejor puntaje del ranking.
 *
 * Guarda el primer lugar de la lista ordenada para mostrarlo durante la
 * partida.
 *
 * @param const string& nombre: nombre del jugador con el récord
 * @param int puntosRecord: puntos del récord
 * @return
 */
void JUEGO::setRecord(const string& nombre, int puntosRecord){
    nombreRecord = nombre;
    record = puntosRecord;
}

/**
 * Input lee la entrada del teclado.
 *
 * Detecta las teclas, mueve la nave y genera balas al disparar.
 *
 * @param
 * @return
 */
void JUEGO::Input(){
    if(!kbhit()) return; // Verifica si se presiono una tecla
    char tecla = getch();
    if(tecla == ' '){
        B.add(new BALA(N.getX() + 2, N.getY() - 1, -1)); // Bala del jugador
    }
    N.setTecla(tecla);
    N.mover();
}

/**
 * Update actualiza el estado de la partida.
 *
 * Actualiza balas, asteroides, colisiones y comportamiento del enemigo,
 * y verifica si el jugador perdió todas sus vidas.
 *
 * @param
 * @return
 */
void JUEGO::Update(){
    // El enemigo aparece cuando cont llega a 20. Se procesa primero para que
    // su bala nueva se mueva una sola vez por frame, como las demás.
    if(cont >= 20 && E.estaVivo()){
        E.mover();
        if(E.puedeDisparar()){
            BE.add(new BALA(E.getX() + 2, E.getY() + ENEMIGO::ALTO, 1)); // Bala del enemigo
        }
    }

    actualizarBalasJugador();
    actualizarBalasEnemigo();
    actualizarAsteroides();
    colisiones();

    N.verificarMuerte();
    if(N.getVida() <= 0){
        gameOver = true;
    }
}

/**
 * Render dibuja los elementos del juego.
 *
 * Imprime el récord, la puntuación, la nave, la salud, el enemigo y los
 * asteroides.
 *
 * @param
 * @return
 */
void JUEGO::Render() {
	DListIterator<ENTIDAD*> itE(&entidades);
	DListIterator<ASTEROIDE*> itA(&A);
	ENTIDAD *e;
	char linea[64];

	// Línea de récord: avisa cuando el jugador supera al primer lugar del ranking
	if (puntos > record)  snprintf(linea, sizeof(linea), "** NUEVO RECORD! **");
	else                 snprintf(linea, sizeof(linea), "Record: %s (%d)", nombreRecord.c_str(), record);
	gotoxy(4,1); printf("%-40s", linea);
	gotoxy(4,2); printf("Puntos %d ", puntos);

	// Pinta las entidades (polimorfismo: cada una llama a su propio pintar)
	while (!itE.end()) {
		e = itE();
		// Verifica si la entidad es el enemigo
		if (e == &E) {
			if (cont >= 20 && E.estaVivo())
				e->pintar();
		} else {
			e->pintar();
		}
		++itE;
	}
	N.pintarSalud();

	// Pinta los asteroides
	while (!itA.end()) {
		itA()->pintar();
		++itA;
	}
}

/**
 * actualizarAsteroides actualiza los asteroides.
 *
 * Mueve cada asteroide y revisa si choca con la nave.
 *
 * @param
 * @return
 */
void JUEGO::actualizarAsteroides() {
	DListIterator<ASTEROIDE*> itA(&A);
	ASTEROIDE *a;

	while (!itA.end()) {
		a = itA();
		a->mover();
		a->choque(N);
		++itA;
	}
}

/**
 * actualizarBalasJugador actualiza las balas del jugador.
 *
 * Mueve las balas y elimina las que salen del área de juego.
 *
 * @param
 * @return
 */
void JUEGO::actualizarBalasJugador() {
	DListIterator<BALA*> itB(&B);
	BALA *b;

	while (!itB.end()) {
		b = itB();
		b->mover();

		if (b->fuera()) {
			gotoxy(b->getX(), b->getY()); printf(" ");
			delete b;             // Se libera la BALA
			B.removeCurrent(itB); // Se quita el nodo; el iterador pasa al siguiente
		} else {
			++itB;
		}
	}
}

/**
 * actualizarBalasEnemigo actualiza las balas del enemigo.
 *
 * Mueve las balas, detecta impactos contra la nave y elimina las que
 * salen de la pantalla o impactan.
 *
 * @param
 * @return
 */
void JUEGO::actualizarBalasEnemigo() {
	DListIterator<BALA*> itBE(&BE);
	BALA *b;
	bool borrar;

	while (!itBE.end()) {
		b = itBE();
		b->mover();
		borrar = false;
		if (b->fuera()) {
			gotoxy(b->getX(), b->getY()); printf(" ");
			borrar = true;
		} else if (b->getX() >= N.getX() && b->getX() < N.getX() + NAVE::ANCHO &&
				b->getY() >= N.getY() && b->getY() < N.getY() + NAVE::ALTO) {
			N.recibirDanio();
			borrar = true;
		}
		if (borrar) {
			delete b;
			BE.removeCurrent(itBE);
		} else {
			++itBE;
		}
	}
}

/**
 * colisiones detecta los choques de las balas del jugador.
 *
 * Revisa choques entre balas y asteroides, y entre balas y enemigo.
 * Actualiza la puntuación y elimina los objetos destruidos.
 *
 * @param
 * @return
 */
void JUEGO::colisiones() {
	DListIterator<ASTEROIDE*> itA(&A);
	DListIterator<BALA*> itB(&B);
	ASTEROIDE *a;
	BALA *b;
	bool eliminado;

	while (!itA.end()) {
		a = itA();
		eliminado = false;
		itB.begin(); // Para cada asteroide se revisan todas las balas desde la primera
		while (!itB.end()) {
			b = itB();
			if (a->getX() == b->getX() && (a->getY() == b->getY() || a->getY()+1 == b->getY())) {
				gotoxy(b->getX(), b->getY()); printf(" ");
				delete b;
				B.removeCurrent(itB);
				A.add(new ASTEROIDE(rand()%75 + 3, 4)); // Aparece un asteroide nuevo
				gotoxy(a->getX(), a->getY()); printf(" ");
				delete a;
				A.removeCurrent(itA);
				puntos += 5;
				cont += 5;
				asteroidesDestruidos++;
				eliminado = true;
				break;
			} else {
				++itB;
			}
		}
		if (!eliminado) {
			++itA;
		}
	}

	if (cont >= 20 && E.estaVivo()) {
		itB.begin();
		while (!itB.end()) {
			b = itB();
			if (b->getX() >= E.getX() && b->getX() < E.getX() + ENEMIGO::ANCHO &&
			   b->getY() >= E.getY() && b->getY() < E.getY() + ENEMIGO::ALTO) {
				E.recibirDanio();
				gotoxy(b->getX(), b->getY()); printf(" ");
				delete b;
				B.removeCurrent(itB);
				if (E.getVida() <= 0) {
					E.morir();
					puntos += 5;
					cont = 0;
					enemigosDerrotados++;
					E.reaparecer(); // Queda listo para la siguiente oleada (aparece al llegar cont a 20)
					break;
				}
			} else {
				++itB;
			}
		}
	}
}

#endif
