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

### Step 3 (7 Dec 2026)
- New files: `src/produits.h/.c` (product list, `data/products.dat`), `src/dates.h/.c`
  (check DD/MM/YYYY and HH:MM, leap years, "N h left"), `src/texte.c` (read whole numbers and
  prices), `src/formulaire.h/.c` (product form), `src/stock.h/.c` ("My stock" list, Edit,
  Delete with confirmation). `ui.c`: scrolling, money text, confirmation card, category colors.
- Prices typed like `2`, `2.5` or `2.500`, stored in millimes.
- My choices (tell me if you want otherwise): max price 999.999 TND and max quantity 999
  (bigger numbers would not fit safely in an `int` when multiplied); in the form, errors are
  written in red under each box; the confirmation buttons are "Yes, delete" and "No, go back".
- Tested: compiles with no warning; a test program checked 13 prices, 7 dates (29/02 leap
  year or not, 31/04, month 13...), 5 times, "2 h left / 59 min left / 0 min left / Expired",
  product delete + save + reload. The app opens. Not tested by me: clicks in the window.

### Step 4 (7 Dec 2026)
- New files: `src/prix.h/.c` (`TypeRemises`, default steps, `prixActuel`,
  `pourcentageReduction` for the badge), `src/reglages.h/.c` (Discount settings, full width).
- Each user now has a `remises` field (defaults given at registration). This changed the size
  of a user in `data/users.dat`: delete any old `data/` folder made before step 4.
- "My stock" now shows the current price (rule of SPEC 5).
- Errors on the label line: "1 to 999.", "Must go down.", "1 to 100.", "Must go up."
- My choice (tell me if you want otherwise): "Reset to default" only puts 24/30, 6/60, 2/100 back
  in the boxes; it is saved when you click "Save".
- Tested: compiles with no warning; a test program checked the price at 30 h, 24 h, 24 h + 1 s,
  2 h 30 (6 h step), 2 h + 1 s, 2 h, discount off, rounding down (1.001 x 70% = 0.700), and the
  badge rounding. Not tested by me: clicks in the window.
- No new explain page (integer division and casts are in your lessons).

### Step 5 (7 Dec 2026)
- New files: `src/reservations.h/.c` (reservations, each with its own list of lines, saved to
  `data/reservations.dat` as "reservation then its lines"; code counter WK-001..WK-999 that
  skips active codes), `src/panier.h/.c` (cart list, check, reserve: one reservation per shop),
  `src/donnees.c` (`prixDuProduit`: price with the seller's steps), `src/panneaupanier.h/.c`
  (cart panel), `src/catalogue.h/.c` (Browse: search, category pills, cards 2 per row,
  sorted list rebuilt only when needed). `texte.c`: our own `minuscule` and
  `contientSansCasse`. `main.c` reorganised: one struct `TypeEcrans` holds all screens.
- The sorted list is a second list whose cells point to products of the main list
  (insertion in a sorted list, as in the lessons exercise). It is rebuilt when the search
  text or category changes, after a reservation, when Browse opens, and when its first
  product expires.
- My choices (tell me if you want otherwise):
  - The cart panel is shown on Browse and on My reservations (SPEC: "right panel: cart for
    buyer"). The seller's pickup panel stays on "My stock" only.
  - Cart line: name and line price on top, then "-", "x2", "+" and a red "x".
  - Text too long for a card or cart line (name, shop) is cut and ends with "...".
  - Cart errors are written in red above Total: "No more available:" or
    "No longer available:" followed by the product name.
  - The search box shows the hint "Search by name" (as in the image).
- Tested: compiles with no warning; a test program checked the sorted order, that expired
  and 0-stock products are hidden, case-insensitive search ("cRoIs" finds "Croissants"),
  "too many" detection, reserve with 2 shops (2 codes, prices fixed, stock removed,
  earliest expiry kept), save + reload of the lines, the counter after 999 going back to 001.
  Not tested by me: clicks in the window.
- No new explain page (sorted insertion and pointers are in your lessons).

### Step 6 (7 Dec 2026)
- New files: `src/retrait.h/.c` (pickup panel on "My stock": code, Find, buyer, lines, total,
  Confirm pickup, Cancel reservation), `src/mesreservations.h/.c` (My reservations: newest
  first, code, shop, lines, total, status pill, Cancel if active).
- `reservations.c`: find an active code of the shop (upper/lower case), "is this product
  reserved?", cancel or expire (gives the quantity back), check expiry.
- Expiry is checked at startup, at login and every 60 seconds (`main.c`, raylib `GetTime`).
- "My stock": Delete on a reserved product writes in red in its row
  "Reserved: it cannot be deleted."; Edit of a reserved product refuses a new expiry
  ("Reserved: the expiry cannot change.").
- Every cancel asks to confirm, in the main area ("Yes, cancel" / "No, go back").
- My choices (tell me if you want otherwise): the pickup panel is hidden while the product form
  or a confirmation is shown (it stays on the "My stock" list); status pills: Active (green),
  Picked up (grey), Cancelled (red), Expired (orange).
- Tested: compiles with no warning; a test program checked that "wk-001" is found only by its
  own shop, "Wk-002" works, "wk-0021" does not, cancel gives the stock back and the code can no
  longer be found, a reservation expires after its product expires (stock back, status saved),
  and the code counter goes on. The app opens. Not tested by me: clicks in the window.
- No new explain page.

### Step 7 (7 Dec 2026)
- New file `src/demo.c` and Makefile target `demo.exe`. Run `mingw32-make demo.exe` then
  `./demo.exe`: it REPLACES everything in `data/` with 4 sellers (seller1..seller4), 2 buyers
  (buyer1, buyer2), all with password `demo`, 30 products whose expiry is counted from the
  moment you run it (one already expired, one with 0 left, one free, some with the discount
  off), and no reservation. Run it again before a demo so the times are fresh.
- Memory check (AddressSanitizer does not work with MinGW GCC; WSL does not start on this PC
  and Dr. Memory is not installed). What I did, without changing any project file: I compiled
  a copy of the app where `malloc` and `free` are replaced by two small counting functions
  (`-include compteur.h`), in my temporary folder. Results:
  - a scenario on the demo data (Browse rebuilt 21 times, cart, reserve in 4 shops, cancel,
    pickup, save + reload, deleting 26 products, expiry check, freeing everything):
    360 malloc, 360 free, 0 blocks not freed;
  - the whole app started on the demo data and closed normally: 67 malloc, 67 free, 0 not freed.
  - Limit: this counts only our own `malloc`/`free` (not raylib's), and the window test had
    no clicks. It does not find reads outside an array, which a real tool would.
- Proposal, your choice (not done): (a) install Dr. Memory (free Windows tool, it watches the
  real app while you click, no code change), or (b) add the counting check to the project
  (a `make memoire` target + an explain page), so you can rerun it yourself.
- You chose (a). Downloaded `DrMemory-Windows-2.6.20434.zip` (newest build, 13 Dec 2025,
  107 MB, fingerprint checked) from github.com/DynamoRIO/drmemory, unpacked in
  `C:\Users\youss\DrMemory` (outside the project). Result: Dr. Memory crashes inside itself
  before starting ANY program on this Windows (build 26300), even a 5-line "hello" program.
  It cannot check Wakelni on this PC; only the counting check above was done.
- Then you chose (b): `mingw32-make memoire` builds `wakelni-memoire.exe` (new files
  `src/memoire.h` and `src/memoire.c`, object files `src/*.m.o`). Run it from the MSYS2
  terminal, use the app, close the window: the last line says
  "Memoire : N malloc, N free, 0 blocs non liberes". The normal `wakelni.exe` is unchanged.
  New notions, explained in `explain/memoire.html`: a `#define` with a parameter, gcc's
  `-include`, `atexit`, `size_t`.
  Tested: builds with no warning; started on the demo data and closed normally:
  36 malloc, 36 free, 0 not freed. Not tested by me: a run with clicks.
- Tested: full rebuild with no warning; no `static`, `bool`, `enum`, `tolower`, `continue` in
  the code; every function is used; the demo program ran and wrote the 3 files.

### Course on the code (7 Dec 2026)
- `explain/course/`, open `index.html` (works offline): one page per `.c` with its `.h`, 8 pages
  that follow one action, files on disk, Makefile, notions outside the lessons, `CHECKLIST.md`.
- The code was not changed. If the code changes, the course does not update itself.
- Checked: the 195 functions the compiler sees each have a card; every non-empty source line is
  shown; the constants, global values and struct fields are each named in an explanation; internal
  links resolve. Not checked: that every sentence is right, the links that open the lesson PDFs at a
  slide, Back/Next clicked by hand (only driven by a script in headless Edge).
- Found while writing it, NOT fixed, your choice (details in `explain/course/index.html#bugs`):
  1. "Reserved: it cannot be deleted." stays on the row after the reservation ends.
  2. An expired product shows 0.000 TND on "My stock".
  3. Escape closes the app.
  4. A cancel can push a quantity above 999.
  5. A shop name of 30 very wide letters overflows the side menu.
  6. The badge can show -0% or -100% for a product that is not free.
  7. Totals overflow an `int` with huge values.
  8. Clicking the edge of the "Seller" pill also selects a text box.
  9. A comment in `panier.c` (lines 60-61) is wrong.
  10. A failed save is only reported in the terminal.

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
- Your test of steps 1 to 7 in the window (checklist given at the end of the run).
- Your answers: the choices marked "My choice" above.
- Section 10 of SPEC ("Later, only if I ask") is not started.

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
- `explain/temps.html` (step 3)
- `explain/defilement.html` (step 3)
- `explain/textformat.html` (step 3)
- `explain/memoire.html` (after step 7)
- `explain/course/index.html` and the pages it links to (the course)
