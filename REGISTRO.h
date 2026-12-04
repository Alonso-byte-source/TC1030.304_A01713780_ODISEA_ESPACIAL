/**
 * Proyecto Odisea Espacial clase REGISTRO
 * Alonso Vega Reséndiz
 * A01713780
 * version : 1
 *
 * La clase REGISTRO guarda los datos de UNA partida terminada. No hereda de
 * ENTIDAD porque no se mueve ni se pinta: solo almacena información que
 * luego RANKING puede cargar, ordenar, filtrar y desplegar.
 */

#ifndef REGISTRO_H
#define REGISTRO_H

#include <string>
#include <iostream>
#include <iomanip>

using namespace std;

/**
 * aEntero convierte un texto a número entero sin usar excepciones.
 *
 * @param s texto a convertir, valor variable donde se guarda el resultado
 * @return true si todo el texto era un número válido, false en caso contrario
 */
bool aEntero(const string &s, int &valor) {
	char *fin;
	long n;

	if (s.empty()) return false;
	n = strtol(s.c_str(), &fin, 10);
	if (*fin != '\0') return false; // Sobraron caracteres que no son número
	valor = (int)n;
	return true;
}

class REGISTRO{
    private:
        string nombre;
        int puntos, asteroides, enemigos, duracion; // duracion en segundos
    public:
        REGISTRO(string, int, int, int, int);
        string getNombre() const;
        int getPuntos() const;
        int getAsteroides() const;
        int getEnemigos() const;
        int getDuracion() const;
        string aCSV() const;
        void mostrar(int pos) const;
        static void encabezado();
};

/**
 * Constructor de la clase REGISTRO.
 *
 * Limpia el nombre para que nunca rompa el formato CSV (sin comas ni
 * saltos de línea), lo recorta a 14 caracteres y, si queda vacío, lo
 * cambia por "Anonimo".
 *
 * @param string n: nombre del jugador
 * @param int p: puntos
 * @param int a: asteroides destruidos
 * @param int e: enemigos derrotados
 * @param int d: duración de la partida en segundos
 * @return
 */
REGISTRO::REGISTRO(string n, int p, int a, int e, int d)
    : puntos(p), asteroides(a), enemigos(e), duracion(d){
    for(size_t i = 0; i < n.size(); i++){
        if(n[i] == ',' || n[i] == '\n' || n[i] == '\r') n[i] = ' ';
    }
    // Quita espacios al inicio y al final
    size_t ini = n.find_first_not_of(' ');
    size_t fin = n.find_last_not_of(' ');
    n = (ini == string::npos) ? "" : n.substr(ini, fin - ini + 1);
    if(n.size() > 14) n = n.substr(0, 14);
    if(n.empty()) n = "Anonimo";
    nombre = n;
}

/**
 * getNombre regresa el nombre del jugador.
 *
 * Permite consultar el dato sin modificar el REGISTRO.
 *
 * @param
 * @return string el nombre del jugador
 */
string REGISTRO::getNombre() const { return nombre; }
/**
 * getPuntos regresa los puntos.
 *
 * Permite consultar el dato sin modificar el REGISTRO.
 *
 * @param
 * @return int los puntos
 */
int REGISTRO::getPuntos() const { return puntos; }
/**
 * getAsteroides regresa los asteroides destruidos.
 *
 * Permite consultar el dato sin modificar el REGISTRO.
 *
 * @param
 * @return int los asteroides destruidos
 */
int REGISTRO::getAsteroides() const { return asteroides; }
/**
 * getEnemigos regresa los enemigos derrotados.
 *
 * Permite consultar el dato sin modificar el REGISTRO.
 *
 * @param
 * @return int los enemigos derrotados
 */
int REGISTRO::getEnemigos() const { return enemigos; }
/**
 * getDuracion regresa la duración en segundos.
 *
 * Permite consultar el dato sin modificar el REGISTRO.
 *
 * @param
 * @return int la duración en segundos
 */
int REGISTRO::getDuracion() const { return duracion; }

/**
 * aCSV convierte el registro a una línea CSV.
 *
 * El formato es: nombre,puntos,asteroides,enemigos,duracion
 *
 * @param
 * @return string línea en formato CSV
 */
string REGISTRO::aCSV() const{
    return nombre + "," + to_string(puntos) + "," + to_string(asteroides) + "," +
           to_string(enemigos) + "," + to_string(duracion);
}

/**
 * encabezado imprime los títulos de la tabla.
 *
 * Usa los mismos anchos de columna que mostrar.
 *
 * @param
 * @return
 */
void REGISTRO::encabezado(){
    cout << right << setw(3) << "#" << "  "
         << left  << setw(14) << "NOMBRE"
         << right << setw(8) << "PUNTOS"
         << setw(6) << "AST"
         << setw(6) << "ENEM"
         << setw(10) << "TIEMPO(s)" << "\n";
    cout << string(47, '-') << "\n";
}

/**
 * mostrar imprime el registro como una fila de la tabla.
 *
 * Incluye la posición y todos los datos de la partida.
 *
 * @param int pos: posición en el ranking
 * @return
 */
void REGISTRO::mostrar(int pos) const{
    cout << right << setw(3) << pos << "  "
         << left  << setw(14) << nombre
         << right << setw(8) << puntos
         << setw(6) << asteroides
         << setw(6) << enemigos
         << setw(10) << duracion << "\n";
}

#endif
