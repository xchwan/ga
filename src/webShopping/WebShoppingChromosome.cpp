#include "webShopping/WebShoppingChromosome.hpp"

#include <algorithm>

WebShoppingChromosome::WebShoppingChromosome(std::vector<int> quantities, int maxQty)
    : quantities_(std::move(quantities)), maxQty_(maxQty)
{
}

std::size_t WebShoppingChromosome::size() const
{
    return quantities_.size();
}

const std::vector<int>& WebShoppingChromosome::quantities() const
{
    return quantities_;
}

std::shared_ptr<Chromosome> WebShoppingChromosome::recombine(const Chromosome& other,
                                                             const std::vector<bool>& mask) const
{
    const auto& o = static_cast<const WebShoppingChromosome&>(other);
    std::vector<int> child(quantities_.size());
    for (std::size_t i = 0; i < quantities_.size(); ++i)
        child[i] = mask[i] ? quantities_[i] : o.quantities_[i];
    return std::make_shared<WebShoppingChromosome>(std::move(child), maxQty_);
}

// Cyclic increment: (qty + 1) % (maxQty + 1), wrapping the quantity within [0, maxQty]
std::shared_ptr<Chromosome> WebShoppingChromosome::mutateAt(
    const std::vector<std::size_t>& indices) const
{
    auto newQty = quantities_;
    for (std::size_t idx : indices) newQty[idx] = (newQty[idx] + 1) % (maxQty_ + 1);
    return std::make_shared<WebShoppingChromosome>(std::move(newQty), maxQty_);
}

std::shared_ptr<Chromosome> WebShoppingChromosome::invert(std::size_t from, std::size_t to) const
{
    auto newQty = quantities_;
    std::reverse(newQty.begin() + static_cast<std::ptrdiff_t>(from),
                 newQty.begin() + static_cast<std::ptrdiff_t>(to) + 1);
    return std::make_shared<WebShoppingChromosome>(std::move(newQty), maxQty_);
}
