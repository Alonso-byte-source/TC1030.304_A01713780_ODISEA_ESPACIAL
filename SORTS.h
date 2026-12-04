/*
 * sorts.h
 *
 * Proyecto Odisea Espacial
 * Alonso Vega Reséndiz
 * A01713780
 *
 * Algoritmo de ordenamiento merge sort (estilo visto en clase).
 * Se eligió por su complejidad O(n log n), menor que la de burbuja o
 * inserción (O(n²)).
 *
 * mergeSort(v)         ordena usando el operador < de T.
 * mergeSort(v, before) ordena con una función "before(a, b)" que regresa true
 *                      si a debe ir antes que b. Así se puede ordenar el mismo
 *                      tipo de dato por distintos atributos.
 */

#ifndef SORTS_H_
#define SORTS_H_

#include <vector>

template <class T>
class Sorts {
    public:
	    typedef bool (*Comparator)(const T&, const T&);

	    Sorts();
	    std::vector<T> mergeSort(const std::vector<T>&);
	    std::vector<T> mergeSort(const std::vector<T>&, Comparator);
	    long getComparisons() const;

    private:
	    long comparisons;

	    static bool lessThan(const T&, const T&);
	    void copyArray(std::vector<T>&, std::vector<T>&, int, int);
	    void mergeArray(std::vector<T>&, std::vector<T>&, int, int, int, Comparator);
	    void mergeSplit(std::vector<T>&, std::vector<T>&, int, int, Comparator);
};

    /**
     * Constructor de la clase Sorts.
     *
     * Inicializa el contador de comparaciones en cero.
     *
     * @param
     * @return
     */
template <class T>
    Sorts<T>::Sorts() : comparisons(0) {}

/**
 * getComparisons regresa las comparaciones realizadas.
 *
 * Corresponde al último ordenamiento hecho.
 *
 * @param
 * @return long cantidad de comparaciones
 */
template <class T>
long Sorts<T>::getComparisons() const {
	return comparisons;
}

/**
 * lessThan compara dos elementos.
 *
 * Usa el operador < de T.
 *
 * @param const T& a: primer elemento
 * @param const T& b: segundo elemento
 * @return bool true si a es menor que b
 */
template <class T>
bool Sorts<T>::lessThan(const T &a, const T &b) {
	return a < b;
}

/**
 * copyArray copia una sección de un vector.
 *
 * Copia los elementos de B en A, desde low hasta high.
 *
 * @param std::vector<T>& A: vector destino
 * @param std::vector<T>& B: vector origen
 * @param int low: índice inicial
 * @param int high: índice final
 * @return
 */
template <class T>
void Sorts<T>::copyArray(std::vector<T> &A, std::vector<T> &B, int low, int high) {
	for (int i = low; i <= high; i++) {
		A[i] = B[i];
	}
}

/**
 * mergeArray mezcla dos mitades ordenadas.
 *
 * Une en B las secciones low..mid y mid+1..high de A, contando las
 * comparaciones.
 *
 * @param std::vector<T>& A: vector con las mitades ordenadas
 * @param std::vector<T>& B: vector donde se guarda la mezcla
 * @param int low: índice inicial
 * @param int mid: índice medio
 * @param int high: índice final
 * @param Comparator before: función que indica qué elemento va antes
 * @return
 */
template <class T>
void Sorts<T>::mergeArray(std::vector<T> &A, std::vector<T> &B, int low, int mid, int high, Comparator before) {
	int i, j, k;

	i = low;
	j = mid + 1;
	k = low;

	while (i <= mid && j <= high) {
		comparisons++;
		// solo se toma del lado derecho si va estrictamente antes (así es estable)
		if (before(A[j], A[i])) {
			B[k] = A[j];
			j++;
		} else {
			B[k] = A[i];
			i++;
		}
		k++;
	}
	if (i > mid) {
		for (; j <= high; j++) {
			B[k++] = A[j];
		}
	} else {
		for (; i <= mid; i++) {
			B[k++] = A[i];
		}
	}
}

/**
 * mergeSplit divide y ordena una sección del vector.
 *
 * Divide la sección a la mitad de forma recursiva y después mezcla las
 * mitades ordenadas.
 *
 * @param std::vector<T>& A: vector a ordenar
 * @param std::vector<T>& B: vector auxiliar
 * @param int low: índice inicial
 * @param int high: índice final
 * @param Comparator before: función que indica qué elemento va antes
 * @return
 */
template <class T>
void Sorts<T>::mergeSplit(std::vector<T> &A, std::vector<T> &B, int low, int high, Comparator before) {
	int mid;

	if ( (high - low) < 1 ) {
		return;
	}
	mid = (high + low) / 2;
	mergeSplit(A, B, low, mid, before);
	mergeSplit(A, B, mid + 1, high, before);
	mergeArray(A, B, low, mid, high, before);
	copyArray(A, B, low, high);
}

/**
 * mergeSort ordena un vector con una función de comparación.
 *
 * Trabaja sobre una copia, por lo que el vector original no cambia.
 *
 * @param const std::vector<T>& source: vector a ordenar
 * @param Comparator before: función que indica qué elemento va antes
 * @return std::vector<T> copia ordenada
 */
template <class T>
std::vector<T> Sorts<T>::mergeSort(const std::vector<T> &source, Comparator before) {
	std::vector<T> v(source);
	std::vector<T> tmp(source);

	comparisons = 0;
	mergeSplit(v, tmp, 0, (int) v.size() - 1, before);
	return v;
}

/**
 * mergeSort ordena un vector con el operador <.
 *
 * Llama a la otra versión de mergeSort usando lessThan.
 *
 * @param const std::vector<T>& source: vector a ordenar
 * @return std::vector<T> copia ordenada
 */
template <class T>
std::vector<T> Sorts<T>::mergeSort(const std::vector<T> &source) {
	return mergeSort(source, lessThan);
}

#endif 
