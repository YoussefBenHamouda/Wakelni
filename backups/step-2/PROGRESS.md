# PROGRESS.md

## Done

### Step 0 (7 Dec 2026)
- Read the 6 PDFs, wrote `LESSONS.md`.
- Proposed files and structs, asked 21 questions. The answers are written into `SPEC.md`
  and `CLAUDE.md`.

### Step 1 (7 Dec 2026), waiting for your test
- raylib 5.5 checked (MSYS2 UCRT64, GCC 15.2): a test window compiles and opens.
- Inter 4.1 Regular and Bold (+ its license) in `assets/fonts/`, from the official release
  https://github.com/rsms/inter/releases/tag/v4.1 (file `Inter-4.1.zip`, folder `extras/ttf/`).
  Free font, SIL Open Font License 1.1.
- `Makefile`, `src/main.c`, `src/ui.h/.c`, `src/connexion.h/.c`: window 1280 x 720 and the login
  screen. Boxes: click or Tab to choose, typing, Backspace, hidden password, 30 chars max,
  no space in the username. Buttons only get darker under the mouse; clicks and Enter do
  nothing yet (step 2).
- Font sizes measured on the image: 28, 64, 34, 18 (Bold); 20, 16 (Regular).
- Buttons 40 px high (SPEC wins over the image, which has 48 px).
- You decided: text too long for its box shows only its end (the last letters that fit).

### Step 2 (7 Dec 2026), done in the steps 2-7 run
- New files: `src/texte.h` (TAILLE_TEXTE_MAX), `src/utilisateurs.h/.c` (user list, djb2 hash,
  save/load `data/users.dat`), `src/donnees.h` (all lists + logged-in user),
  `src/inscription.h/.c` (registration screen). `connexion.c` now logs in. `main.c` switches
  screens and draws the side menu (Log out works).
- Errors are written in red on the label line, right side ("Required.", "Already taken.",
  "Wrong username or password.").
- My choices (tell me if you want otherwise): after "Create account" you are logged in
  directly; role "Buyer" and shop type "Bakery" are chosen by default.
- Tested: compiles with no warning; a small test program saved, freed and reloaded 2 users,
  checked djb2("abc") = 193485963 and case-sensitive search. The app opens.
  Not tested by me: clicking and typing in the window.

## Decisions (short list; details in SPEC.md and CLAUDE.md)
- Explain pages: keep writing them, do not wait for me; list unread ones below.
- Files (`fopen`, `fwrite`, `fread`, `fclose`) allowed, explain page `explain/files.html` at step 2.
- No stack or queue for now. If a later feature needs one: explain page first, then use it.
- Numbers to text with raylib's `TextFormat`.
- No `tolower`, `enum`, `bool`, `static`. Include guards yes.
- French identifiers in lesson style, interface in English.
- SPEC wins over the images (badge = total reduction from the original price).
- Cart lines: "-", "+", red "x". Fixed menu order. Pickup panel on "My stock" only.
- Meals = light pink, Groceries = light lavender.
- Screens with no image: same style, no pop-up windows.
- Prices rounded down. Time left compared in seconds; "N h left" or "N min left".
- "Available quantity" field (>= 1 when adding, >= 0 when editing). Reserved products can be edited,
  but not their expiry while a reservation is active.
- New reservation each time, codes from a counter skipping active codes.
- Confirmation before Delete and before any cancel. Pickup "Find" only finds active codes of the shop.
- Text fields max 30 chars, no spaces in usernames, usernames case-sensitive.
- Tab = next field, Enter = submit.
- Discount hours 1 to 999; automatic discount ON by default in the form.
- Reservation lines copy the product name and fixed price.
- Sorted product list rebuilt only when data, search, category or expiry changes.

## Proposed structure (from step 0, may still change)
`Makefile`, `src/main.c`, `src/ui.c/.h`, one `.c/.h` per data list (utilisateurs, produits,
reservations, panier), `prix`, `dates`, and one file per screen. Data in `data/*.dat`.
Structs: `TypeUtilisateur`, `TypeProduit`, `TypeReservation`, `TypeLigne`, `TypeRemises`, each
list made of cells `{ donnee; suivant }` like the lessons. Links between lists use ids, not pointers.

## Left
- Step 1: your check against `design/Log in.png`.
- Steps 2 to 7.

## Open points
- The project is inside OneDrive, which can lock files while syncing. Moving it out
  (for example to `C:\dev\Wakelni`) is still your choice.
- `mingw32-make clean` needs the MSYS2 UCRT64 terminal (PowerShell has no `rm`).

## Explain pages not read yet
- `explain/raylib.html`
- `explain/clavier-souris.html`
- `explain/fichiers-separes.html`
- `explain/makefile.html`
- `explain/files.html` (step 2)
- `explain/hachage.html` (step 2)
