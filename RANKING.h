/**
 * Proyecto Odisea Espacial clase RANKING
 * Alonso Vega Reséndiz
 * A01713780
 * version : 2
 *
 * La clase RANKING guarda los REGISTRO de las partidas en una lista
 * doblemente enlazada propia (LISTA<REGISTRO>) y concentra las operaciones:
 *   - Cargar y guardar la información en un archivo CSV.
 *   - Ordenar por distintos atributos con el algoritmo merge sort de LISTA
 *   - Mantener el ranking ordenado por puntos: cada partida nueva se inserta
 *     en su lugar (insertarOrdenado), así el primero siempre es el récord.
 *   - Filtrar (puntos mínimos, nombre de jugador, top N) y desplegar tablas.
 */

#ifndef RANKING_H
#define RANKING_H

#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <cctype>
#include <cstdlib>
#include "DLIST.h"
#include "SORTS.h"
#include "REGISTRO.h"

using namespace std;

// Atributo por el cual se ordena
enum CRITERIO { POR_PUNTOS = 1, POR_NOMBRE, POR_ASTEROIDES, POR_ENEMIGOS, POR_DURACION };

class RANKING {
    private:
	    DList<REGISTRO> registros;
	    long comparaciones; // Comparaciones que hizo el último ordenamiento

	    static string minusculas(string);
	    // Funciones de comparación: true si a debe ir antes que b
	    static bool antesPuntos(const REGISTRO&, const REGISTRO&);
	    static bool antesNombre(const REGISTRO&, const REGISTRO&);
	    static bool antesAsteroides(const REGISTRO&, const REGISTRO&);
	    static bool antesEnemigos(const REGISTRO&, const REGISTRO&);
	    static bool antesDuracion(const REGISTRO&, const REGISTRO&);
    public:
	    RANKING();
	    // Carga y guardado
	    int cargar(const string&);
	    bool guardar(const string&);
	    bool anexar(const REGISTRO&, const string&) const;
	    void agregar(const REGISTRO&);
	    // Ordenamiento
	    void ordenar(CRITERIO);
	    int insertarOrdenado(const REGISTRO&);
	    bool primero(string&, int&) const;
	    // Filtros y despliegue
	    RANKING filtrarPorPuntos(int);
	    RANKING filtrarPorNombre(const string&);
	    RANKING top(int);
	    void mostrar();
	    // Utilidades
	    int tamanio() const;
	    long getComparaciones() const;
	    void generarPrueba(int);
};

/**
 * Constructor de la clase RANKING.
 *
 * Crea un ranking vacío con el contador de comparaciones en cero.
 *
 * @param
 * @return
 */
RANKING::RANKING() : comparaciones(0) {}

/**
 * tamanio regresa la cantidad de registros.
 *
 * Entrega el tamaño de la lista de registros.
 *
 * @param
 * @return int cantidad de registros
 */
int RANKING::tamanio() const{ 
    return registros.length(); 
}

/**
 * getComparaciones regresa las comparaciones realizadas.
 *
 * Corresponde al último ordenamiento hecho.
 *
 * @param
 * @return long cantidad de comparaciones
 */
long RANKING::getComparaciones() const{ 
    return comparaciones; 
}

/**
 * agregar añade un registro al final.
 *
 * El registro se agrega sin ordenar.
 *
 * @param const REGISTRO& r: registro a agregar
 * @return
 */
void RANKING::agregar(const REGISTRO& r){
    registros.add(r);
}

//CARGA Y GUARDADO 

/**
 * cargar lee el archivo CSV.
 *
 * Crea un REGISTRO por cada línea válida. Si el archivo no existe, el
 * ranking queda vacío (no es un error). Las líneas con formato incorrecto
 * se ignoran. Los registros quedan en el orden del archivo: llama a
 * ordenar() después si los necesitas ordenados.
 *
 * @param const string& archivo: nombre del archivo a leer
 * @return int cantidad de registros cargados
 */
int RANKING::cargar(const string &archivo) {
	ifstream in(archivo.c_str());
	string linea, campo;
	vector<string> campos;
	int p, a, e, d;

	registros.clear();
	if (!in.is_open()) return 0;

	while (getline(in, linea)) {
		if (!linea.empty() && linea[linea.size()-1] == '\r') linea.erase(linea.size()-1); // CSV hecho en Windows
		if (linea.empty()) continue;

		// Separa la línea por comas
		campos.clear();
		stringstream ss(linea);
		while (getline(ss, campo, ',')) campos.push_back(campo);
		if (campos.size() != 5) continue;

		// Los cuatro campos numéricos deben ser números válidos
		if (!aEntero(campos[1], p) || !aEntero(campos[2], a) ||
		   !aEntero(campos[3], e) || !aEntero(campos[4], d)) continue;
		if (p < 0 || a < 0 || e < 0 || d < 0) continue;

		registros.add(REGISTRO(campos[0], p, a, e, d));
	}
	return registros.length();
}

/**
 * guardar reescribe el archivo completo.
 *
 * Escribe todos los registros del ranking en formato CSV.
 *
 * @param const string& archivo: nombre del archivo a escribir
 * @return bool false si no se pudo abrir el archivo, true en caso contrario
 */
bool RANKING::guardar(const string &archivo) {
	ofstream out(archivo.c_str());
	DListIterator<REGISTRO> itr(&registros);

	if (!out.is_open()) return false;
	while (!itr.end()) {
		out << itr().aCSV() << "\n";
		++itr;
	}
	return true;
}

/**
 * anexar agrega un registro al final del archivo.
 *
 * Escribe UN registro sin reescribir el resto del archivo.
 *
 * @param const REGISTRO& r: registro a guardar
 * @param const string& archivo: nombre del archivo
 * @return bool false si no se pudo abrir el archivo, true en caso contrario
 */
bool RANKING::anexar(const REGISTRO& r, const string& archivo) const{
    ofstream out(archivo, ios::app);
    if(!out.is_open()) return false;
    out << r.aCSV() << "\n";
    return true;
}

// ORDENAMIENTO

/**
 * minusculas convierte un texto a minúsculas.
 *
 * Se usa para comparar nombres sin distinguir mayúsculas.
 *
 * @param string s: texto a convertir
 * @return string texto en minúsculas
 */
string RANKING::minusculas(string s) {
	for (size_t i = 0; i < s.size(); i++) {
		s[i] = (char)tolower((unsigned char)s[i]);
	}
	return s;
}

/**
 * antesPuntos compara dos registros por puntos.
 *
 * De mayor a menor. La comparación es estricta (si son iguales
 * regresa false), así los empates conservan su orden original.
 *
 * @param const REGISTRO& a: primer registro
 * @param const REGISTRO& b: segundo registro
 * @return bool true si a debe ir antes que b
 */
bool RANKING::antesPuntos(const REGISTRO &a, const REGISTRO &b) {
	return a.getPuntos() > b.getPuntos();
}

/**
 * antesNombre compara dos registros por nombre.
 *
 * De la A a la Z, sin distinguir mayúsculas. La comparación es estricta (si son iguales
 * regresa false), así los empates conservan su orden original.
 *
 * @param const REGISTRO& a: primer registro
 * @param const REGISTRO& b: segundo registro
 * @return bool true si a debe ir antes que b
 */
bool RANKING::antesNombre(const REGISTRO &a, const REGISTRO &b) {
	return minusculas(a.getNombre()) < minusculas(b.getNombre());
}

/**
 * antesAsteroides compara dos registros por asteroides destruidos.
 *
 * De mayor a menor. La comparación es estricta (si son iguales
 * regresa false), así los empates conservan su orden original.
 *
 * @param const REGISTRO& a: primer registro
 * @param const REGISTRO& b: segundo registro
 * @return bool true si a debe ir antes que b
 */
bool RANKING::antesAsteroides(const REGISTRO &a, const REGISTRO &b) {
	return a.getAsteroides() > b.getAsteroides();
}

/**
 * antesEnemigos compara dos registros por enemigos derrotados.
 *
 * De mayor a menor. La comparación es estricta (si son iguales
 * regresa false), así los empates conservan su orden original.
 *
 * @param const REGISTRO& a: primer registro
 * @param const REGISTRO& b: segundo registro
 * @return bool true si a debe ir antes que b
 */
bool RANKING::antesEnemigos(const REGISTRO &a, const REGISTRO &b) {
	return a.getEnemigos() > b.getEnemigos();
}

/**
 * antesDuracion compara dos registros por duración.
 *
 * De mayor a menor. La comparación es estricta (si son iguales
 * regresa false), así los empates conservan su orden original.
 *
 * @param const REGISTRO& a: primer registro
 * @param const REGISTRO& b: segundo registro
 * @return bool true si a debe ir antes que b
 */
bool RANKING::antesDuracion(const REGISTRO &a, const REGISTRO &b) {
	return a.getDuracion() > b.getDuracion();
}

/**
 * ordenar ordena el ranking por el criterio elegido.
 *
 * Usa merge sort (O(n log n)). Los registros de la lista se pasan a un
 * vector, se ordenan con Sorts<REGISTRO> y se vuelven a guardar en la
 * lista.
 *
 * @param CRITERIO c: atributo por el cual se ordena
 * @return
 */
void RANKING::ordenar(CRITERIO c) {
	Sorts<REGISTRO> sorts;
	Sorts<REGISTRO>::Comparator antes;
	vector<REGISTRO> v, ordenado;
	DListIterator<REGISTRO> itr(&registros);

	switch (c) {
		case POR_NOMBRE:    antes = antesNombre;    break;
		case POR_ASTEROIDES:antes = antesAsteroides;break;
		case POR_ENEMIGOS:  antes = antesEnemigos;  break;
		case POR_DURACION:  antes = antesDuracion;  break;
		default:            antes = antesPuntos;    break;
	}

	while (!itr.end()) {
		v.push_back(itr());
		++itr;
	}

	ordenado = sorts.mergeSort(v, antes);
	comparaciones = sorts.getComparisons();

	registros.clear();
	for (size_t i = 0; i < ordenado.size(); i++) {
		registros.add(ordenado[i]);
	}
}

/**
 * insertarOrdenado mete un registro en su lugar.
 *
 * El ranking YA debe estar ordenado por puntos. No reordena todo: recorre
 * la lista hasta encontrar el hueco y lo inserta ahí.
 *
 * @param const REGISTRO& r: registro a insertar
 * @return int posición en el ranking (1 = primer lugar)
 */
int RANKING::insertarOrdenado(const REGISTRO &r) {
	DListIterator<REGISTRO> itr(&registros);
	int pos = 0;

	while (!itr.end()) {
		if (antesPuntos(r, itr())) break; // Aquí va el nuevo registro
		++itr;
		pos++;
	}
	registros.addBefore(itr, r); // Si el iterador llegó al final, lo agrega al final
	return pos + 1;
}

/**
 * primero entrega el nombre y los puntos del primer registro.
 *
 * Si el ranking está ordenado por puntos, es el récord actual.
 *
 * @param string& nombre: variable donde se guarda el nombre
 * @param int& puntos: variable donde se guardan los puntos
 * @return bool false si el ranking está vacío, true en caso contrario
 */
bool RANKING::primero(string &nombre, int &puntos) const {
	if (registros.empty()) return false;
	nombre = registros.getFirst().getNombre();
	puntos = registros.getFirst().getPuntos();
	return true;
}

// FILTROS

/**
 * filtrarPorPuntos filtra por puntos mínimos.
 *
 * Crea un RANKING nuevo solo con las partidas de min puntos o más.
 *
 * @param int min: puntos mínimos
 * @return RANKING ranking filtrado
 */
RANKING RANKING::filtrarPorPuntos(int min) {
	RANKING r;
	DListIterator<REGISTRO> itr(&registros);

	while (!itr.end()) {
		if (itr().getPuntos() >= min) r.agregar(itr());
		++itr;
	}
	return r;
}

/**
 * filtrarPorNombre filtra por nombre de jugador.
 *
 * Busca las partidas cuyo nombre contiene el texto, sin distinguir
 * mayúsculas.
 *
 * @param const string& texto: nombre o parte del nombre
 * @return RANKING ranking filtrado
 */
RANKING RANKING::filtrarPorNombre(const string &texto) {
	RANKING r;
	DListIterator<REGISTRO> itr(&registros);
	string buscado = minusculas(texto);

	while (!itr.end()) {
		if (minusculas(itr().getNombre()).find(buscado) != string::npos) {
			r.agregar(itr());
		}
		++itr;
	}
	return r;
}

/**
 * top regresa los primeros n registros.
 *
 * Toma los registros en el orden actual.
 *
 * @param int n: cantidad de registros
 * @return RANKING ranking con los primeros n registros
 */
RANKING RANKING::top(int n) {
	RANKING r;
	DListIterator<REGISTRO> itr(&registros);
	int i = 0;

	while (!itr.end() && i < n) {
		r.agregar(itr());
		++itr;
		i++;
	}
	return r;
}

// DESPLIEGUE Y PRUEBAS

/**
 * mostrar imprime la tabla completa.
 *
 * Si no hay registros, muestra un aviso.
 *
 * @param
 * @return
 */
void RANKING::mostrar() {
	DListIterator<REGISTRO> itr(&registros);
	int pos = 1;

	if (registros.empty()) {
		cout << "  (No hay registros que mostrar)\n";
		return;
	}
	REGISTRO::encabezado();
	while (!itr.end()) {
		itr().mostrar(pos);
		++itr;
		pos++;
	}
}

/**
 * generarPrueba agrega registros aleatorios.
 *
 * Los registros quedan solo en memoria y sirven para probar el
 * ordenamiento.
 *
 * @param int n: cantidad de registros a generar
 * @return
 */
void RANKING::generarPrueba(int n) {
	const char *nombres[] = {"Luna", "Orion", "Nova", "Vega", "Atlas", "Zeta", "Kira", "Dante", "Mia", "Rex"};
	int ast, ene, pts;

	for (int i = 0; i < n; i++) {
		ast = rand() % 60;
		ene = rand() % 8;
		pts = ast * 5 + ene * 5;
		registros.add(REGISTRO(nombres[rand() % 10], pts, ast, ene, 30 + rand() % 400));
	}
}

#endif
