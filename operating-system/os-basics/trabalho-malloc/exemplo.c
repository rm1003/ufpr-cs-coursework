#include <stdio.h>
#include "meuAlocador.h"

int main(long int argc, char** argv) {
    void *a, *b;

    iniciaAlocador();               // Inicializa o alocador
//  imprimeMapa();              // Descomente para imprimir o mapa vazio

	void* c = alocaMem(-10);
//	imprimeMapa();
	c = alocaMem(0);
//	imprimeMapa();
	
	//int t;

	c = alocaMem(1);
//	c+=6000;
	//t = liberaMem(c);
	//printf("%d\n", t);
	liberaMem(c);
	imprimeMapa();
	
    a = (void *) alocaMem(9);
    imprimeMapa();              // Mapa após alocação de 10 bytes

    b = (void *) alocaMem(4);
    imprimeMapa();              // Mapa após alocação de 4 bytes

	void* d = alocaMem(1000);
	imprimeMapa();


	c = alocaMem(2005);
	imprimeMapa();

	liberaMem(a);
	imprimeMapa();

	liberaMem(d);
	imprimeMapa();

	a = alocaMem(9);
	imprimeMapa();

	d = alocaMem(15);
	imprimeMapa();

	liberaMem(a);
	imprimeMapa();

	liberaMem(b);
	imprimeMapa();

	liberaMem(c);
	imprimeMapa();

    finalizaAlocador();
    return 0;
}

