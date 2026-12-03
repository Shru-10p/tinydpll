#include "dpll.h"
#include "random_formula.h"
#include <iostream>
#include <random>
#include <string>
#include <variant>
#include <vector>

namespace {

bool assignment_satisfies(const Formula& formula, const std::vector<int>& assignment) {
    for (const Clause& clause : formula) {
        bool clause_satisfied = false;
        for (int literal : clause) {
            const int value = assignment[var(literal) - 1];
            if ((literal > 0 && value == 1) || (literal < 0 && value == 0)) {
                clause_satisfied = true;
                break;
            }
        }
        if (!clause_satisfied) {
            return false;
        }
    }
    return true;
}

bool run_case(
    const std::string& name,
    const Formula& formula,
    int num_vars,
    bool expected_sat
) {
    DPLLSolver solver(formula, num_vars);
    const SATResult result = solver.solve();
    const bool is_sat = std::holds_alternative<std::vector<int>>(result);
    const bool valid_model = !is_sat ||
        assignment_satisfies(formula, std::get<std::vector<int>>(result));
    const bool passed = is_sat == expected_sat && valid_model;

    std::cout << (passed ? "PASS " : "FAIL ") << name
              << " expected " << (expected_sat ? "SAT" : "UNSAT")
              << ", got " << (is_sat ? "SAT" : "UNSAT");
    if (is_sat && !valid_model) {
        std::cout << " (invalid assignment)";
    }
    std::cout << '\n';
    return passed;
}

} // namespace

int main() {
    int failures = 0;
    failures += !run_case(
        "simple_sat",
        {{1, 2}, {-1, 3}, {-2, -3}},
        3,
        true
    );
    failures += !run_case("simple_unsat", {{1}, {-1}}, 1, false);
    failures += !run_case("empty_formula", {}, 0, true);
    failures += !run_case("empty_clause", {{}}, 0, false);

    std::mt19937 random(42);
    for (int i = 0; i < 5; ++i) {
        const int num_vars = 10 + i * 10;
        const Formula formula = generate_random_formula(
            num_vars,
            30 + i * 20,
            2,
            3,
            random
        );
        DPLLSolver solver(formula, num_vars);
        const SATResult result = solver.solve();
        const bool valid_model = !std::holds_alternative<std::vector<int>>(result) ||
            assignment_satisfies(formula, std::get<std::vector<int>>(result));
        const bool passed = valid_model;
        std::cout << (passed ? "PASS " : "FAIL ")
                  << "random_" << (i + 1)
                  << (passed ? " assignment valid\n" : " invalid assignment\n");
        failures += !passed;
    }

    std::cout << (failures == 0 ? "All tests passed\n" : "Tests failed: ")
              << (failures == 0 ? "" : std::to_string(failures) + "\n");
    return failures == 0 ? 0 : 1;
}
