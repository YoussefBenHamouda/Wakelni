CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -g
LIBS = -lraylib -lopengl32 -lgdi32 -lwinmm
OBJ = src/main.o src/ui.o src/texte.o src/dates.o src/connexion.o src/inscription.o \
      src/utilisateurs.o src/produits.o src/stock.o src/formulaire.o \
      src/prix.o src/reglages.o src/donnees.o src/reservations.o src/panier.o \
      src/panneaupanier.o src/catalogue.o src/retrait.o src/mesreservations.o
HEADERS = src/ui.h src/texte.h src/dates.h src/donnees.h src/connexion.h src/inscription.h \
          src/utilisateurs.h src/produits.h src/stock.h src/formulaire.h \
          src/prix.h src/reglages.h src/reservations.h src/panier.h \
          src/panneaupanier.h src/catalogue.h src/retrait.h src/mesreservations.h

wakelni.exe: $(OBJ)
	$(CC) $(OBJ) -o wakelni.exe $(LIBS)

DEMO_OBJ = src/demo.o src/utilisateurs.o src/produits.o src/reservations.o src/prix.o \
           src/texte.o

demo.exe: $(DEMO_OBJ)
	$(CC) $(DEMO_OBJ) -o demo.exe $(LIBS)

# memory check: the same app, but each .c is compiled with memoire.h first (.m.o files)
MEMOIRE_OBJ = $(OBJ:.o=.m.o) src/memoire.o

memoire: wakelni-memoire.exe

wakelni-memoire.exe: $(MEMOIRE_OBJ)
	$(CC) $(MEMOIRE_OBJ) -o wakelni-memoire.exe $(LIBS)

src/%.m.o: src/%.c $(HEADERS) src/memoire.h
	$(CC) $(CFLAGS) -include src/memoire.h -c $< -o $@

src/%.o: src/%.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f src/*.o wakelni.exe demo.exe wakelni-memoire.exe
