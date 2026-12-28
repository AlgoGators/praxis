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
        : database_(database), execution_service_(execution_service) {}

    std::expected<std::vector<Execution>, ServiceError> run(const Portfolio& portfolio);

private:
    DatabaseService& database_;
    ExecutionService& execution_service_;
};

}
