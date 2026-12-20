#include <iostream>
#include <limits>
#include <set>
#include <vector>

using Clause = std::set<int>;

// A clause ends with 0. The signed pivot belongs to the first parent.
bool readClause(Clause& clause) {
    int x;
    while (std::cin >> x) {
        if (x == 0) return true;
        if (x == std::numeric_limits<int>::min()) return false;
        clause.insert(x);
    }
    return false;
}

bool resolves(Clause left, Clause right, int pivot, const Clause& result) {
    if (!pivot || pivot == std::numeric_limits<int>::min()) return false;
    if (!left.erase(pivot) || !right.erase(-pivot)) return false;
    left.insert(right.begin(), right.end());
    return left == result;
}

int main() {
    int n, steps;
    if (!(std::cin >> n >> steps) || n < 0 || steps < 0) return 2;
    std::vector<Clause> clauses(1);
    std::vector<bool> valid(1, false);
    for (int i = 0; i < n; ++i) {
        clauses.emplace_back();
        if (!readClause(clauses.back())) return 2;
        valid.push_back(true);
    }
    bool allValid = true;
    for (int i = 0; i < steps; ++i) {
        std::size_t a, b;
        int pivot;
        Clause result;
        if (!(std::cin >> a >> b >> pivot) || !readClause(result)) return 2;
        bool ok = a < clauses.size() && b < clauses.size() && valid[a] && valid[b]
               && resolves(clauses[a], clauses[b], pivot, result);
        std::cout << "D" << clauses.size() << (ok ? " OK\n" : " ERROR\n");
        clauses.push_back(result);
        valid.push_back(ok);
        allValid = allValid && ok;
    }
    bool accepted = allValid && clauses.size() > 1 && clauses.back().empty();
    std::cout << (accepted ? "VALID\n" : "INVALID\n");
    return accepted ? 0 : 1;
}
