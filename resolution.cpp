#include <iostream>
#include <limits>
#include <set>
#include <vector>

using Clause = std::set<int>;

// Ноль завершает запись дизъюнкта.
bool ReadClause(Clause& clause) {
    int literal;
    while (std::cin >> literal) {
        if (literal == 0) {
            return true;
        }

        // У минимального int нельзя сменить знак без переполнения.
        if (literal == std::numeric_limits<int>::min()) {
            return false;
        }
        clause.insert(literal);
    }
    return false;
}

bool IsValidResolution(Clause left, Clause right, int pivot, const Clause& resolvent) {
    if (!pivot || pivot == std::numeric_limits<int>::min()) {
        return false;
    }

    // Удаляем противоположные литералы и объединяем остатки.
    if (!left.erase(pivot) || !right.erase(-pivot)) {
        return false;
    }
    left.insert(right.begin(), right.end());
    return left == resolvent;
}

int main() {
    int initial_clause_count, step_count;
    if (!(std::cin >> initial_clause_count >> step_count) || initial_clause_count < 0 || step_count < 0) {
        return 2;
    }

    // Нумерация дизъюнктов начинается с единицы.
    std::vector<Clause> clauses(1);
    std::vector<bool> clause_valid(1, false);
    for (int i = 0; i < initial_clause_count; ++i) {
        clauses.emplace_back();
        if (!ReadClause(clauses.back())) {
            return 2;
        }
        clause_valid.push_back(true);
    }

    bool all_steps_valid = true;
    for (int i = 0; i < step_count; ++i) {
        std::size_t left_index, right_index;
        int pivot;
        Clause resolvent;

        if (!(std::cin >> left_index >> right_index >> pivot) || !ReadClause(resolvent)) {
            return 2;
        }

        // Нельзя ссылаться на ошибочные или ещё не выведенные дизъюнкты.
        bool step_valid = left_index < clauses.size() && right_index < clauses.size() &&
                          clause_valid[left_index] && clause_valid[right_index] &&
                          IsValidResolution(clauses[left_index], clauses[right_index], pivot, resolvent);
        std::cout << "D" << clauses.size() << (step_valid ? " OK\n" : " ERROR\n");
        clauses.push_back(resolvent);
        clause_valid.push_back(step_valid);
        all_steps_valid = all_steps_valid && step_valid;
    }

    // Опровержение должно завершаться пустым дизъюнктом.
    bool proof_valid = all_steps_valid && clauses.size() > 1 && clauses.back().empty();
    std::cout << (proof_valid ? "VALID\n" : "INVALID\n");
    return proof_valid ? 0 : 1;
}
