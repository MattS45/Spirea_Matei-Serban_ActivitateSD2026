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

struct Nod {
	Masina masina;
	struct Nod* next;
};
typedef struct Nod Nod;

struct HashTable {
	int dim;
	Nod** table;
};
typedef struct HashTable HashTable;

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

void afisareListaMasini(Nod* cap) {
	while (cap) {
		afisareMasina(cap->masina);
		cap = cap->next;
	}
}

void adaugaMasinaInLista(Nod** lista, Masina masinaNoua) {
	Nod* nodNou = malloc(sizeof(Nod));
	nodNou->masina = masinaNoua;
	nodNou->next = NULL;
	Nod** copieLista = lista;
	if (*lista == NULL) {
		*lista = nodNou;
	}
	else {
		while (*copieLista) {
			copieLista = &(*copieLista)->next;
		}
		*copieLista = nodNou;
	}
}


HashTable initializareHashTable(int dimensiune) {
	HashTable ht;
	ht.dim = dimensiune;
	ht.table = malloc(sizeof(Nod*) * dimensiune);
	for (int i = 0; i < dimensiune; i++) {
		ht.table[i] = NULL;
	}
	return ht;
}

int calculeazaHash(int id, int dimensiune) {
	return (id*23 + id%2 + id*5) % dimensiune;
}

void inserareMasinaInTabela(HashTable hash, Masina m) {
	int pozitie = calculeazaHash(m.id, hash.dim);
	Nod* nou = (Nod*)malloc(sizeof(Nod));
	nou->masina = m; 
	nou->next = NULL;
	if (hash.table[pozitie] == NULL) {
		hash.table[pozitie] = nou;
	}
	else {
		nou->next = hash.table[pozitie];
		hash.table[pozitie] = nou;
	}
}
HashTable citireMasiniDinFisier(const char* numeFisier) {
	FILE *f = fopen(numeFisier, "r");
	HashTable ht = initializareHashTable(3);
	while (!feof(f)) {
		Masina masina = citireMasinaDinFisier(f);
		inserareMasinaInTabela(ht, masina);
	}
	fclose(f);
	return ht;
}

void afisareTabelaDeMasini(HashTable ht) {
	//sunt afisate toate masinile cu evidentierea clusterelor realizate
	for (int i = 0; i < ht.dim; i++) {
		if (ht.table[i]) {
			printf("Cluster %d:\n", i);
			Nod* nod = ht.table[i];
			while (nod) {
				afisareMasina(nod->masina);
				nod = nod->next;
			}
		}
	}
}

void dezalocareTabelaDeMasini(HashTable *ht) {
	//sunt dezalocate toate masinile din tabela de dispersie
	while (ht) {
		for (int i = 0; i < ht->dim; i++) {
			Nod* nod = ht->table[i];
			while (nod) {
				Nod* temp = nod;
				nod = nod->next;
				free(temp->masina.model);
				free(temp->masina.numeSofer);
				free(temp);
			}
		}
		free(ht->table);
		free(ht);
	}
}

float* calculeazaPreturiMediiPerClustere(HashTable ht, int* nrClustere) {
	//calculeaza pretul mediu al masinilor din fiecare cluster.
	//trebuie sa returnam un vector cu valorile medii per cluster.
	//lungimea vectorului este data de numarul de clustere care contin masini
	float* mediePreturi = malloc(sizeof(float) * ht.dim);
	mediePreturi = NULL;
	for(int i = 0; i  < ht .dim; i++) {
		if (ht.table[i]) {
			(*nrClustere)++;
		}
	}
	for (int i = 0; i < *nrClustere; i++) {
		float sumaPreturi = 0;
		float nrMasini = 0;
		while(ht.table[i]) {
			sumaPreturi += ht.table[i]->masina.pret;
			ht.table[i] = ht.table[i]->next;
			nrMasini++;
		}
		if (nrMasini > 0) {
			mediePreturi[i] = sumaPreturi / nrMasini;
		}
	}
	return mediePreturi;
}

Masina getMasinaDupaCheie(HashTable ht, int id) {
	Masina m;
	m.numeSofer = NULL;
	m.model = NULL;
	m.id = -1;
	m.nrUsi = -1;
	m.pret = -1;	
	m.serie = 0;
	int pozitie = calculeazaHash(id, ht.dim);
	Nod* nod = ht.table[pozitie];
	while (nod) {
		printf("Verific masina cu id %d\n", nod->masina.id);
		if (nod->masina.id == id) {
			m = nod->masina;
			m.model = malloc(strlen(nod->masina.model) + 1);
			m.numeSofer = malloc(strlen(nod->masina.numeSofer) + 1);
			strcpy(m.model, nod->masina.model);
			strcpy(m.numeSofer, nod->masina.numeSofer);
			
			return m;
		}
		nod = nod->next;
	}
	return m;
}

int main() {
	afisareListaMasini(NULL);
	HashTable ht = citireMasiniDinFisier("masini.txt");
	afisareTabelaDeMasini(ht);
	Masina m = getMasinaDupaCheie(ht, 2);
	printf("Masina cu id 2:\n");
	afisareMasina(m);
	return 0;
}