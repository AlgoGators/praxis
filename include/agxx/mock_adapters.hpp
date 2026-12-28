#pragma once

#include <algorithm>
#include <stdexcept>
#include <utility>

#include <agxx/portfolio_runner.hpp>

namespace agxx
{

class MockDatabase final : public DatabaseService
{
public:
    explicit MockDatabase(MarketData market_data) : market_data_(std::move(market_data)) {}

    MarketData load_market_data() override
    {
        return market_data_;
    }

    void save_executions(const std::vector<Execution>& executions) override
    {
        saved_executions = executions;
    }

    std::vector<Execution> saved_executions;

private:
    MarketData market_data_;
};

class MockExecutionService final : public ExecutionService
{
public:
    Execution execute(const Order& order, const MarketData& market_data) override
    {
        const auto quote = std::find_if(
            market_data.quotes.begin(), market_data.quotes.end(),
            [&order](const Quote& candidate) { return candidate.symbol == order.symbol; });
        if (quote == market_data.quotes.end())
        {
            throw std::runtime_error("mock execution has no quote for " + order.symbol);
        }

        return {order.strategy_id, order.symbol, order.quantity, quote->price};
    }
};

} // namespace agxx
