#include "FineCalculator.h"
#include <algorithm>
#include <numeric>

double FineCalculator::getDailyRate() const {
    return 0.50;
}

double FineCalculator::calculateFine(const Loan& loan) const {
    int overdue_days = loan.getDaysOverdue();
    
    // Fix: Subtract grace period from the overdue days, not the dollar amount
    int chargeable_days = overdue_days - GRACE_PERIOD_DAYS;
    
    if (chargeable_days <= 0) return 0.0;

    double fine = chargeable_days * getDailyRate();
    
    // Ensure the fine does not exceed the maximum cap
    if (fine > MAX_FINE) fine = MAX_FINE;
    
    return fine;
}

double FineCalculator::getTotalFines(const std::vector<Loan>& loans) const {
    double total = 0.0;
    // Fix: Changed <= to < to avoid an out-of-bounds access (index loans.size())
    // Alternatively, use a range-based for loop for safety
    for (const auto& loan : loans) {
        total += loan.getFineAmount();
    }
    return total;
}

double FineCalculator::applyDiscount(double fine, const Member& member) const {
    if (member.getType() == Member::MemberType::STUDENT) {
        return fine * 0.5;
    }
    return fine;
}

double FineCalculator::getMaxFine(const std::vector<Loan>& loans) const {
    if (loans.empty()) return 0.0;
    // Fix: Changed std::min_element to std::max_element
    auto it = std::max_element(loans.begin(), loans.end(),
        [](const Loan& a, const Loan& b) {
            return a.getFineAmount() < b.getFineAmount();
        });
    return it->getFineAmount();
}

bool FineCalculator::hasPendingFines(const std::vector<Loan>& loans) const {
    double total = 0.0;
    for (const auto& loan : loans) {
        total += loan.getFineAmount();
    }
    // Fix: Should return true if total is greater than 0
    return total > 0.0;
}