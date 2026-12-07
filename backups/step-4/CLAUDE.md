# Wakelni: working rules

Wakelni is my student project: a C desktop app to rescue near-expiry food.
SPEC.md says what to build. The images in `design/` show how it looks.
My course PDFs are in `lessons/`. I am a beginner and I must understand all the code.

## Do not decide for me
- Build only what SPEC.md describes. No extra feature, screen, button, setting or library.
- Do not remove or simplify a feature on your own.
- If something is missing, unclear, contradictory or technically a bad idea, stop and ask me.
  Tell me honestly, give the options and which one you recommend, then wait.
- Work on one step of the plan at a time. After each step, stop and tell me how to test it.
  Do not start the next step until I say so.
- Never say something works if you have not compiled and checked it. Say what you could not test.

## Stay with my lessons
- At step 0, read every PDF in `lessons/` and write a detailed `LESSONS.md`: the notions covered,
  and the way they are written (naming, structs, list, stack, queue and file functions).
- After step 0, rely on `LESSONS.md`. Reopen a PDF only if something is missing from it.
- Each step may be a new session: read `PROGRESS.md` first, and update it when a step ends
  (what is done, what I decided, what is left).
- Write the code the way my lessons do.
- Allowed outside the lessons: raylib (including `TextFormat` to turn numbers into text),
  `time.h`, password hashing, splitting into several files (with include guards), a Makefile,
  file functions (`fopen`, `fclose`, `fwrite`, `fread`), and stacks and queues, only when a
  feature really needs one.
- Not allowed: `tolower` / `toupper` (write our own), `enum` (use `#define`), `bool` (use `int`
  0/1), `static`.
- Anything else outside the lessons: ask me first.
- For every notion outside the lessons (including the allowed ones), create a visual page
  `explain/<topic>.html` at the step that first uses it
  (not all at once). Do not wait for me to read it: keep going, and list every page I have
  not read yet in `PROGRESS.md` ("Explain pages not read yet"). I will say when I read one.
  Each page: simple words, large diagrams (memory boxes, arrows, screen coordinates),
  a step-by-step example, then where it appears in my code. It must open offline.

## How the code should look
- Plain C, simple and direct, at the level of my lessons.
- Short functions, clear names, one naming style everywhere: French identifiers in the style of
  my lessons (`insererTete`, `suivant`, `TypeProduit`). Interface text stays in English.
- Drawing helpers (buttons, text boxes, scrolling) go in `ui.c`, apart from data logic.
- Few comments, only where the reason is not obvious. No banner comments, no emoji,
  no comment that repeats the code.
- No clever tricks, no unused functions, no "for later" code.
- Check every `malloc` and `fopen`. Free everything that is allocated.
- Compile with `-std=c11 -Wall -Wextra -g` and leave no warning.
