/* ANTONIE Aureliu Valentin 314 CB */

// structura lista tronsoane (dublu inlantuita)
// grazuzura = uzura din anul respectiv
// uzuraananterior = uzura din anul precedent
typedef struct celula {
  float graduzura;
  float uzuraananterior;
  struct celula *urm;
  struct celula *pre;
} TCelula, *TLista;

// lista orase
// ma ajuta sa gasesc indexul corespunzator orasului - sir de caractere
typedef struct celula2 {
  char *numeoras;
  int index;
  int d;
  int inset;
  int start;
  struct celula2 *urm;
} TCelula2, *TLista2;

// lista rute
// ma ajuta la afisare
typedef struct celula3 {
  int indexoras1;
  int indexoras2;
  int ok;
  struct celula3 *urm;
} TCelula3, *TLista3;

// structura arc graf
typedef struct celarc {
  int d;
  int nr;
  TLista lista;
  struct celarc *urm;
} TCelArc, *AArc;

// structura graf
typedef struct {
  int n;
  AArc *x;
} TGL;

// structura arc cerinta 2
typedef struct celarc2 {
  int d;
  int cost;
  struct celarc2 *urm;
} TCelArc2, *AArc2;

// structura graf cerinta 2
typedef struct {
  int n;
  AArc2 *x;
} TGL2;

void modifgraf(TGL **);
void adaugaremuchie(FILE *, int, int, TGL **);
int cautaindex(TLista2, char *);
void adaugoras(TLista2 *, char *);
void adaugaruta(TLista3 *, int, int);
void printoras(TLista2, int, FILE *);
void afisare(TGL *, TLista2, FILE *, TLista3);
void rutepastrate(TGL *, TLista2, float, FILE *, TLista3);
void dezalocareorase(TLista2 *);
void dezalocarerute(TLista3 *);
void dezalocagraf(TGL *);
void adaugaremuchie2(FILE *, int, int, TGL2 **, int);
void modifcost(TLista2 *, int, int, int, TLista2);
int cautanod(TLista2, int *);
void actualizarenod(TLista2 *, int);
void rutaok(TLista3 *, int, int);
void printrute(TLista3, TLista2, FILE *);
int costgasire(TLista2, int index);
void dezalocagraf2(TGL2 *);
