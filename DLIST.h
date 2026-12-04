/*
 * dlist.h
 *
 * Proyecto Odisea Espacial
 * Alonso Vega Reséndiz
 * A01713780
 *
 * Lista doblemente enlazada genérica (estilo visto en clase).
 *
 * DLink<T>         nodo de la lista (guarda el valor y apunta al anterior y al siguiente).
 * DList<T>         la lista; maneja los nodos con punteros (head, tail).
 * DListIterator<T> iterador para recorrer la lista, insertar y eliminar
 *                  elementos mientras se recorre.
 *
 * Se usa en JUEGO (asteroides, balas y entidades) y en RANKING (registros).
 */

#ifndef DLIST_H_
#define DLIST_H_

template <class T> class DList;
template <class T> class DListIterator;

template <class T>
class DLink {
private:
	DLink(T);
	DLink(T, DLink<T>*, DLink<T>*);
	DLink(const DLink<T>&);

	T        value;
	DLink<T> *previous;
	DLink<T> *next;

	friend class DList<T>;
	friend class DListIterator<T>;
};

/**
 * Constructor de un nodo sin vecinos.
 *
 * Guarda el valor y deja los punteros anterior y siguiente en nulo.
 *
 * @param T val: valor que guarda el nodo
 * @return
 */
template <class T>
DLink<T>::DLink(T val) : value(val), previous(0), next(0) {}

/**
 * Constructor de un nodo con vecinos.
 *
 * Guarda el valor y enlaza el nodo con el anterior y el siguiente.
 *
 * @param T val: valor que guarda el nodo
 * @param DLink<T>* prev: nodo anterior
 * @param DLink<T>* nxt: nodo siguiente
 * @return
 */
template <class T>
DLink<T>::DLink(T val, DLink *prev, DLink* nxt) : value(val), previous(prev), next(nxt) {}

/**
 * Constructor copia de un nodo.
 *
 * Copia el valor y los punteros del nodo original.
 *
 * @param const DLink<T>& source: nodo a copiar
 * @return
 */
template <class T>
DLink<T>::DLink(const DLink<T> &source) : value(source.value), previous(source.previous), next(source.next) {}

template <class T>
class DList {
public:
	DList();
	DList(const DList<T>&);
	~DList();

	void addFirst(T);
	void add(T);
	T    getFirst() const;
	T    removeFirst();
	int  length() const;
	bool empty() const;
	void clear();
	void operator= (const DList<T>&);

	bool addBefore(DListIterator<T>&, T);
	bool removeCurrent(DListIterator<T>&);

private:
	DLink<T> *head;
	DLink<T> *tail;
	int      size;

	void copy(const DList<T>&);

	friend class DListIterator<T>;
};

/**
 * Constructor de una lista vacía.
 *
 * Inicializa head y tail en nulo y el tamaño en cero.
 *
 * @param
 * @return
 */
template <class T>
DList<T>::DList() : head(0), tail(0), size(0) {}

/**
 * Constructor copia de la lista.
 *
 * Crea una lista con los mismos valores que la lista original.
 *
 * @param const DList<T>& source: lista a copiar
 * @return
 */
template <class T>
DList<T>::DList(const DList<T> &source) : head(0), tail(0), size(0) {
	copy(source);
}

/**
 * Destructor de la lista.
 *
 * Libera la memoria de todos los nodos.
 *
 * @param
 * @return
 */
template <class T>
DList<T>::~DList() {
	clear();
}

/**
 * empty indica si la lista está vacía.
 *
 * Revisa que head y tail sean nulos.
 *
 * @param
 * @return bool true si la lista está vacía, false en caso contrario
 */
template <class T>
bool DList<T>::empty() const {
	return (head == 0 && tail == 0);
}

/**
 * length regresa el tamaño de la lista.
 *
 * Entrega la cantidad de elementos guardados.
 *
 * @param
 * @return int cantidad de elementos
 */
template <class T>
int DList<T>::length() const {
	return size;
}

/**
 * getFirst regresa el primer valor.
 *
 * Antes de llamarlo hay que verificar que la lista no esté vacía (empty()).
 *
 * @param
 * @return T primer valor de la lista
 */
template <class T>
T DList<T>::getFirst() const {
	return head->value;
}

/**
 * addFirst agrega un valor al inicio de la lista.
 *
 * Crea un nodo nuevo y lo convierte en el head.
 *
 * @param T val: valor a agregar
 * @return
 */
template <class T>
void DList<T>::addFirst(T val) {
	DLink<T> *newLink;

	newLink = new DLink<T>(val);
	if (empty()) {
		head = newLink;
		tail = newLink;
	} else {
		newLink->next = head;
		head->previous = newLink;
		head = newLink;
	}
	size++;
}

/**
 * add agrega un valor al final de la lista.
 *
 * Crea un nodo nuevo y lo convierte en el tail.
 *
 * @param T val: valor a agregar
 * @return
 */
template <class T>
void DList<T>::add(T val) {
	DLink<T> *newLink;

	newLink = new DLink<T>(val);
	if (empty()) {
		head = newLink;
		tail = newLink;
	} else {
		tail->next = newLink;
		newLink->previous = tail;
		tail = newLink;
	}
	size++;
}

/**
 * removeFirst quita el primer nodo.
 *
 * Antes de llamarlo hay que verificar que la lista no esté vacía (empty()).
 *
 * @param
 * @return T valor del nodo eliminado
 */
template <class T>
T DList<T>::removeFirst() {
	T val;
	DLink<T> *p;

	p = head;
	val = p->value;

	if (head == tail) {
		head = 0;
		tail = 0;
	} else {
		head = p->next;
		head->previous = 0;
	}
	delete p;
	size--;

	return val;
}

/**
 * clear vacía la lista.
 *
 * Elimina todos los nodos y deja el tamaño en cero. No libera lo que
 * apunte el valor si T es un puntero.
 *
 * @param
 * @return
 */
template <class T>
void DList<T>::clear() {
	DLink<T> *p, *q;

	p = head;
	while (p != 0) {
		q = p->next;
		delete p;
		p = q;
	}
	head = 0;
	tail = 0;
	size = 0;
}

/**
 * copy agrega los valores de otra lista.
 *
 * Recorre la lista original y agrega cada valor al final de esta lista.
 *
 * @param const DList<T>& source: lista de donde se copian los valores
 * @return
 */
template <class T>
void DList<T>::copy(const DList<T> &source) {
	DLink<T> *p;

	p = source.head;
	while (p != 0) {
		add(p->value);
		p = p->next;
	}
}

/**
 * operator= asigna el contenido de otra lista.
 *
 * Vacía la lista actual y copia los valores de la lista original. Si es
 * la misma lista, no hace nada.
 *
 * @param const DList<T>& source: lista a copiar
 * @return
 */
template <class T>
void DList<T>::operator=(const DList<T> &source) {
	if (this != &source) {
		clear();
		copy(source);
	}
}

/**
 * addBefore inserta un valor antes del elemento actual del iterador.
 *
 * El iterador sigue apuntando al mismo elemento. Si el iterador ya llegó
 * al final, el valor se agrega al final de la lista.
 *
 * @param DListIterator<T>& itr: iterador que marca la posición
 * @param T val: valor a insertar
 * @return bool false si el iterador es de otra lista, true si se insertó
 */
template <class T>
bool DList<T>::addBefore(DListIterator<T> &itr, T val) {
	DLink<T> *newLink;

	if (this != itr.theList) {
		return false;
	}

	// al final
	if (itr.current == 0) {
		add(val);
		itr.previous = tail;
		return true;
	}

	newLink = new DLink<T>(val);
	newLink->next = itr.current;
	newLink->previous = itr.current->previous;

	// al inicio
	if (itr.current->previous == 0) {
		head = newLink;
	// en medio
	} else {
		itr.current->previous->next = newLink;
	}
	itr.current->previous = newLink;
	itr.previous = newLink;
	size++;

	return true;
}

/**
 * removeCurrent elimina el nodo al que apunta el iterador.
 *
 * No libera lo que apunte el valor si T es un puntero. El iterador queda
 * en el elemento siguiente.
 *
 * @param DListIterator<T>& itr: iterador que apunta al nodo a eliminar
 * @return bool false si no había nada que eliminar, true si se eliminó
 */
template <class T>
bool DList<T>::removeCurrent(DListIterator<T> &itr) {
	DLink<T> *p;

	if (this != itr.theList || itr.current == 0) {
		return false;
	}

	p = itr.current;
	if (p->previous != 0) {
		p->previous->next = p->next;
	} else {
		head = p->next;
	}
	if (p->next != 0) {
		p->next->previous = p->previous;
	} else {
		tail = p->previous;
	}

	itr.current = p->next;
	itr.previous = p->previous;
	delete p;
	size--;

	return true;
}

template <class T>
class DListIterator {
public:
	DListIterator(DList<T>*);
	DListIterator(const DListIterator<T>&);

	bool begin();
	bool end();
	T&   operator() ();
	bool operator++ ();

private:
	DLink<T> *current;
	DLink<T> *previous;
	DList<T> *theList;

	friend class DList<T>;
};

/**
 * Constructor del iterador.
 *
 * Asocia el iterador a una lista y lo coloca al inicio.
 *
 * @param DList<T>* aList: lista que se va a recorrer
 * @return
 */
template <class T>
DListIterator<T>::DListIterator(DList<T> *aList) : theList(aList) {
	begin();
}

/**
 * Constructor copia del iterador.
 *
 * Copia la posición y la lista del iterador original.
 *
 * @param const DListIterator<T>& source: iterador a copiar
 * @return
 */
template <class T>
DListIterator<T>::DListIterator(const DListIterator<T> &source)
	: current(source.current), previous(source.previous), theList(source.theList) {}

/**
 * begin regresa el iterador al inicio de la lista.
 *
 * Coloca el iterador en el primer elemento.
 *
 * @param
 * @return bool true si hay un elemento, false si la lista está vacía
 */
template <class T>
bool DListIterator<T>::begin() {
	previous = 0;
	current = theList->head;
	return (current != 0);
}

/**
 * end indica si ya no quedan elementos por visitar.
 *
 * Antes de contestar se vuelve a acomodar: si se agregaron elementos al
 * final de la lista durante el recorrido, también se visitan.
 *
 * @param
 * @return bool true si ya no quedan elementos, false en caso contrario
 */
template <class T>
bool DListIterator<T>::end() {
	if (current == 0) {
		if (previous == 0) {
			current = theList->head;
		} else {
			current = previous->next;
		}
	}
	return (current == 0);
}

/**
 * operator() regresa el valor actual.
 *
 * Solo se debe usar si end() es false.
 *
 * @param
 * @return T& referencia al valor actual
 */
template <class T>
T& DListIterator<T>::operator() () {
	return current->value;
}

/**
 * operator++ avanza el iterador.
 *
 * Mueve el iterador al siguiente elemento de la lista.
 *
 * @param
 * @return bool true si quedó sobre un elemento, false si llegó al final
 */
template <class T>
bool DListIterator<T>::operator++ () {
	if (current == 0) {
		if (previous == 0) {
			current = theList->head;
		} else {
			current = previous->next;
		}
	} else {
		previous = current;
		current = current->next;
	}
	return (current != 0);
}

#endif /* DLIST_H_ */
