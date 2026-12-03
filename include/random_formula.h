#ifndef RANDOM_FORMULA_H
#define RANDOM_FORMULA_H

#include "types.h"
#include <algorithm>
#include <random>
#include <stdexcept>
#include <vector>

inline Formula generate_random_formula( int num_vars, int num_clauses, int min_clause_length, int max_clause_length, std::mt19937& random
) {
    if (num_vars < 0 || num_clauses < 0) {
        throw std::invalid_argument("Variable and clause counts must be non-negative");
    }
    if (min_clause_length < 1 || max_clause_length < min_clause_length) {
        throw std::invalid_argument("Clause length bounds must satisfy 1 <= min <= max");
    }

    std::uniform_int_distribution<int> clause_length(min_clause_length, max_clause_length);
    std::bernoulli_distribution positive_literal(0.5);
    std::vector<int> variables(num_vars);
    for (int i = 0; i < num_vars; ++i) {
        variables[i] = i + 1;
    }

    Formula formula;
    formula.reserve(num_clauses);
    for (int i = 0; i < num_clauses; ++i) {
        std::shuffle(variables.begin(), variables.end(), random);
        const int length = std::min(clause_length(random), num_vars);
        Clause clause;
        clause.reserve(length);
        for (int j = 0; j < length; ++j) {
            const int variable = variables[j];
            clause.push_back(positive_literal(random) ? variable : -variable);
        }
        formula.push_back(std::move(clause));
    }

    return formula;
}

#endif
