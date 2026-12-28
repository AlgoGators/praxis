#include <iostream>
#include <memory>
#include <vector>

#include <agxx/mock_adapters.hpp>
#include <agxx/strategies/no_op_strategy.hpp>

namespace
{

class ConfiguredStrategy final : public agxx::Strategy
{
public:
    std::vector<agxx::Order> generate_orders(const agxx::MarketData&,
                                             const agxx::StrategyConfig& config) const override
    {
        return {{"", "DEMO", config.at("quantity")}};
    }
};

class UnknownSymbolStrategy final : public agxx::Strategy
{
public:
    std::vector<agxx::Order> generate_orders(const agxx::MarketData&,
                                             const agxx::StrategyConfig&) const override
    {
        return {{"", "UNKNOWN", 1.0}};
    }
};

class FailingDatabase final : public agxx::DatabaseService
{
public:
    std::expected<agxx::MarketData, agxx::ServiceError> load_market_data() override
    {
        if (load_failure)
        {
            return std::unexpected(agxx::ServiceError{"load failed"});
        }
        return agxx::MarketData{{{"DEMO", 42.5}}};
    }

    std::expected<void, agxx::ServiceError> save_executions(
        const std::vector<agxx::Execution>&) override
    {
        if (save_failure)
        {
            return std::unexpected(agxx::ServiceError{"save failed"});
        }
        return {};
    }

    bool load_failure{};
    bool save_failure{};
};

void check(bool condition, const char* message)
{
    if (!condition)
    {
        throw std::runtime_error(message);
    }
}

void test_portfolio_runs_each_configuration_and_persists_fills()
{
    agxx::MockDatabase database({{{"DEMO", 42.5}}});
    agxx::MockExecutionService execution_service;
    auto strategy = std::make_shared<ConfiguredStrategy>();
    const agxx::Portfolio portfolio{
        "test",
        {{"first", strategy, {{"quantity", 2.0}}},
         {"second", strategy, {{"quantity", -1.0}}},
         {"idle", std::make_shared<agxx::NoOpStrategy>(), {}}}};

    agxx::PortfolioRunner runner(database, execution_service);
    const auto executions = runner.run(portfolio);

    check(executions.has_value(), "valid portfolios should run successfully");
    check(executions->size() == 2, "each configured strategy should run independently");
    check((*executions)[0].strategy_id == "first", "first execution should retain its runner id");
    check((*executions)[1].strategy_id == "second", "second execution should retain its runner id");
    check((*executions)[0].quantity == 2.0 && (*executions)[1].quantity == -1.0,
          "each runner should receive its own configuration");
    check((*executions)[0].price == 42.5 && (*executions)[1].price == 42.5,
          "mock executions should use the database quote");
    check(database.saved_executions.size() == executions->size(),
          "all executions should be persisted to the database");
    check(database.saved_executions[0].strategy_id == "first" &&
              database.saved_executions[1].quantity == -1.0,
          "persisted executions should retain their strategy and fill data");
}

void test_mock_execution_rejects_unknown_symbols()
{
    agxx::MockExecutionService execution_service;
    const auto execution = execution_service.execute({"test", "UNKNOWN", 1.0}, {});
    check(!execution, "mock execution should reject symbols without quotes");
    check(execution.error().message == "mock execution has no quote for UNKNOWN",
          "mock execution should describe missing quote errors");
}

void test_portfolio_rejects_unconfigured_strategy()
{
    agxx::MockDatabase database({{{"DEMO", 42.5}}});
    agxx::MockExecutionService execution_service;
    const agxx::Portfolio portfolio{"test", {{"missing", nullptr, {}}}};
    agxx::PortfolioRunner runner(database, execution_service);
    const auto executions = runner.run(portfolio);
    check(!executions, "portfolio runner should reject missing strategies");
    check(executions.error().message == "portfolio strategy runner has no strategy",
          "portfolio runner should describe missing strategy errors");
    check(database.saved_executions.empty(), "failed runs should not persist executions");
}

void test_portfolio_propagates_execution_errors()
{
    agxx::MockDatabase database({{{"DEMO", 42.5}}});
    agxx::MockExecutionService execution_service;
    auto strategy = std::make_shared<UnknownSymbolStrategy>();
    const agxx::Portfolio portfolio{
        "test", {{"unknown-symbol", strategy, {}}}};
    agxx::PortfolioRunner runner(database, execution_service);

    const auto executions = runner.run(portfolio);
    check(!executions, "portfolio runner should propagate execution errors");
    check(executions.error().message == "mock execution has no quote for DEMO",
          "portfolio runner should preserve the execution error");
    check(database.saved_executions.empty(), "failed execution runs should not persist fills");
}

void test_portfolio_propagates_database_errors()
{
    FailingDatabase database;
    agxx::MockExecutionService execution_service;
    agxx::PortfolioRunner runner(database, execution_service);
    const agxx::Portfolio portfolio{"test", {}};

    database.load_failure = true;
    const auto load_result = runner.run(portfolio);
    check(!load_result && load_result.error().message == "load failed",
          "portfolio runner should propagate market data errors");

    database.load_failure = false;
    database.save_failure = true;
    const auto save_result = runner.run(portfolio);
    check(!save_result && save_result.error().message == "save failed",
          "portfolio runner should propagate persistence errors");
}

} // namespace

int main()
{
    try
    {
        test_portfolio_runs_each_configuration_and_persists_fills();
        test_mock_execution_rejects_unknown_symbols();
        test_portfolio_rejects_unconfigured_strategy();
        test_portfolio_propagates_execution_errors();
        test_portfolio_propagates_database_errors();
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
