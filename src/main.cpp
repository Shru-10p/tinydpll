#include "dimacs.h"
#include "dpll.h"
#include "types.h"
#include <iostream>
#include <variant>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <dimacs_file>" << std::endl;
        return 1;
    }

    std::string filename = argv[1];

    try {
        auto [formula, num_vars] = DIMACSParser::parse(filename);

        DPLLSolver solver(formula, num_vars);
        SATResult result = solver.solve();

        if (std::holds_alternative<std::vector<int>>(result)) {
            const auto& assignment = std::get<std::vector<int>>(result);
            std::cout << "SAT\nv";
            for (size_t i = 0; i < assignment.size(); ++i) {
                const int literal = assignment[i] == 1 ? static_cast<int>(i + 1) : -static_cast<int>(i + 1);
                std::cout << ' ' << literal;
            }
            std::cout << " 0\n";
        } else {
            std::cout << "UNSAT\n";
        }

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
