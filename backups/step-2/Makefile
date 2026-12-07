CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -g
LIBS = -lraylib -lopengl32 -lgdi32 -lwinmm
OBJ = src/main.o src/ui.o src/connexion.o src/inscription.o src/utilisateurs.o
HEADERS = src/ui.h src/texte.h src/donnees.h src/connexion.h src/inscription.h src/utilisateurs.h

wakelni.exe: $(OBJ)
	$(CC) $(OBJ) -o wakelni.exe $(LIBS)

src/%.o: src/%.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f src/*.o wakelni.exe
