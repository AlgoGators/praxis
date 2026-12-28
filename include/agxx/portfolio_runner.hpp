#pragma once

#include <expected>
#include <memory>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace agxx
{

using StrategyConfig = std::unordered_map<std::string, double>;

struct Quote
{
    std::string symbol;
    double price{};
};

struct MarketData
{
    std::vector<Quote> quotes;
};

struct Order
{
    std::string strategy_id;
    std::string symbol;
    double quantity{};
};

struct Execution
{
    std::string strategy_id;
    std::string symbol;
    double quantity{};
    double price{};
};

struct ServiceError
{
    std::string message;
};

class Strategy
{
public:
    virtual ~Strategy() = default;
    virtual std::vector<Order> generate_orders(const MarketData& market_data,
                                               const StrategyConfig& config) const = 0;
};

struct StrategyRunner
{
    std::string id;
    std::shared_ptr<const Strategy> strategy;
    StrategyConfig config;
};

struct Portfolio
{
    std::string name;
    std::vector<StrategyRunner> strategies;
};

class DatabaseService
{
public:
    virtual ~DatabaseService() = default;
    virtual std::expected<MarketData, ServiceError> load_market_data() = 0;
    virtual std::expected<void, ServiceError> save_executions(
        const std::vector<Execution>& executions) = 0;
};

class ExecutionService
{
public:
    virtual ~ExecutionService() = default;
    virtual std::expected<Execution, ServiceError> execute(
        const Order& order, const MarketData& market_data) = 0;
};

class PortfolioRunner
{
public:
    PortfolioRunner(DatabaseService& database, ExecutionService& execution_service)
        : database_(database), execution_service_(execution_service)
    {
    }

    std::expected<std::vector<Execution>, ServiceError> run(const Portfolio& portfolio)
    {
        auto loaded_data = database_.load_market_data();
        if (!loaded_data)
        {
            return std::unexpected(loaded_data.error());
        }
        const MarketData& market_data = *loaded_data;
        std::vector<Execution> executions;

        for (const StrategyRunner& runner : portfolio.strategies)
        {
            if (!runner.strategy)
            {
                return std::unexpected(ServiceError{"portfolio strategy runner has no strategy"});
            }

            for (Order order : runner.strategy->generate_orders(market_data, runner.config))
            {
                order.strategy_id = runner.id;
                auto execution = execution_service_.execute(order, market_data);
                if (!execution)
                {
                    return std::unexpected(execution.error());
                }
                executions.push_back(std::move(*execution));
            }
        }

        auto saved = database_.save_executions(executions);
        if (!saved)
        {
            return std::unexpected(saved.error());
        }
        return executions;
    }

private:
    DatabaseService& database_;
    ExecutionService& execution_service_;
};

} // namespace agxx
