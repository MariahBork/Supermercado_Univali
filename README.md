# Supermarket System

A supermarket management system in **C++**, run in the terminal, built for Algorithms and
Programming II. It goes beyond a menu exercise: products and sales are **persisted to
files**, so the data survives between runs.

## What it does

**Login** — the system starts with an authentication screen.

**Product management**
- Register a product with name, price, sector and stock
- Delete a product
- List products by sector, sorted by name

**Sector management**
- Create and delete sectors (up to 15)

**Sales**
- Pick a sector, browse its products and add them to the cart
- Finish the sale, with the total and the items recorded

**Persistence** — products, sectors and completed sales are written to text files on exit
and read back on start, so nothing is lost when the program closes.

## Implementation notes

**Fixed-capacity arrays with `#define`.** The limits come from `#define MAX_PRODUTOS
1000`, `MAX_SETORES 15` and `MAX_COMPRAS 1000`. It is the straightforward approach for a
first-semester assignment: no dynamic allocation to manage, and bounds checks against
these constants.

**Bubble sort on the product listing.** Products of a sector are sorted by name using
bubble sort, the algorithm covered in class at that point.

**Functions instead of a class.** Everything is organised as free functions taking the
arrays as parameters. Writing the same program today would call for a `Produto` struct
and a `Supermercado` class holding the collections, so the state would not have to be
passed around by hand.

**Manual file I/O.** `salvarProdutos()`, `lerProdutos()` and their siblings write and
parse plain text, one record per line. No library beyond `<fstream>`.

## How to build and run

```bash
git clone https://github.com/MariahBork/Supermercado_Univali.git
cd Supermercado_Univali
g++ -std=c++17 main.cpp -o supermercado
./supermercado
```

The text files used for persistence are created in the working directory on first run.

## Structure

```
Supermercado_Univali/
└── main.cpp     login, menu, products, sectors, sales and file persistence
```

## What I would do differently

- **Replace `#define` with `constexpr`** — type-safe and scoped, instead of the
  preprocessor pasting numbers everywhere.
- **Use a `struct Produto`** rather than parallel arrays, which keeps name, price and
  stock together instead of in three arrays indexed by the same position.
- **Move to `std::vector`**, removing the fixed limits entirely.
- **Separate persistence into its own module**, so the storage format can change without
  touching the menus.
- **Hash the password.** It sits in a `#define` in the source today.

---

**Author:** Mariah Bork · Computer Science, Univali

## Live demo

> **Interactive simulator:** https://mariahbork.github.io/Supermercado_Univali/

The original is a terminal program, so the browser version is a faithful simulator: the
same menu, the same ten sectors, the same cart and the same payment rules (5% off for
cash, up to 3 installments interest-free, 10% above that). Nothing was rewritten — you
type and it answers, exactly like the compiled program.

## Starter catalogue

The program keeps its data in `.txt` files that are not versioned, so on a fresh clone
the ten sectors started empty and there was nothing to buy. `carregarCatalogoInicial()`
now seeds 29 products across the ten sectors on the first run only; once the files exist,
they take over and the routine does nothing.
