#pragma once

#include <agxx/portfolio_runner.hpp>

namespace agxx
{

class NoOpStrategy final : public Strategy
{
public:
    std::vector<Order> generate_orders(const MarketData&, const StrategyConfig&) const override
    {
        return {};
    }
};

} // namespace agxx
