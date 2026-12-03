# TinyDPLL

A terminal SAT solver using the DPLL algorithm. It reads Boolean formulas in
DIMACS CNF format.

The Boolean satisfiability problem (SAT) asks whether there is an assignment
of true or false to each variable that makes a logical formula true. A formula
is satisfiable (`SAT`) if such an assignment exists; otherwise it is
unsatisfiable (`UNSAT`). This solver uses conjunctive normal form (CNF), where
a formula is an AND of clauses and each clause is an OR of literals. DPLL
searches for a satisfying assignment by propagating forced values and
branching on unassigned variables.

## Build

```sh
make
```

This builds the solver as `build/tinydpll` and the formula generator as
`build/generate`.

## Solve

```sh
build/tinydpll path/to/formula.cnf
```

The solver prints `SAT` and a satisfying assignment, or `UNSAT`.

## Generate CNF

```sh
build/generate --vars 50 --clauses 200 --seed 42
```

By default, generated files are written to `tests/cnf`. Use `--help` to see
all options, including clause-length bounds, output path, and file count.

## Test

```sh
make test
```

## DIMACS CNF

Each clause is a space-separated list of literals ending in `0`. Positive
integers represent variables; negative integers represent their negations.

```none
c (x1 OR x2) AND (NOT x1 OR x3)
p cnf 3 2
1 2 0
-1 3 0
```
