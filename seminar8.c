#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//trebuie sa folositi fisierul masini.txt
//sau va creati un alt fisier cu alte date

struct StructuraMasina {
	int id;
	int nrUsi;
	float pret;
	char* model;
	char* numeSofer;
	unsigned char serie;
};
typedef struct StructuraMasina Masina;

//creare structura pentru Heap
//un vector de elemente, lungimea vectorului si numarul de elemente din vector
struct Heap {
	int lungime;
	int ElementeVizibile;
	Masina* masini;
};
typedef struct Heap Heap;

Masina citireMasinaDinFisier(FILE* file) {
	char buffer[100];
	char sep[3] = ",\n";
	fgets(buffer, 100, file);
	char* aux;
	Masina m1;
	aux = strtok(buffer, sep);
	m1.id = atoi(aux);
	m1.nrUsi = atoi(strtok(NULL, sep));
	m1.pret = atof(strtok(NULL, sep));
	aux = strtok(NULL, sep);
	m1.model = malloc(strlen(aux) + 1);
	strcpy_s(m1.model, strlen(aux) + 1, aux);

	aux = strtok(NULL, sep);
	m1.numeSofer = malloc(strlen(aux) + 1);
	strcpy_s(m1.numeSofer, strlen(aux) + 1, aux);

	m1.serie = *strtok(NULL, sep);
	return m1;
}

void afisareMasina(Masina masina) {
	printf("Id: %d\n", masina.id);
	printf("Nr. usi : %d\n", masina.nrUsi);
	printf("Pret: %.2f\n", masina.pret);
	printf("Model: %s\n", masina.model);
	printf("Nume sofer: %s\n", masina.numeSofer);
	printf("Serie: %c\n\n", masina.serie);
}

Heap initializareHeap(int lungime) {
	Heap heap;
	heap.lungime = lungime;
	heap.ElementeVizibile = 0;
	heap.masini = (Masina*)malloc(lungime * sizeof(Masina));
	return heap;
}

void filtreazaHeap(Heap heap, int pozitieNod) {
	int stanga = 2 * pozitieNod + 1;
	int dreapta = 2 * pozitieNod + 2;
	int pozitieMax = pozitieNod;
	if (stanga<heap.ElementeVizibile && heap.masini[stanga].pret > heap.masini[pozitieMax].pret) {
		pozitieMax = stanga;
	}
	if(dreapta<heap.ElementeVizibile && heap.masini[dreapta].pret > heap.masini[pozitieMax].pret) {
		pozitieMax = dreapta;
	}
	if (pozitieNod != pozitieMax) {
		Masina aux = heap.masini[pozitieNod];
		heap.masini[pozitieNod] = heap.masini[pozitieMax];
		heap.masini[pozitieMax] = aux;
		if (pozitieMax < (heap.ElementeVizibile - 2) / 2)
		filtreazaHeap(heap, pozitieMax);
	}
}

Heap citireHeapDeMasiniDinFisier(const char* numeFisier) {
	FILE* file = fopen(numeFisier, "r");	
	Heap heap = initializareHeap(11);
	// principiul de MAX-HEAP sau MIN-HEAP dupa un anumit criteriu
	if(file == NULL) {
		printf("Eroare la deschiderea fisierului");
		exit(1);
	}
	while(!feof(file)) {
		heap.masini[heap.ElementeVizibile] = citireMasinaDinFisier(file);
		heap.ElementeVizibile++;
	}
	fclose(file);
	for(int i = ((heap.ElementeVizibile - 2) / 2); i >= 0; i--) {
		filtreazaHeap(heap, i);
	}
	return heap;
}

void afisareHeap(Heap heap) {
	for(int i=0; i < heap.ElementeVizibile; i++) {
		afisareMasina(heap.masini[i]);
	}
}

void afiseazaHeapAscuns(Heap heap) {
	for(int i = heap.ElementeVizibile ; i < heap.lungime; i++) {
		afisareMasina(heap.masini[i]);
	}	
}

Masina extrageMasina(Heap* heap) {
	if(heap->ElementeVizibile == 0) {
		printf("Heap-ul este gol");
		exit(1);
	}
	heap->ElementeVizibile--;
	Masina masinaExtrasa = heap->masini[0];
	heap->masini[0] = heap->masini[heap->ElementeVizibile];
	heap->masini[heap->ElementeVizibile] = masinaExtrasa;
	filtreazaHeap(*heap, 0);
	return masinaExtrasa;
}


void dezalocareHeap(Heap* heap) {
	for(int i=0; i<heap->ElementeVizibile; i++) {
		free(heap->masini[i].model);
		free(heap->masini[i].numeSofer);
	}
	free(heap->masini);
}

int main() {

	Heap heap = citireHeapDeMasiniDinFisier("masini.txt");
	printf("Heap-ul de masini:\n");
	afisareHeap(heap);
	printf("Masina extrasa este:\n");
	afisareMasina(extrageMasina(&heap));
	return 0;
}