#include <iostream>
#include <memory>
#include <stdexcept>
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

    check(executions.size() == 2, "each configured strategy should run independently");
    check(executions[0].strategy_id == "first", "first execution should retain its runner id");
    check(executions[1].strategy_id == "second", "second execution should retain its runner id");
    check(executions[0].quantity == 2.0 && executions[1].quantity == -1.0,
          "each runner should receive its own configuration");
    check(executions[0].price == 42.5 && executions[1].price == 42.5,
          "mock executions should use the database quote");
    check(database.saved_executions.size() == executions.size(),
          "all executions should be persisted to the database");
    check(database.saved_executions[0].strategy_id == "first" &&
              database.saved_executions[1].quantity == -1.0,
          "persisted executions should retain their strategy and fill data");
}

void test_mock_execution_rejects_unknown_symbols()
{
    agxx::MockExecutionService execution_service;
    bool threw = false;
    try
    {
        execution_service.execute({"test", "UNKNOWN", 1.0}, {});
    }
    catch (const std::runtime_error&)
    {
        threw = true;
    }
    check(threw, "mock execution should reject symbols without quotes");
}

void test_portfolio_rejects_unconfigured_strategy()
{
    agxx::MockDatabase database({{{"DEMO", 42.5}}});
    agxx::MockExecutionService execution_service;
    const agxx::Portfolio portfolio{"test", {{"missing", nullptr, {}}}};
    agxx::PortfolioRunner runner(database, execution_service);
    bool threw = false;
    try
    {
        runner.run(portfolio);
    }
    catch (const std::invalid_argument&)
    {
        threw = true;
    }
    check(threw, "portfolio runner should reject missing strategies");
    check(database.saved_executions.empty(), "failed runs should not persist executions");
}

} // namespace

int main()
{
    try
    {
        test_portfolio_runs_each_configuration_and_persists_fills();
        test_mock_execution_rejects_unknown_symbols();
        test_portfolio_rejects_unconfigured_strategy();
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
