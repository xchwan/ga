#include "webShopping/QuantityChromosome.hpp"
#include <algorithm>

QuantityChromosome::QuantityChromosome(std::vector<int> quantities, int maxQty)
    : quantities_(std::move(quantities)), maxQty_(maxQty) {}

std::size_t QuantityChromosome::size() const { return quantities_.size(); }

const std::vector<int>& QuantityChromosome::quantities() const { return quantities_; }

int QuantityChromosome::maxQty() const { return maxQty_; }

std::shared_ptr<Chromosome>
QuantityChromosome::recombine(const Chromosome& other, const std::vector<bool>& mask) const {
    const auto& o = static_cast<const QuantityChromosome&>(other);
    std::vector<int> child(quantities_.size());
    for (std::size_t i = 0; i < quantities_.size(); ++i)
        child[i] = mask[i] ? quantities_[i] : o.quantities_[i];
    return std::make_shared<QuantityChromosome>(std::move(child), maxQty_);
}

// 循環遞增：(qty + 1) % (maxQty + 1)，讓數量在 [0, maxQty] 範圍內環繞
std::shared_ptr<Chromosome>
QuantityChromosome::mutateAt(const std::vector<std::size_t>& indices) const {
    auto quantities = quantities_;
    for (std::size_t idx : indices)
        quantities[idx] = (quantities[idx] + 1) % (maxQty_ + 1);
    return std::make_shared<QuantityChromosome>(std::move(quantities), maxQty_);
}

std::shared_ptr<Chromosome>
QuantityChromosome::invert(std::size_t from, std::size_t to) const {
    auto quantities = quantities_;
    std::reverse(quantities.begin() + static_cast<std::ptrdiff_t>(from),
                 quantities.begin() + static_cast<std::ptrdiff_t>(to) + 1);
    return std::make_shared<QuantityChromosome>(std::move(quantities), maxQty_);
}
