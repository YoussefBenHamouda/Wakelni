# Wakelni: specification

## 1. Scope
- One local desktop app for Windows (MSYS2 UCRT64, GCC, Makefile). One developer.
- Buyers and sellers use the same computer and the same data files. No server, no internet.
- Two roles only: buyer and seller. No admin, no seller approval.
- No online payment: the buyer pays at the shop.
- No tree. Use linked lists. No stack or queue for now. If a feature asked for later needs one,
  use it, after its explain page.
- Interface text in English. Currency TND with 3 decimals.
- Graphics with raylib only. Do not use raygui: write our own small button, text box and
  card functions so the app matches the images.

## 2. Design
Window fixed at 1280 x 720. Font Inter, Regular and Bold, in `assets/fonts/`
(ask me to download it). Follow the images in `design/`.

| Use | Color |
|---|---|
| Main buttons | #1B7F5C |
| Side menu, login left half | #146146 |
| Urgency, discount badge | #E86F2C |
| Light green badge and secondary buttons | #D8F3E5, text #0F5132 |
| Delete, cancel, errors | #D9383A |
| Background | #F6F7F4 |
| Cards, panels | #FFFFFF |
| Text, muted text | #1E2421, #626E68 |

- Side menu 220 px wide on the left. Right panel 300 px (cart for buyer, pickup for seller).
- Rounded cards (radius about 20 px) with a soft shadow. Pill-shaped buttons, 40 px high.
- No product photos. The top of a card is a colored band with the category name.
- Lists longer than the screen scroll with the mouse wheel.
- Every empty list shows a short sentence. Every error is shown in red near its cause.
- When this SPEC and an image disagree, this SPEC wins.
- Card band colors: Bakery beige, Dairy light blue, Produce light green (as in the images),
  Meals light pink, Groceries light lavender.
- Menus keep a fixed order (the order written in this SPEC). Only the highlight moves.
- The seller's pickup panel is shown on "My stock" only. "Discount settings" uses the full
  width, as in its image.
- Screens with no image (registration, product form, "My reservations", confirmations) use the
  same pieces and style. No pop-up windows: the product form and every confirmation replace the
  main area. The product form has a "Cancel" button; registration has "Back to log in".
- Text boxes: click to focus, Backspace deletes, Tab goes to the next field, Enter submits.

## 3. Accounts
- Login screen: username, password (hidden), "Log in", "Create an account".
- Registration: role, username, password. A seller also gives shop name, neighborhood
  and shop type (bakery, shop, supermarket).
- Usernames are unique. No field may be empty.
- Text fields hold at most 30 characters. Spaces are allowed, except in the username.
  Usernames are case-sensitive. No minimum password length. Shop names need not be unique.
- Passwords are saved as a hash (djb2), never as text.

## 4. Seller
Menu: "My stock", "Discount settings", "Log out".

**Product form** (add and edit): name, category (bakery, dairy, produce, meals, groceries),
original price, listed price (0 = free, never above the original), "Available quantity"
(at least 1 when adding, can be 0 when editing), expiry date and time (must be in the future),
automatic discount on or off (on by default).
Expiry is typed in two text boxes, `DD/MM/YYYY` and `HH:MM`. No calendar. Reject
impossible dates.

**My stock:** name, available quantity, time left, current price, Edit, Delete (asks to
confirm). Expired products are marked "Expired". A product with an active reservation
cannot be deleted. It can be edited, but its expiry cannot change while a reservation is
active, and the reserved price stays fixed.

**Discount settings:** 3 steps per shop (hours before expiry, discount percent).
Hours are whole numbers from 1 to 999 and must go down. Percent goes from 1 to 100 and must
go up. "Save" and "Reset to default".
Default: 24 h = 30%, 6 h = 60%, 2 h = 100%.

**Pickup panel:** type the code, "Find", see buyer, items and total, then "Confirm pickup"
or "Cancel reservation" (asks to confirm). "Find" only finds active codes of the seller's own
shop, upper or lower case ("wk-123" works). Otherwise it shows in red
"No active reservation with this code."

## 5. Price rule
- Discount off: current price = listed price.
- Discount on: take the step with the smallest hour limit that is still >= hours left.
  Current price = listed price x (100 - percent) / 100, rounded down (integer division).
- Time left is compared in seconds: with 2 h 30 left, the 6 h step applies.
- Time left is shown as "N h left" (rounded down), or "N min left" under 1 h.
- No step applies: current price = listed price.
- Store money as whole millimes (integer), to avoid rounding errors.

## 6. Buyer
Menu: "Browse", "My reservations", "Log out".

**Browse:** search by name (ignores upper/lower case), category buttons, cards sorted by
expiring soonest, 2 per row. A card shows category, discount or "Free" badge, name, shop,
neighborhood, time left, original price crossed out, current price, "Add".
The badge shows the total reduction from the original price, rounded to a whole percent.
It appears whenever the current price is below the original; "Free" when the current price is 0.
The sorted list is rebuilt only when data, search, category or expiry changes, not at every frame.
Expired products and products with 0 available are hidden.

**Cart:** change quantity or remove a line, total, "Reserve". Never more than available.
Each cart line has "-" and "+" buttons and a red "x". Going down to 0 removes the line.
The cart is emptied at logout.

**Reserve:**
- One reservation and one code per shop. Code format `WK-123`, unique among active ones.
  Codes come from a counter (001, 002, ...) that skips codes still active.
  Reserving again at a shop where the buyer already has an active code creates a new one.
- The quantity is removed from available stock immediately (held for this buyer).
- The price is fixed at the moment of reserving. Each reservation line copies the product
  name and that price, so it still shows after the product is deleted.
- If a product is no longer available, reserve nothing and say which one.
- After reserving, open "My reservations" so every new code is visible.

**My reservations:** code, shop, items, total, status, "Cancel" if active (asks to confirm).

## 7. Reservation status
active -> picked up (seller confirms)
active -> cancelled (buyer or seller)
active -> expired (the earliest expiry among its products has passed)

Cancelled and expired give the quantity back. Picked up does not.
Check expiry at startup, at login and every minute.

## 8. Saving
Binary files in `data/` (users, products, reservations with their lines), using `fwrite`
and `fread`. Save after every change. Pointers read from a file are meaningless: rebuild
the lists after loading. A missing file means an empty list.

## 9. Order of work (stop after each step)
0. Read the lessons, write `LESSONS.md`, propose files and structs, ask your questions.
   No code yet.
1. Window and login screen only, so I can compare it with the image.
2. Registration, login, saving users.
3. Seller stock and product form.
4. Discount settings and price rule.
5. Browse, search, cart, reserve.
6. Pickup, my reservations, expiry.
7. Demo data (about 30 products, with expiry dates relative to today) and a final memory
   check. Note that AddressSanitizer does not work with MinGW GCC: propose another way.

## 10. Later, only if I ask
Waitlist when stock is 0, undo for edit and delete, statistics screen, more filters
(max price, neighborhood, free only, shop type), more sorting (lowest price, highest
discount, smart score). Do not prepare code for these now.
