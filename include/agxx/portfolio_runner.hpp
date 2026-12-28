#pragma once

#include <memory>
#include <stdexcept>
#include <string>
#include <unordered_map>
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
    virtual MarketData load_market_data() = 0;
    virtual void save_executions(const std::vector<Execution>& executions) = 0;
};

class ExecutionService
{
public:
    virtual ~ExecutionService() = default;
    virtual Execution execute(const Order& order, const MarketData& market_data) = 0;
};

class PortfolioRunner
{
public:
    PortfolioRunner(DatabaseService& database, ExecutionService& execution_service)
        : database_(database), execution_service_(execution_service)
    {
    }

    std::vector<Execution> run(const Portfolio& portfolio)
    {
        const MarketData market_data = database_.load_market_data();
        std::vector<Execution> executions;

        for (const StrategyRunner& runner : portfolio.strategies)
        {
            if (!runner.strategy)
            {
                throw std::invalid_argument("portfolio strategy runner has no strategy");
            }

            for (Order order : runner.strategy->generate_orders(market_data, runner.config))
            {
                order.strategy_id = runner.id;
                executions.push_back(execution_service_.execute(order, market_data));
            }
        }

        database_.save_executions(executions);
        return executions;
    }

private:
    DatabaseService& database_;
    ExecutionService& execution_service_;
};

} // namespace agxx
