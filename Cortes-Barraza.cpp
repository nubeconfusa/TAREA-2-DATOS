#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <cstring>

using namespace std;



//modelo de carta
Struct Carta {
    char Palo;
    int Categorıa; // considerar que 1 (As) a 13 (Rey), para el ordenamiento
    int Valor; //valor para puntaje (11 si es q es As, 10 si es J/Q/K, y asi...)
    bool Jugada; 
};


Struct NodoABB{
    Carta c;
    NodoABB* izq;
    NodoABB* der;

    NodoABB(const Carta c): dato(c), izq(nullptr), der(nullptr) {}
};

/*Necesitamos el NodoLista enlazada, la cual sera
usada para el mazo y la mano del jugador :-)*/

/*para el arreglo de arboles hare una class dp para q
este mas ordenado, tengo tuto ;c */

int valor_por_categoria(int k) {
  if (k == 1)  return 11;   // As
  if (k >= 11) return 10;   // J,Q,K
  return k;                 // 2..10
}

//Construir 4 ABB, uno por palo 
NodoABB* c_balanceado(Carta arr[], int izque, int dere){
    if(izque > dere) return nullptr; //segmento vacio
    int m = (1 + dere) / 2; //indice medio, elegir nodo raiz
    NodoABB* nodo = new NodoABB; //crea nodo
    nodo->c = arr[m];
    nodo->izq = c_balanceado(arr, izque, m-1);
    nodo->der = c_balanceado(arr, m + 1, dere);
    return nodo;
}

NodoABB* construye_palo(char P){ //P = 'C', 'E', 'D', 'T'.
    Carta a[13];
    for(int i = 0; i<13 ; ++i){
        a[i].palo = P;
        a[i].categoria = i+1; //1...13.
        a[i].valor = (i==0?11 : i>=10?10 : i+1);
        a[i].jugada = false; //inicializo en falso al crear el palo.
    }
    return c_balanceado(arr,0, 12);

}

// 0:C, 1:E, 2:D, 3:T
NodoABB* palos[4];

void construir_todos(){
  palos[0]=construye_palo('C'); palos[1]=construye_palo('E');
  palos[2]=construye_palo('D'); palos[3]=construye_palo('T');
}


void inorden(NodoABB* p, void (*visit)(const Carta&)) {
  if (!p) return;
  inorden(p->izq, visit);
  visit(p->c);
  inorden(p->der, visit);
}
NodoABB* buscar(NodoABB* p, int categoria){
    if(!r) return nullptr;
  if(cat==r->c.categoria) return r;
  return cat<r->c.categoria ? buscar(r->izq,cat) : buscar(r->der,cat);
}
