/* ANTONIE Aureliu Valentin 314 CB */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "declarari.h"

int main(int argc, char *argv[]) {
  // deschid fisierul de intrare
  FILE *in = fopen("tema3.in", "rt");
  // verific daca s-a deschis cu succes
  if (in == NULL)
    return 1;
  // deschid fisierul de iesire
  FILE *out = fopen("tema3.out", "wt");
  // verific daca s-a deschis cu succes
  if (out == NULL)
    return 1;
  // prima cerinta
  if (argv[1] != NULL && !strcmp(argv[1], "1")) {
    int r = 0;
    // citesc numarul de rute
    fscanf(in, "%d", &r);
    int k = 0;
    // citesc numarul de ani
    fscanf(in, "%d", &k);
    float l = 0;
    // citesc gradul de uzura acceptabil
    fscanf(in, "%f", &l);
    // aloc structura de graf
    TGL *graf = (TGL *)calloc(1, sizeof(TGL));
    // verific daca alocarea avut succes
    if (graf == NULL)
      return 1;
    graf->n = 1;
    // aloc primul arc
    graf->x = (AArc *)calloc(100, sizeof(AArc));
    // verific daca alocarea avut succes
    if (graf->x == NULL)
      return 1;
    // aloc lista de orase necesara "maparii" indecsilor
    TLista2 listaorase = (TCelula2 *)calloc(1, sizeof(TCelula2));
    // verific daca alocarea avut succes
    if (listaorase == NULL)
      return 1;
    // pentru a nu modifca pointerul de start
    TLista2 final = listaorase;
    // aloc char* oras1 pentru a putea citi oras1
    char *oras1 = calloc(105, sizeof(char));
    // verific daca alocarea avut succes
    if (oras1 == NULL)
      return 1;
    // aloc char* oras2 pentru a putea citi oras2
    char *oras2 = calloc(105, sizeof(char));
    // verific daca alocarea avut succes
    if (oras2 == NULL)
      return 1;
    // citesc prima muchie
    fscanf(in, "%s", oras1);
    fscanf(in, "%s", oras2);
    // aloc primul oras din lista de orase
    listaorase->numeoras = (char *)calloc(105, sizeof(char));
    // verific daca alocarea avut succes
    if (listaorase->numeoras == NULL)
      return 1;
    // copiez oras1 in listaorase->numeoras (primul oras din lista de orase)
    strcpy(listaorase->numeoras, oras1);
    // primul oras are index 1
    listaorase->index = 1;
    listaorase->urm = NULL;
    // adaug in lista de orase al doila oras
    adaugoras(&final, oras2);
    // numarul de noduri creste cu 1
    graf->n++;
    // adaug muchia la graf
    adaugaremuchie(in, cautaindex(listaorase, oras1),
                   cautaindex(listaorase, oras2), &graf);
    // aloc lista de rute
    TLista3 listarute = (TCelula3 *)calloc(1, sizeof(TCelula3));
    // verific daca alocarea avut succes
    if (listarute == NULL)
      return 1;
    // ca sa nu modific pointerul initial
    TLista3 aux = listarute;
    // caut indexul corespunzator sirului de caractere oras1 si il copiez in aux->indexoras1
    aux->indexoras1 = cautaindex(listaorase, oras1);
    // caut indexul corespunzator sirului de caractere oras2 si il copiez in aux->indexoras2
    aux->indexoras2 = cautaindex(listaorase, oras2);
    // citesc urmatoarele r - 1 rute
    int i = 2;
    for (i = 2; i <= r; i++) {
      // citesc oras1 si oras2
      fscanf(in, "%s", oras1);
      fscanf(in, "%s", oras2);
      // daca oras1 nu se regaseste in listadeorase
      if (cautaindex(listaorase, oras1) == 0) {
        // cresc numarul de noduri
        graf->n++;
        // adaug in lista de orase
        adaugoras(&final, oras1);
      }
      // daca oras2 nu se regaseste in listadeorase
      if (cautaindex(listaorase, oras2) == 0) {
        // cresc numarul de noduri
        graf->n++;
        // adaug in lista de orase
        adaugoras(&final, oras2);
      }
      // adaug muchia in graf
      adaugaremuchie(in, cautaindex(listaorase, oras1),
                     cautaindex(listaorase, oras2), &graf);
      // adaug muchia in lista de rute
      adaugaruta(&aux, cautaindex(listaorase, oras1),
                 cautaindex(listaorase, oras2));
    }
    // pentru fiecare an, apelez functia modifgraf
    // aceasta functie imi modifica graful conform cerintei
    for (i = 1; i <= k; i++) {
      modifgraf(&graf);
    }
    // afisez graful final
    afisare(graf, listaorase, out, listarute);
    // afisez rutele pastrate
    rutepastrate(graf, listaorase, l, out, listarute);
    // dezaloc oras1 si oras2
    free(oras1);
    free(oras2);
    // dezaloc lista de orase
    dezalocareorase(&listaorase);
    // dezaloc lista de rute
    dezalocarerute(&listarute);
    // dezaloc graful
    dezalocagraf(graf);
    // dezaloc primul arc
    free(graf->x);
    // dezaloc structura de graf
    free(graf);
    // inchid fisierul de intrare
    fclose(in);
    // inchid fisierul de iesire
    fclose(out);
  } else {
    // aloc char *orasstart = orasul de start
    char *orasstart = calloc(105, sizeof(char));
    // verific daca alocarea avut succes
    if (orasstart == NULL)
      return 1;
    // citesc orasul de start
    fscanf(in, "%s", orasstart);
    int k = 0;
    // citesc numarul maxim de cai ferate care pot fi pastrate
    fscanf(in, "%d", &k);
    int m = 0;
    // citesc numarul cailor ferate existente
    fscanf(in, "%d", &m);
    // aloc structura de graf
    TGL2 *graf = (TGL2 *)calloc(1, sizeof(TGL2));
    // verific daca alocarea a avut succes
    if (graf == NULL)
      return 1;
    graf->n = 1;
    // aloc primul arc
    graf->x = (AArc2 *)calloc(100, sizeof(AArc2));
    // verific daca alocarea a avut succes
    if (graf->x == NULL)
      return 1;
    // aloc lista de orase
    TLista2 listaorase = (TCelula2 *)calloc(1, sizeof(TCelula2));
    // fac asta ca sa nu modific pointerul initial
    TLista2 final = listaorase;
    int cost = 0;
    // aloc char *oras1 = oras1
    char *oras1 = calloc(105, sizeof(char));
    // verific daca alocarea a avut succes
    if (oras1 == NULL)
      return 1;
    /// aloc char *oras2 = oras2
    char *oras2 = calloc(105, sizeof(char));
    // verific daca alocarea a avut succes
    if (oras2 == NULL)
      return 1;
    // citesc prima muchie si costul asociat primei muchii
    fscanf(in, "%s", oras1);
    fscanf(in, "%s", oras2);
    fscanf(in, "%d", &cost);
    // aloc primul oras din lista de orase
    listaorase->numeoras = (char *)calloc(105, sizeof(char));
    // verific daca alocarea a avut succes
    if (listaorase->numeoras == NULL)
      return 1;
    // pun informatia in celula
    strcpy(listaorase->numeoras, oras1);
    listaorase->index = 1;
    listaorase->urm = NULL;
    listaorase->d = 1000000;
    // adaug orasul 2 la lista de orase
    adaugoras(&final, oras2);
    graf->n++;
    // adaug muchia la graf
    adaugaremuchie2(in, cautaindex(listaorase, oras1),
                    cautaindex(listaorase, oras2), &graf, cost);
    // aloc lista de rute
    TLista3 listarute = (TCelula3 *)calloc(1, sizeof(TCelula3));
    // verific daca alocarea a avut succes
    if (listarute == NULL)
      return 1;
    // fac asta ca sa nu modific pointerul initial
    TLista3 aux3 = listarute;
    // caut indexul corespunzator sirului de caractere oras1 si il copiez in aux3->indexoras1
    aux3->indexoras1 = cautaindex(listaorase, oras1);
    // caut indexul corespunzator sirului de caractere oras2 si il copiez in aux-3>indexoras2
    aux3->indexoras2 = cautaindex(listaorase, oras2);
    // citesc urmatoarele m - 1 muchii si costurile lor
    int i = 2;
    for (i = 2; i <= m; i++) {
      // citesc oras1, oras2 si costul muchiei
      fscanf(in, "%s", oras1);
      fscanf(in, "%s", oras2);
      fscanf(in, "%d", &cost);
      // verific daca oras1 nu se afla in lista de orase
      if (cautaindex(listaorase, oras1) == 0) {
        // cresc numarul de noduri
        graf->n++;
        // adaug oras1 la lista de orase
        adaugoras(&final, oras1);
      }
      // verif daca oras2 nu se afla in lista de orase
      if (cautaindex(listaorase, oras2) == 0) {
        // cresc numarul de noduri
        graf->n++;
        // adaug oras2 la lista de orase
        adaugoras(&final, oras2);
      }
      // adaug muchia in graf
      adaugaremuchie2(in, cautaindex(listaorase, oras1),
                      cautaindex(listaorase, oras2), &graf, cost);
      // adaug muchia in lista de rute
      adaugaruta(&aux3, cautaindex(listaorase, oras1),
                 cautaindex(listaorase, oras2));
    }
    // aplic algoritmul lui Dijkstra pentru a calcula distanta de la nodul start la celelalte noduri
    // initial nodul curent este nodul intial
    int nodcurent = cautaindex(listaorase, orasstart);
    TLista2 aux = listaorase;
    // orasul start este singurul la inceput care are distanta 0 in vectorul de distante
    // restul au o valoare foarte mare, 1000000
    // il bag in set
    actualizarenod(&aux, nodcurent);
    // vrem sa gasim min(k,(graf->n - 1)) rute
    int Min = k;
    if (Min >= (graf->n - 1))
      Min = (graf->n - 1);
    // printez minimul
    fprintf(out, "%d\n", Min);
    for (i = 1; i <= Min; i++) {
      AArc2 l = graf->x[nodcurent];
      // dau update la toate distantele care pornesc din nodul curent
      for (; l != NULL; l = l->urm) {
        aux = listaorase;
        TLista2 aux2 = listaorase;
        modifcost(&aux, l->d, l->cost, nodcurent, aux2);
      }
      int nodstart = 0;
      // caut muchia cu cost minim, care porneste dintr-un nod aflat in set, catre alt nod care nu se afla in set 
      // nodstart = nodul de start al muchiei
      // nodul destinatie va fi noul nodcurent
      nodcurent = cautanod(listaorase, &nodstart);
      aux3 = listarute;
      // aceasta ruta satisface cerinta, deci o marchez, pentru a putea fi afisata la final
      rutaok(&aux3, nodstart, nodcurent);
      aux = listaorase;
      // bag noul nodcurent in set
      actualizarenod(&aux, nodcurent);
    }
    // afisez muchiile care satisfac cerinta
    printrute(listarute, listaorase, out);
    // dezaloc orasstart
    free(orasstart);
    // dezaloc oras1
    free(oras1);
    // dezaloc oras2
    free(oras2);
    // dezaloc lista de orase
    dezalocareorase(&listaorase);
    // dezaloc lista de rute
    dezalocarerute(&listarute);
    // dezaloc graful
    dezalocagraf2(graf);
    // dezaloc primul arc
    free(graf->x);
    // dezaloc structura grafului
    free(graf);
    // inchid fisierul de intrare
    fclose(in);
    // inchid fisierul de iesire
    fclose(out);
  }
  return 0;
}
