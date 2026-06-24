/* ANTONIE Aureliu Valentin 314 CB */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "declarari.h"

// aceasta functie imi adauga muchia de la oras1 la oras2 la graf
void adaugaremuchie(FILE *in, int oras1, int oras2, TGL **g) {
  AArc *p = (*g)->x + oras1;
  while (*p && (*p)->d < oras2)
    p = &(*p)->urm;
  // aloc arcul de la oras1 la oras2
  AArc aux = (TCelArc *)calloc(sizeof(TCelArc), 1);
  // verific daca alocarea avut succes
  if (aux == NULL)
    exit(1);
  // fac legaturile
  aux->urm = *p;
  *p = aux;
  // destinatie este oras2
  aux->d = oras2;
  // aloc lista de tronsoane
  TLista lista = (TLista)calloc(1, sizeof(TCelula));
  if (lista == NULL)
    exit(1);
  // verific daca alocarea avut succes
  TLista auxiliar = lista;
  TLista auxiliar2 = auxiliar;
  int nr = 0;
  // citesc numarul de tronsoane
  fscanf(in, "%d", &nr);
  aux->nr = nr;
  float graduzura = 0;
  // citesc primul grad de uzura si il bag in lista
  fscanf(in, "%f", &graduzura);
  lista->graduzura = graduzura;
  lista->uzuraananterior = lista->graduzura;
  // citesc urmatoarele nr - 1 grade de uzura si le bag in lista
  int j = 2;
  for (j = 2; j <= nr; j++) {
    fscanf(in, "%f", &graduzura);
    // aloc celula din lista
    TCelula *celula = (TCelula *)calloc(1, sizeof(TCelula));
    // verific daca alocarea a avut succes
    if (celula == NULL)
      exit(1);
    // pun informatiile in celula
    celula->graduzura = graduzura;
    celula->uzuraananterior = celula->graduzura;
    auxiliar->urm = celula;
    auxiliar2 = auxiliar;
    auxiliar = auxiliar->urm;
    auxiliar->pre = auxiliar2;
  }
  aux->lista = lista;
  // pentru arcul invers (de la oras2 la oras1)
  // fac aproape la fel, numai ca lista de tronsoane va fi inversa
  p = (*g)->x + oras2;
  while (*p && (*p)->d < oras1)
    p = &(*p)->urm;
  aux = (TCelArc *)calloc(sizeof(TCelArc), 1);
  if (aux == NULL)
    exit(1);
  aux->urm = *p;
  *p = aux;
  aux->d = oras1;
  lista = (TLista)calloc(1, sizeof(TCelula));
  if (lista == NULL)
    exit(1);
  TLista auxiliar1 = lista;
  auxiliar2 = auxiliar1;
  aux->nr = nr;
  lista->graduzura = auxiliar->graduzura;
  lista->uzuraananterior = lista->graduzura;
  auxiliar = auxiliar->pre;
  for (j = 2; j <= nr; j++) {
    TCelula *celula = (TCelula *)calloc(1, sizeof(TCelula));
    if (celula == NULL)
      exit(1);
    celula->graduzura = auxiliar->graduzura;
    celula->uzuraananterior = celula->graduzura;
    auxiliar1->urm = celula;
    auxiliar2 = auxiliar1;
    auxiliar1 = auxiliar1->urm;
    auxiliar1->pre = auxiliar2;
    auxiliar = auxiliar->pre;
  }
  aux->lista = lista;
}

// aceasta functie cauta index-ul corespunzator sirului de caractere oras in lista de orase
int cautaindex(TLista2 lista, char *oras) {
  while (lista != NULL) {
    if (strcmp(lista->numeoras, oras) == 0)
      return lista->index;
    lista = lista->urm;
  }
  return 0;
}

// aceasta functie imi adauga un oras la lista de orase
void adaugoras(TLista2 *final, char *oras) {
  // aloc celula din lista
  TCelula2 * or = (TCelula2 *)calloc(1, sizeof(TCelula2));
  // verific daca alocarea a avut succes
  if (or == NULL)
    exit(1);
  // pun informatiile in celula
  or->numeoras = calloc(105, sizeof(char));
  if (or->numeoras == NULL)
    exit(1);
  or->index = (*final)->index + 1;
  or->d = 1000000;
  strcpy(or->numeoras, oras);
  (*final)->urm = or ;
  (*final) = (*final)->urm;
  (*final)->urm = NULL;
}

// aceasta funcite imi adauga o ruta in lisa de rute
void adaugaruta(TLista3 *final, int indexoras1, int indexoras2) {
  // aloc ruta (celula din lista de rute)
  TCelula3 *ruta = (TCelula3 *)calloc(1, sizeof(TCelula3));
  // verific daca alocarea a avut succes
  if (ruta == NULL)
    exit(1);
  // pun informatia in celula
  ruta->indexoras1 = indexoras1;
  ruta->indexoras2 = indexoras2;
  (*final)->urm = ruta;
  (*final) = (*final)->urm;
}

// aceasta functie imi modifica graful conform cerintei
void modifgraf(TGL **g) {
  AArc l;
  int i;

  for (i = 1; i <= (*g)->n; i++) {
    l = (*g)->x[i];
    for (; l != NULL; l = l->urm) {
      TLista lista = l->lista;
      int j = 1;
      for (j = 1; j <= l->nr; j++) {
        // daca gradul de uzura este nenul se dubleaza
        // daca nu este nici primul, nici ultimul
        // va fi Max / 2 dintre vecinii listei sale
        // daca este ultimul
        // va fi Max / 2 dintre vecinul la stanga din lista sa si primele noduri din listele nodurilor vecine nodului destinatie
        // daca este primul
        // va fi Max / 2 dintre vecinul la dreapta din lista sa si ultimele noduri din listele nodurilor vecine nodului sursa
        if (lista->graduzura != 0) {
          lista->graduzura = lista->uzuraananterior * 2;
          if (lista->graduzura > 100)
            lista->graduzura = 100;
        } else {
          if (j != 1 && j != l->nr) {
            TLista aux = lista->pre;
            float Max = aux->uzuraananterior;
            aux = lista->urm;
            if (aux->uzuraananterior > Max)
              Max = aux->uzuraananterior;
            lista->graduzura = Max / 2;
          } else if (j == l->nr) {
            float Max = 0;
            TLista aux;
            if (lista->pre != NULL) {
              aux = lista->pre;
              Max = aux->uzuraananterior;
            }
            AArc auxarc = (*g)->x[l->d];
            for (; auxarc != NULL; auxarc = auxarc->urm) {
              aux = auxarc->lista;
              if (aux->uzuraananterior > Max)
                Max = aux->uzuraananterior;
            }
            lista->graduzura = Max / 2;

          } else {
            float Max = 0;
            TLista aux;
            if (lista->urm != NULL) {
              aux = lista->urm;
              Max = aux->uzuraananterior;
            }
            AArc auxarc = (*g)->x[i];
            for (; auxarc != NULL; auxarc = auxarc->urm) {
              aux = auxarc->lista;
              if (aux->uzuraananterior > Max && aux != lista)
                Max = aux->uzuraananterior;
            }
            lista->graduzura = Max / 2;
          }
        }
        lista = lista->urm;
      }
    }
  }

  for (i = 1; i <= (*g)->n; i++) {
    l = (*g)->x[i];
    for (; l != NULL; l = l->urm) {
      TLista lista = l->lista;
      int j = 1;
      for (j = 1; j <= l->nr; j++) {
        lista->uzuraananterior = lista->graduzura;
        lista = lista->urm;
      }
    }
  }
}

// printeaza orasul (sir de caractere) stiind indexul lui
void printoras(TLista2 lista, int index, FILE *out) {
  while (lista != NULL) {
    if (lista->index == index) {
      fprintf(out, "%s ", lista->numeoras);
      break;
    }
    lista = lista->urm;
  }
}

// afiseaza muchiile, impreuna cu listele care contin gradele de uzura
void afisare(TGL *g, TLista2 lista2, FILE *out, TLista3 listarute) {
  AArc l;
  int i = 1;
  for (i = 1; i <= g->n; i++) {
    l = g->x[i];
    for (; l != NULL; l = l->urm) {
      TLista lista = l->lista;
      int ok = 0;
      if (listarute != NULL && i == listarute->indexoras1 &&
          l->d == listarute->indexoras2) {
        printoras(lista2, i, out);
        printoras(lista2, l->d, out);
        fprintf(out, "%d ", l->nr);
        ok = 1;
      }
      int j = 1;
      for (j = 1; j <= l->nr; j++) {
        lista->uzuraananterior = lista->graduzura;
        if (ok == 1)
          fprintf(out, "%.2f ", lista->graduzura);
        lista = lista->urm;
      }
      if (ok == 1) {
        fprintf(out, "\n");
        i = 0;
        listarute = listarute->urm;
      }
    }
  }
}

// afiseaza rutele pastrate
void rutepastrate(TGL *g, TLista2 lista2, float grad, FILE *out,
                  TLista3 listarute) {
  AArc l;
  int index = 0;
  int i = 1;
  for (i = 1; i <= g->n; i++) {
    l = g->x[i];
    for (; l != NULL; l = l->urm) {
      int ok = 0;
      TLista lista = l->lista;
      if (listarute != NULL && i == listarute->indexoras1 &&
          l->d == listarute->indexoras2) {
        ok = 1;
        index++;
      }
      float medie = 0;
      int j = 1;
      for (j = 1; j <= l->nr; j++) {
        lista->uzuraananterior = lista->graduzura;
        if (ok == 1)
          medie += lista->graduzura;
        lista = lista->urm;
      }
      if (l->nr && ok == 1) {
        medie /= l->nr;
        if (medie < grad)
          fprintf(out, "%d ", index);
        i = 0;
        listarute = listarute->urm;
      }
    }
  }
}

// dezaloca lista de orase
void dezalocareorase(TLista2 *listaorase) {
  while ((*listaorase) != NULL) {
    TLista2 lista = (*listaorase);
    (*listaorase) = (*listaorase)->urm;
    free(lista->numeoras);
    free(lista);
  }
}

// dezaloca lista de rute
void dezalocarerute(TLista3 *listarute) {
  while ((*listarute) != NULL) {
    TLista3 lista = (*listarute);
    (*listarute) = (*listarute)->urm;
    free(lista);
  }
}

// dezaloca graful, impreuna cu listele care contin gradele de uzura
void dezalocagraf(TGL *g) {
  AArc l;
  int i = 1;
  for (i = 1; i <= g->n; i++) {
    l = g->x[i];
    while (l != NULL) {
      AArc aux2 = l;
      TLista lista = l->lista;
      int j = 1;
      for (j = 1; j <= l->nr; j++) {
        TLista aux = lista;
        lista = lista->urm;
        free(aux);
      }
      l = l->urm;
      free(aux2);
    }
  }
}

// aceasta functie imi adauga muchia de la oras1 la oras2 la graf
void adaugaremuchie2(FILE *in, int oras1, int oras2, TGL2 **g, int cost) {
  AArc2 *p = (*g)->x + oras1;
  while (*p && (*p)->d < oras2)
    p = &(*p)->urm;
  // aloc arcul de la oras1 la oras2
  AArc2 aux = (TCelArc2 *)calloc(sizeof(TCelArc2), 1);
  // verific daca alocarea a avut succes
  if (aux == NULL)
    exit(1);
  // fac legaturile
  aux->urm = *p;
  *p = aux;
  // scriu informatia
  aux->d = oras2;
  aux->cost = cost;

  p = (*g)->x + oras2;
  while (*p && (*p)->d < oras1)
    p = &(*p)->urm;
  // aloc arcul de la oras2 la oras1
  aux = (TCelArc2 *)calloc(sizeof(TCelArc2), 1); 
  // verific daca alocarea a avut succes
  if (aux == NULL)
    exit(1);
  // fac legaturile
  aux->urm = *p;
  *p = aux;
  // scriu informatia
  aux->d = oras1;
  aux->cost = cost;
}

// aceasta functie imi adauga in set orasul cu indexul index
void actualizarenod(TLista2 *listaorase, int index) {
  while ((*listaorase) != NULL) {
    if ((*listaorase)->index == index) {
      if ((*listaorase)->d == 1000000)
        (*listaorase)->d = 0;
      (*listaorase)->inset = 1;
      break;
    }
    (*listaorase) = (*listaorase)->urm;
  }
}

// aceasta functie imi gaseste distanta minima de la orasul start la orasul cu indexul index
int costgasire(TLista2 listaorase, int index) {
  while (listaorase != NULL) {
    if (listaorase->index == index) {
      return listaorase->d;
    }
    listaorase = listaorase->urm;
  }
  return 100000;
}

// aceata functie de update la distanta dintre orasul cu indexul start si orasul cu indexul index
void modifcost(TLista2 *listaorase, int index, int cost, int start,
               TLista2 lista) {
  while ((*listaorase) != NULL) {
    if ((*listaorase)->index == index &&
        cost + costgasire(lista, start) < (*listaorase)->d) {
      (*listaorase)->d = cost + costgasire(lista, start);
      (*listaorase)->start = start;
      break;
    }
    (*listaorase) = (*listaorase)->urm;
  }
}

// aceasta functie cauta muchia cu cost minim, care porneste dintr-un nod aflat in set, catre alt nod care nu se afla in set 
int cautanod(TLista2 listaorase, int *nodstart) {
  int Min = 1000000;
  int nod = 0;
  while (listaorase != NULL) {
    if (listaorase->inset == 0 && listaorase->d < Min) {
      Min = listaorase->d;
      nod = listaorase->index;
      *nodstart = listaorase->start;
    }
    listaorase = listaorase->urm;
  }
  return nod;
}

// aceasta functie marcheaza muchia "buna de afisat"
void rutaok(TLista3 *listarute, int indexoras1, int indexoras2) {
  while ((*listarute) != NULL) {
    if ((*listarute)->indexoras1 == indexoras1 &&
        (*listarute)->indexoras2 == indexoras2) {
      (*listarute)->ok = 1;
    }
    if ((*listarute)->indexoras1 == indexoras2 &&
        (*listarute)->indexoras2 == indexoras1) {
      (*listarute)->ok = 1;
    }
    (*listarute) = (*listarute)->urm;
  }
}

// aceasta functie printeaza muchiile care satisfac cerinta
void printrute(TLista3 listarute, TLista2 lista, FILE *out) {
  while (listarute != NULL) {
    if (listarute->ok == 1) {
      printoras(lista, listarute->indexoras1, out);
      printoras(lista, listarute->indexoras2, out);
      fprintf(out, "\n");
    }
    listarute = listarute->urm;
  }
}
// aceasta functie dezaloca graful

void dezalocagraf2(TGL2 *g) {
  AArc2 l;
  int i = 1;
  for (i = 1; i <= g->n; i++) {
    l = g->x[i];
    while (l != NULL) {
      AArc2 aux = l;
      l = l->urm;
      free(aux);
    }
  }
}
