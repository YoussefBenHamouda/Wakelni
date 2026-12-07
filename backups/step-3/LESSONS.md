# LESSONS.md

Summary of the six course PDFs in `lessons/` (SUP'COM, Dr. Nesrine Zaghdoud).
After step 0, the code relies on this file. A PDF is reopened only if something is missing here.

Files read:

| File | Title | Pages |
|---|---|---|
| 1-C_programming.pdf | Les bases | 33 |
| 2-C_programming.pdf | Tableaux, chaines, fonctions | 50 |
| 3-pointeurs.pdf | Pointeurs et gestion de la memoire | 29 |
| 4-C_programming.pdf | Enregistrements (struct) | 29 |
| 5-C_programming.pdf | Les listes | 30 |
| Les arbres.pdf | Les arbres | 34 |

Image-only slides (types table, precedence, format specifiers, swap, double pointers,
calloc/realloc, separate files) were read from the rendered pages.

---

## 1. Basics (PDF 1)

**Program layout**
```c
#include <stdio.h>
int main()
{
      printf("Bonjour !\n");
      return 0;
}
```
- `#include` first, then `main`, then the other functions.
- `return 0` means "ended without error". `return 1` or `return -1` is used for errors.
- Compilation: `.c` -> object file `.o` -> linker -> `.exe`.

**Variables**
- `type identificateur;` or `type identificateur = valeur;`
- Several on one line: `float x, y=2.0;`
- Names: letters, digits, `_`, start with a letter, case-sensitive, declared before use.
- Constants: `#define NB_ELEM_MAXI 100` (upper case) and `const int MULT = 5;`.

**Types** (table from the slides, Windows sizes)

| Type | Bytes | Format |
|---|---|---|
| char | 1 | %c |
| short | 2 | %d |
| int | 4 | %d |
| long | 4 | %ld |
| unsigned int / unsigned long | 4 | %u / %lu |
| float | 4 | %f |
| double | 8 | %lf |
| string | - | %s |
| hex | - | %x |

Note: `long` is 4 bytes on Windows, so it cannot hold a `time_t` (8 bytes).

**Operators**
- Arithmetic `+ - * / %`, relational `> >= < <= == !=`, logical `&& || !`.
- `++` and `--`, prefix and postfix (`y=x++` vs `y=++x`).
- Bitwise `& | ^ ~ << >>` (example with `unsigned int`).
- Compound assignment `+= -= *= /= %=`.
- Precedence: sign, then `* / %`, then `+ -`, then assignments (right to left).
- Casts: explicit `(double) a`, implicit `double b = a;`. Float to int truncates (`x = MULT * z;`).

**Conditions**: `if`, `if/else`, `else if`, nested `if`, `switch` with `case ...: break;` and `default:`,
ternary `sign = x > 0 ? 1 : -1;`.

**Loops**: `while`, `do { } while (...);`, `for (int i = 0; i < 10; ++i)`.
`break` is used. `goto` is shown for leaving nested loops (we will not use it).

## 2. Arrays, strings, functions (PDF 2)

**Arrays**
- `int tab[100];` indices 0 to 99, fixed size, no bound checking.
- `int tab[] = {1,2,3};` is allowed, `int tab[];` is not.
- Size constant with `#define`, and a test before use:
  `if (n > NB_ELEM_MAXI) { printf("Erreur, nombre trop grand !"); return 1; }`
- 2D: `int a[3][3] = {{1,2,3},{4,5,6},{7,8,9}};`

**Characters and strings**
- `char` holds an ASCII code (`'a'` is 97).
- A string is a `char` array ending with `'\0'`: `char nom[100];`, `char chaine[10] = "Alabama";`
- Reading: `scanf("%s", chaine)` (no `&`), `scanf("%10s", s)`, `fgets(chaine, 100, stdin)`
  (keeps the `'\n'`). `gets` is shown but is removed from C11 and must not be used.
- Writing: `printf("%s")`, `puts`, `fputs(chaine, stdout)`.
- `<string.h>`: `strcpy`, `strncpy`, `strcat`, `strncat`, `strcmp` (0 when equal), `strncmp`,
  `strchr`, `strrchr`, `strstr` (returns NULL if not found; position = `pos - chaine`), `strlen`.
- `<stdlib.h>`: `strtol(str, &end, 10)` (end points after the number), `strtoll`, `strtod`, `strtof`.
- `<ctype.h>`: `isalnum`, `isalpha`, `isdigit`, `islower`, `isupper`, `isspace`, `isxdigit`.
  (`tolower` / `toupper` are not in the lessons.)

**Functions**
- `typeRetour NomDeFonction(type1 nom1, type2 nom2)`. `void` = procedure.
- Prototype (declaration, ends with `;`) before `main`, definition after `main`.
- At most one return value. Local variables. Parameters passed by value (a copy).

**Separate files** (last slide)
```c
/* mymath.h */            /* mymath.c */                 /* main.c */
int add(int, int);        #include "mymath.h"            #include <stdio.h>
                          int add(int a, int b){         #include "mymath.h"
                              return a + b;              int main(){
                          }                                  printf("%d", add(1,2));
                                                         }
```
Header holds prototypes only. No include guard is shown.

## 3. Pointers and memory (PDF 3)

- Memory is bytes with addresses; a variable's address is the address of its first byte.
- Declaration `int *p;`, address `p = &x;`, access `*p = 3;` changes `x`.
- Swap by value fails; swap by address works: `void Newswap(int *a, int *b)` called with `Newswap(&A, &B);`.
- Common mistakes shown: wrong pointer type, `*ptr = 4` before init, `ptr = 4`.
- Double pointer `int **pp = &p;` (`*pp` is p, `**pp` is x).
- Array and pointer: an array name is the address of its first element; parameter `int t[]` or `int *t`;
  the function can change the elements. `cptr = word;`
- `malloc` with `sizeof`, cast and NULL test:
  ```c
  float *tab = (float *) malloc(n * sizeof(float));
  if (tab == NULL) {
     printf("Échec de l'allocation\n");
     return -1;
  }
  ```
- `free(tab);` with the address returned by the allocation.
- `calloc(n, sizeof(float))` sets all bytes to 0.
- `realloc(ptr, nouvelle_taille)` returns the new block; test it for NULL, then `free` the new pointer.
- Example with `char *address = (char*)malloc(50 * sizeof(char)); strcpy(address, "..."); free(address);`

## 4. Structures (PDF 4)

```c
struct point {
     float x,y;
     double z;
};                          /* do not forget the ; */
struct point P = {1.5, 2.5, 2.0};
P.x = 3;
```
- `typedef struct point { ... } Point3D;` then `Point3D P;`
- Structs containing structs (`struct Adresse adresseEmp;` -> `e1.adresseEmp.ville`)
  and arrays (`char nom[50]; int heures_travaillees[NB_Mois];`).
- Array of structs: `struct Etudiant repertoireEtud[N];` -> `repertoireEtud[i].nom`.
- Pointer members: `char *nom;` (with string literals or `malloc`).
- Pointer to struct: `Etudiant *p_etudiant = &e;` then `p_etudiant->nom`.
  Rule: `.` for a struct variable, `->` for a pointer to a struct.
- Dynamic: `p_etudiant = (Etudiant*)malloc(sizeof(Etudiant));`,
  array: `malloc(3*sizeof(Etudiant))` then `(p_etudiant+i)->nom`.
- `scanf(" %[^\n]", s)` reads a line with spaces.

## 5. Linked lists (PDF 5)

**Cell and empty list**
```c
typedef struct Cell {
    float donnee;
    struct Cell *suivant;
} TypeCellule;

TypeCellule *L = NULL;      /* liste vide */
```
L is the head; the last `suivant` is NULL. The data type is often `TypeDonnee` (`typedef int TypeDonnee;`).
The application slide puts the fields directly in the cell:
```c
typedef struct Cell {
    char nom[40];
    int telephone;
    char email[60];
    struct Cell *suivant;
} Etudiant;
```

**Functions, exactly as the lessons write them** (camelCase verbs, new head returned)
```c
TypeCellule *insererTete(TypeCellule *L, TypeDonnee x)
{
    TypeCellule *nouveau = malloc(sizeof(TypeCellule));
    if (nouveau == NULL) return L;
    nouveau->donnee = x;
    nouveau->suivant = L;
    return nouveau;
}
/* appel */  L = insererTete(L, 5);

TypeCellule *insererEnQueue(TypeCellule *L, TypeDonnee x) {
    TypeCellule *p, *nouveau = malloc(sizeof(TypeCellule));
    if (nouveau == NULL) return L;
    nouveau->donnee = x;
    nouveau->suivant = NULL;
    if (L == NULL) return nouveau;
    for (p = L; p->suivant != NULL; p = p->suivant) { }
    p->suivant = nouveau;
    return L;
}

void afficher(TypeCellule *L) {
    TypeCellule *p;
    for (p = L; p != NULL; p = p->suivant)
        printf("%f ", p->donnee);
}

TypeCellule *rechercher(TypeCellule *L, TypeDonnee x)
{
    TypeCellule *p = L;
    while (p != NULL && p->donnee != x)
        p = p->suivant;
    return p;   /* cellule trouvée ou NULL */
}

TypeCellule *supprimer(TypeCellule *L, TypeDonnee x) {
    TypeCellule *p = L, *prec = NULL;
    while (p != NULL && p->donnee != x) {
        prec = p;
        p = p->suivant;
    }
    if (p == NULL) return L;
    if (prec == NULL) L = p->suivant;
    else prec->suivant = p->suivant;
    free(p);
    return L;
}

void liberer(TypeCellule **pL) {
    TypeCellule *p;
    while (*pL != NULL) {
        p = *pL;
        *pL = (*pL)->suivant;
        free(p);
    }
}
/* appel */  liberer(&L);
```
- Inserting at the head reverses the input order.
- Complexity table: tail insert O(n) without a tail pointer, O(1) with one.
- One slide creates a cell and stops the program on failure: `exit(EXIT_FAILURE);`
- Doubly linked list: fields `precedent` and `suivant`; `insererTeteDouble`, `insererQueueDouble`,
  `supprimerDouble`, `afficherAllerRetour`, insertion between two cells.
- Exercises: length and sum, copy a list, delete all occurrences, concatenate,
  **insert into a sorted list**, delete last occurrence in a double list.

## 6. Trees (PDF "Les arbres")

Not used by Wakelni (SPEC: "No tree"). Covered: `TypeNoeud` with `fg` / `fd`, `creerNoeud`,
prefix / infix / postfix traversals, `taille`, `hauteur`, `nbFeuilles`, `estFeuille`,
BST search / insert / min / max / delete cases, AVL idea, `liberer(TypeNoeud **pr)`.
Useful ideas:
- "Représentation contiguë": links can be **indices or record numbers instead of pointers**,
  with -1 for "none", and this can be stored in a file. Wakelni uses this idea (ids) to link
  users, products and reservations in files.
- Functions returning a truth value return `int` (`return r != NULL && ...;`). No `bool`.

## 7. Not covered by the lessons

| Needed by Wakelni | In the lessons? |
|---|---|
| Stack (pile) | **No.** Never defined. |
| Queue (file) | **No.** Only *used* in the tree breadth-first slide (`File F = initialiserFile(); enfiler(&F, r); defiler(&F); estVide(F)`), never defined. |
| Files: `fopen`, `fclose`, `fwrite`, `fread` | **No.** `FILE *` appears only in the prototypes of `fgets` / `fputs` with `stdin` / `stdout`. |
| `time.h` (`time`, `mktime`, `struct tm`) | No (allowed by CLAUDE.md). |
| `sprintf` / `snprintf` (number to text) | No. |
| `tolower` / `toupper` | No. |
| `rand` / `srand` | No. |
| `enum`, `bool` / `stdbool.h`, `static` | No. |
| Include guards (`#ifndef X_H`) | No (part of "splitting into files", allowed). |
| Makefile | No (allowed). |
| Sorting algorithms | No (only "insert into a sorted list" as an exercise). |
| raylib, password hashing (djb2) | No (allowed). |

## 8. Style seen in the lessons

- Identifiers in **French**: `insererTete`, `rechercher`, `liberer`, `nouveau`, `suivant`, `donnee`, `prec`.
- Functions in camelCase (`insererEnQueue`, `nbFeuilles`, `estVide`). Types: `TypeCellule`,
  `TypeNoeud`, `TypeDonnee`, or a capitalized name (`Etudiant`, `Point3D`). Constants in upper case.
- `typedef struct Cell { ...; struct Cell *suivant; } TypeCellule;`
- Lists are passed as `TypeCellule *L`; functions that may change the head **return the new head**
  (`L = insererTete(L, x);`). Only `liberer` uses a double pointer.
- Loops: `for (p = L; p != NULL; p = p->suivant)` to walk, `while (p != NULL && ...)` to search.
- `malloc` results are tested against `NULL` right away; casts are sometimes written, sometimes not.
- Braces on the same line or the next line (both appear). Short functions.
- Code samples to avoid copying: `gets` (removed in C11), `printf("%d", pointer)`,
  missing `#include <stdlib.h>` before `malloc`.
