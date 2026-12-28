#pragma once

#include <algorithm>
#include <expected>
#include <optional>
#include <utility>

#include <agxx/portfolio_runner.hpp>

namespace agxx
{

// TODO: Replace with the production database service adapter.
class MockDatabase final : public DatabaseService
{
public:
    explicit MockDatabase(MarketData market_data) : market_data_(std::move(market_data)) {}

    std::expected<MarketData, ServiceError> load_market_data() override
    {
        return market_data_;
    }

    std::expected<void, ServiceError> save_executions(
        const std::vector<Execution>& executions) override
    {
        saved_executions = executions;
        return {};
    }

    std::vector<Execution> saved_executions;

private:
    MarketData market_data_;
};

// TODO: Replace with an adapter for the selected trading API.
class MockExecutionService final : public ExecutionService
{
public:
    std::expected<Execution, ServiceError> execute(
        const Order& order, const MarketData& market_data) override
    {
        const auto quote = find_quote(order.symbol, market_data);
        if (!quote)
        {
            return std::unexpected(ServiceError{"mock execution has no quote for " + order.symbol});
        }

        return Execution{order.strategy_id, order.symbol, order.quantity, quote->price};
    }

private:
    static std::optional<Quote> find_quote(const std::string& symbol, const MarketData& market_data)
    {
        const auto quote = std::find_if(
            market_data.quotes.begin(), market_data.quotes.end(),
            [&symbol](const Quote& candidate) { return candidate.symbol == symbol; });
        if (quote == market_data.quotes.end())
        {
            return std::nullopt;
        }
        return *quote;
    }
};

} // namespace agxx
