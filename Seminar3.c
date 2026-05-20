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

void afisareMasina(Masina masina) {
	printf("Masina id-ul %d, modelul %s, pretul %.2f, numarul de usi %d, numele soferului %s si seria %d\n",
		masina.id, masina.model, masina.pret, masina.nrUsi, masina.numeSofer, masina.serie);
}

void afisareVectorMasini(Masina* masini, int nrMasini) {
	if (masini != NULL) {
		int i;
		for (i = 0; i < nrMasini; i++) {
			afisareMasina(masini[i]);
		}
	}
}

void adaugaMasinaInVector(Masina** masini, int * nrMasini, Masina masinaNoua) {
	Masina* masiniNou = (Masina*)malloc(sizeof(Masina) * (*nrMasini + 1));
	for(int i =0 ; i < *nrMasini - 1; i++) {
		masiniNou[i] = (*masini)[i];
	}
	masiniNou[*nrMasini] = masinaNoua;
	free(*masini);
	*masini = masiniNou;
	(*nrMasini)++;
	
}

Masina citireMasinaFisier(FILE* file) {
	char linie[100];
 	fgets(linie, 99, file);
	Masina masina;
	char delimitator[3] = ",\n\0";
	masina.id = atoi(strtok(linie,delimitator));
	masina.nrUsi = atoi(strtok(NULL, delimitator));
	masina.pret = atof(strtok(NULL, delimitator));
	char* aux = strtok(NULL, delimitator);
	masina.model = (char*)malloc(sizeof(char) * ((strlen(aux)) + 1));
	strcpy(masina.model, aux);
	aux = strtok(NULL, delimitator);
	masina.numeSofer = (char*)malloc(sizeof(char) * ((strlen(aux)) + 1));
	strcpy(masina.numeSofer, aux);
	masina.serie = atoi(strtok(NULL, delimitator));
	return masina;
}

Masina* citireVectorMasiniFisier(const char* numeFisier, int* nrMasiniCitite) {
	Masina* masini = NULL;
	FILE* file = fopen(numeFisier, "r");
	*nrMasiniCitite = 0;
	while (!feof(file)) {	
		(*nrMasiniCitite)++;
		adaugaMasinaInVector(&masini,(*nrMasiniCitite), citireMasinaFisier(file));
	}
	fclose(file);
	return masini;
}

void dezalocareVectorMasini(Masina** vector, int* nrMasini) {
	
}

int main() {
	int nrMasini = 0;
	Masina* masini = citireVectorMasiniFisier("masini.txt", &nrMasini);
	afisareVectorMasini(masini, nrMasini);
	return 0;
}